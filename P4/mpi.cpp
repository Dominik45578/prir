#include <mpi.h>
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <numeric>
#include <iomanip>

class Matrix {
private:
    int rows;
    int cols;
    std::vector<int> data;

public:
    Matrix(int r = 0, int c = 0) : rows(r), cols(c) {
        if (r > 0 && c > 0) data.resize(r * c, 0);
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    int* raw() { return data.data(); }
    const int* raw() const { return data.data(); } 

    int& at(int r, int c) { return data[r * cols + c]; }
    const int& at(int r, int c) const { return data[r * cols + c]; }

    void resize(int r, int c) {
        rows = r;
        cols = c;
        data.resize(r * c);
    }

    void fillSequence() {
        for (size_t i = 0; i < data.size(); ++i) data[i] = static_cast<int>(i % 10 + 1);
    }

    void print(const std::string& name) const {
        std::cout << "--- " << name << " (" << rows << "x" << cols << ") ---\n";
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                std::cout << std::setw(4) << at(i, j) << " ";
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }
};

class MpiContext {
private:
    int world_rank;
    int world_size;

public:
    MpiContext(int& argc, char**& argv) {
        MPI_Init(&argc, &argv);
        MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
        MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    }

    ~MpiContext() {
        MPI_Finalize();
    }

    int getRank() const { return world_rank; }
    int getSize() const { return world_size; }
    bool isRoot() const { return world_rank == 0; }
};


struct PartitionInfo {
    std::vector<int> counts; 
    std::vector<int> displs; 
    int my_rows;        
};

class WorkDistributor {
public:
    // Oblicza podział wierszy i zamienia go na liczbę elementów (wiersze * szerokość)
    static PartitionInfo calculate(int total_rows, int width, int num_procs, int my_rank) {
        PartitionInfo info;
        info.counts.resize(num_procs);
        info.displs.resize(num_procs);

        int base_rows = total_rows / num_procs;
        int remainder = total_rows % num_procs;

        int current_disp = 0;
        for (int i = 0; i < num_procs; ++i) {
            int rows_for_proc = base_rows + (i < remainder ? 1 : 0);
            
            info.counts[i] = rows_for_proc * width; 
            info.displs[i] = current_disp;
            current_disp += info.counts[i];

            if (i == my_rank) {
                info.my_rows = rows_for_proc;
            }
        }
        return info;
    }
};


class ParallelMultiplier {
public:
    static Matrix execute(const Matrix& A, const Matrix& B, const MpiContext& mpi) {
        int N = A.getRows(); 
        int M = A.getCols();
        int K = B.getCols();

        int dimensions[3] = {N, M, K};
        MPI_Bcast(dimensions, 3, MPI_INT, 0, MPI_COMM_WORLD);
        N = dimensions[0]; M = dimensions[1]; K = dimensions[2];

        auto partA = WorkDistributor::calculate(N, M, mpi.getSize(), mpi.getRank());

        Matrix local_A(partA.my_rows, M);
        Matrix local_B(M, K); 
        Matrix local_C(partA.my_rows, K);

        MPI_Scatterv(mpi.isRoot() ? A.raw() : nullptr, 
                     partA.counts.data(), partA.displs.data(), MPI_INT,
                     local_A.raw(), partA.counts[mpi.getRank()], MPI_INT,
                     0, MPI_COMM_WORLD);
        if (mpi.isRoot()) {
            std::copy(B.raw(), B.raw() + (M * K), local_B.raw());
        }
        MPI_Bcast(local_B.raw(), M * K, MPI_INT, 0, MPI_COMM_WORLD);

        performMultiplication(local_A, local_B, local_C);

        auto partC = WorkDistributor::calculate(N, K, mpi.getSize(), mpi.getRank());
        
        Matrix final_C;
        if (mpi.isRoot()) final_C.resize(N, K);

        MPI_Gatherv(local_C.raw(), partC.counts[mpi.getRank()], MPI_INT,
                    mpi.isRoot() ? final_C.raw() : nullptr, 
                    partC.counts.data(), partC.displs.data(), MPI_INT,
                    0, MPI_COMM_WORLD);

        return final_C;
    }

private:
    static void performMultiplication(const Matrix& local_A, const Matrix& B, Matrix& local_C) {
        for (int i = 0; i < local_A.getRows(); ++i) {
            for (int j = 0; j < B.getCols(); ++j) {
                int sum = 0;
                for (int k = 0; k < local_A.getCols(); ++k) {
                    sum += local_A.at(i, k) * B.at(k, j);
                }
                local_C.at(i, j) = sum;
            }
        }
    }
};


int main(int argc, char** argv) {
    MpiContext mpi(argc, argv);

    // Walidacja wejścia
    if (argc < 4) {
        if (mpi.isRoot()) {
            std::cerr << "Uzycie: " << argv[0] << " <N> <M> <WORKERS>\n";
        }
        return 1;
    }

    int N = std::stoi(argv[1]);
    int M = std::stoi(argv[2]);
    int workers_arg = std::stoi(argv[3]);

    // Opcjonalne sprawdzenie, czy liczba procesów MPI zgadza się z parametrem usera
    if (mpi.isRoot() && mpi.getSize() != workers_arg) {
        std::cerr << "Ostrzezenie: Uruchomiono " << mpi.getSize() 
                  << " procesow, a argument workers to " << workers_arg << ".\n";
    }

    Matrix A, B, C;

    // Root inicjalizuje dane
    if (mpi.isRoot()) {
        A = Matrix(N, M);
        B = Matrix(M, N); // Zakładamy, że B jest MxN, by wynik był NxN
        A.fillSequence();
        B.fillSequence();

        // A.print("Macierz A :\n");
        // B.print("Macierz B :\n");
        
        std::cout << "Mnozenie: " << N << "x" << M << " * " << M << "x" << N << "\n";
    }

    // Wykonanie algorytmu
    double start = MPI_Wtime();
    
    C = ParallelMultiplier::execute(A, B, mpi);
    
    double end = MPI_Wtime();

    // Wyświetlenie wyniku
    if (mpi.isRoot()) {
        std::cout << "Czas obliczen: " << (end - start) << "s\n";
        // C.print("Wynik"); // Odkomentuj dla małych macierzy
    }

    return 0;
}