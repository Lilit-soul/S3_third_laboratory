cmake_minimum_required(VERSION 3.16)
project(lr3_cpp CXX)

find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
if(CLANG_TIDY_EXE)
    set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

FetchContent_Declare(benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.8.3)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(benchmark)

include_directories(include)

option(ENABLE_COVERAGE "Enable coverage" OFF)
if (ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

add_library(lr3_lib
    src/DynamicArray.cpp
    src/SinglyLinkedList.cpp
    src/DoublyLinkedList.cpp
    src/Queue.cpp
    src/Stack.cpp
    src/HashTable.cpp
    src/AVLTree.cpp)
target_include_directories(lr3_lib PUBLIC include)


enable_testing()
file(GLOB TEST_SOURCES tests/*.cpp)
add_executable(lr3_tests ${TEST_SOURCES})
target_link_libraries(lr3_tests lr3_lib GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(lr3_tests)

add_executable(lr3_app src/main.cpp)
target_link_libraries(lr3_app lr3_lib)
add_executable(lr3_bench benchmarks/bench_all.cpp)
target_link_libraries(lr3_bench lr3_lib benchmark::benchmark)

if (ENABLE_COVERAGE)
    find_program(LCOV_EXE lcov)
    find_program(GENHTML_EXE genhtml)

    if (LCOV_EXE AND GENHTML_EXE)
        add_custom_target(coverage 
        COMMAND ${LCOV_EXE} --capture --directory . --output-file coverage.info --ignore-errors mismatch,mismatch,empty,unused,gcov --quiet
        COMMAND ${LCOV_EXE} --remove coverage.info '/usr/*' '*/googletest/*' '*/benchmark/*' '*/tests/*' '*/benchmarks/*' '*/src/main.cpp' --output-file coverage.info --ignore-errors mismatch,mismatch,empty,unused,gcov --quiet
        COMMAND ${GENHTML_EXE} coverage.info --output-directory coverage_html --ignore-errors mismatch,mismatch,empty,unused --quiet
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        COMMENT "Генерация HTML-отчета покрытия..."
        )
    endif()
endif()