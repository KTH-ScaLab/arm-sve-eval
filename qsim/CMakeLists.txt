cmake_minimum_required(VERSION 3.16)
project(batched-qsim CXX)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
    cxxopts
    GIT_REPOSITORY https://github.com/jarro2783/cxxopts.git
    GIT_TAG        v3.1.1
)
FetchContent_MakeAvailable(cxxopts)

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG        v2.4.11
)
FetchContent_MakeAvailable(doctest)

include(CheckLanguage)
check_language(CUDA)

if(CMAKE_CUDA_COMPILER)
    enable_language(CUDA)
    add_library(qsim ../submodule/batched-qsim-ve/src/state_custatevec.cu)
    target_link_libraries(qsim custatevec)
else()
    find_package(OpenMP REQUIRED)
    add_library(qsim ../submodule/batched-qsim-ve/src/state_openmp.cpp)
    target_link_libraries(qsim OpenMP::OpenMP_CXX myperf)
    target_link_directories(qsim PUBLIC ../libperf)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "NEC")
        target_link_libraries(qsim asl_openmp)
    endif()
endif()

add_executable(qsim-gate-bench ../submodule/batched-qsim-ve/src/gate_benchmark.cpp)
target_link_libraries(qsim-gate-bench qsim cxxopts c myperf)
target_link_directories(qsim-gate-bench PUBLIC ../libperf)

add_executable(qsim-random-circuit ../submodule/batched-qsim-ve/src/random_circuit.cpp)
target_link_libraries(qsim-random-circuit qsim cxxopts c myperf)
#target_link_directories(qsim-random-circuit PUBLIC ../libperf)
enable_testing()
include(${doctest_SOURCE_DIR}/scripts/cmake/doctest.cmake)

add_executable(qsim-test ../submodule/batched-qsim-ve/src/test.cpp)
target_link_libraries(qsim-test qsim doctest)

doctest_discover_tests(qsim-test)
