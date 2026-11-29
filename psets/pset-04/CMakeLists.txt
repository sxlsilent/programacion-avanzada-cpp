cmake_minimum_required(VERSION 3.20)
project(Invasores LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(GTest REQUIRED)

add_executable(pruebas
    tests/test_basico.cpp
)

target_compile_options(pruebas PRIVATE -Wall -Wextra)

target_link_libraries(pruebas PRIVATE GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(pruebas)