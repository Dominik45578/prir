cmake_minimum_required(VERSION 3.12)

project(MpiMatrixCalc VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BINARY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/build")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# 1. Znajdź pakiet MPI (REQUIRED oznacza, że cmake przerwie pracę, jeśli go nie znajdzie)
find_package(MPI REQUIRED)

# Wyświetl informację o znalezieniu MPI (dla pewności)
if(MPI_CXX_FOUND)
    message(STATUS "MPI found: ${MPI_CXX_LIBRARY_VERSION}")
    message(STATUS "MPI Compiler wrapper: ${MPI_CXX_COMPILER}")
else()
    message(FATAL_ERROR "MPI not found! Install openmpi-bin and libopenmpi-dev")
endif()


add_executable(mpi mpi.cpp)
add_executable(test test.cpp)

target_link_libraries(mpi PRIVATE MPI::MPI_CXX)