cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()
project(run_tests VERSION 1.0 LANGUAGES CXX)

# Активируем встроенный механизм тестирования CMake
enable_testing()

find_package(SDL3 REQUIRED)
find_package(GTest REQUIRED)

file(GLOB source_cpp "test_*.cpp")
add_executable(run_tests ${source_cpp} ../source/battle_algo.cpp)

target_include_directories(run_tests PRIVATE 
    ${CMAKE_SOURCE_DIR}/../source 
    ${CMAKE_CURRENT_SOURCE_DIR}/.. 
)

# Для линковки статических библиотек
target_link_libraries(run_tests PRIVATE 
    SDL3::SDL3
    pthread
    gtest
    gtest_main
    gmock
)

include(GoogleTest)
gtest_discover_tests(run_tests)

