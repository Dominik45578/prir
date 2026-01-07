cmake_minimum_required(VERSION 3.14)
project(HypercubeMatrixMultiplication CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_BINARY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/build")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

find_package(MPI REQUIRED)
if(MPI_CXX_FOUND)
    message(STATUS "MPI found: ${MPI_CXX_LIBRARY_VERSION}")
    message(STATUS "MPI Compiler wrapper: ${MPI_CXX_COMPILER}")
else()
    message(FATAL_ERROR "MPI not found! Install openmpi-bin and libopenmpi-dev")
endif()

file(GLOB SOURCES "src/*.cpp")

add_executable(hmul ${SOURCES})
add_executable(test test.cpp)

target_include_directories(hmul PRIVATE include)

target_link_libraries(hmul PRIVATE MPI::MPI_CXX)
if(NOT MSVC)
    target_compile_options(hmul PRIVATE -O3 -march=native -Wall -Wextra)
endif()