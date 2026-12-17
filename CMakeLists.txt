cmake_minimum_required(VERSION 3.16)

project(SEC5)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SEC5 main.cpp IncludeAnalyzer.cpp)

include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(SEC5_tests
        test_analyzer.cpp
        IncludeAnalyzer.cpp
)

target_link_libraries(SEC5_tests GTest::gtest_main)

enable_testing()

include(GoogleTest)
gtest_discover_tests(SEC5_tests)