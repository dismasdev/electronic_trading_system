cmake_minimum_required(VERSION 3.29...4.2)

project(HFT
    VERSION 1.0.0
    LANGUAGES CXX
)

# C++ configuration
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Generate compile_commands.json for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enable testing
enable_testing()

# Public headers
add_library(hft_core INTERFACE)

target_include_directories(hft_core
    INTERFACE
        "${PROJECT_SOURCE_DIR}/include"
)


# Dependencies
include(FetchContent)

# GoogleTest
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    SYSTEM
)

FetchContent_MakeAvailable(googletest)

# Google Benchmark
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    googlebenchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.9.5
    SYSTEM
)

FetchContent_MakeAvailable(googlebenchmark)

# IPO/LTO configuration
include(CheckIPOSupported)

check_ipo_supported(
    RESULT ipo_supported
    OUTPUT ipo_error
    LANGUAGES CXX
)

if(ipo_supported)
    message(STATUS "IPO/LTO is supported")
else()
    message(STATUS "IPO/LTO is unavailable: ${ipo_error}")
endif()

# Project targets
add_subdirectory(lib)
add_subdirectory(src)
add_subdirectory(tests)
add_subdirectory(benchmarks)
add_subdirectory(examples)

# Compiler warnings
target_compile_options(HFT
    PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall>
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wextra>
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wpedantic>
)

# Native CPU optimization
target_compile_options(HFT
    PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-march=native>
)

# Enable IPO/LTO
if(ipo_supported)
    message(STATUS "Enabling IPO/LTO")

    set_property(
        TARGET HFT
        PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE
    )
endif()

include(cmake/StaticAnalysis.cmake)
setup_static_analysis(lib src tests benchmarks examples)


















