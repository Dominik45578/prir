#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>
#include "colors.h" // Twoje kolory

class AutoTester {
private:
    std::string inputFile;
    std::string outputFile;
    std::string executable;

    // Pomocnicza funkcja do zapisu czystego tekstu do pliku (bez kolorów ANSI w nagłówkach wrappera)
    void logToFile(const std::string& msg) {
        std::ofstream file(outputFile, std::ios_base::app); // Tryb append (dopisywanie)
        if (file.is_open()) {
            file << msg << std::endl;
        }
    }

public:
    AutoTester(std::string exe, std::string in, std::string out)
        : executable(exe), inputFile(in), outputFile(out) {}

    void run() {
        std::ifstream input(inputFile);
        if (!input.is_open()) {
            std::cerr << LOG_ERROR << "Nie mozna otworzyc pliku wejsciowego: " << inputFile << std::endl;
            return;
        }

        // 1. Wyczyść plik wyjściowy na start (żeby nie dopisywać do starych testów)
        {
            std::ofstream clean(outputFile);
            clean << "=== RAPORT TESTOW MPI ===\n";
        }

        std::cout << LOG_INFO << "Rozpoczynam automatyczne testy..." << std::endl;
        std::cout << LOG_INFO << "Dane z: " << inputFile << ", Wyniki w: " << outputFile << std::endl;

        int N, M, workers;
        int testCount = 0;
        int successCount = 0;

        // 2. Pętla po danych wejściowych
        while (input >> N >> M >> workers) {
            testCount++;
            
            // Budujemy nagłówek testu
            std::stringstream headerSs;
            headerSs << "\n---------------------------------------------------\n"
                     << "TEST #" << testCount << ": N=" << N << ", M=" << M << ", Workers=" << workers;
            std::string header = headerSs.str();

            // Wypisz nagłówek na konsolę (z kolorami) i do pliku (czysty tekst)
            std::cout << LOG_PARAM << "TEST #" << testCount 
                      << " [N=" << BOLD_CYAN << N << RESET 
                      << ", M=" << BOLD_CYAN << M << RESET 
                      << ", P=" << BOLD_MAGENTA << workers << RESET << "]" << std::endl;
            
            logToFile(header);

            // 3. Budowa komendy z przekierowaniem 'tee'
            // '2>&1' łączy stderr z stdout (błędy też trafią do pliku)
            // '| tee -a test_output.txt' wyświetla na ekranie I dopisuje do pliku
            std::string command = "mpirun --oversubscribe -np " + std::to_string(workers) + 
                                  " ./" + executable + 
                                  " " + std::to_string(N) + 
                                  " " + std::to_string(M) + 
                                  " " + std::to_string(workers) + 
                                  " 2>&1 | tee -a " + outputFile;

            // Uruchomienie
            int result = std::system(command.c_str());

            // Sprawdzenie wyniku
            std::string statusMsg;
            if (result == 0) {
                successCount++;
                std::cout << LOG_SUCCESS << "Test zakonczony sukcesem." << std::endl;
                statusMsg = "[RESULT] SUCCESS (Exit Code: 0)";
            } else {
                std::cout << LOG_ERROR << "Test nie powiodl sie! Kod: " << result << std::endl;
                statusMsg = "[RESULT] FAILED (Exit Code: " + std::to_string(result) + ")";
            }
            
            logToFile(statusMsg);
        }

        // Podsumowanie
        std::cout << "\n===================================================" << std::endl;
        std::cout << LOG_INFO << "Zakonczono. Wykonano: " << testCount << ", Sukcesow: " << successCount << std::endl;
        std::cout << LOG_INFO << "Pelny log znajduje sie w pliku: " << BOLD_WHITE << outputFile << RESET << std::endl;
    }
};

int main() {
    // Zakładamy, że pliki są w tym samym katalogu
    std::string exeName = "mpi"; // Nazwa twojego programu MPI
    std::string input = "test_input.txt";
    std::string output = "test_output.txt";

    AutoTester tester(exeName, input, output);
    tester.run();

    return 0;
}