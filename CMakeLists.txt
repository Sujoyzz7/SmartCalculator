cmake_minimum_required(VERSION 3.16)
project(SmartCalculator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Core static library shared by the CLI app and unit tests
add_library(smartcalc_core STATIC
    src/Calculator.cpp
    src/ScientificCalculator.cpp
    src/PercentageCalculator.cpp
    src/NumberConverter.cpp
    src/HistoryManager.cpp
    src/SettingsManager.cpp
    src/InputValidator.cpp
)

target_include_directories(smartcalc_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Main executable
add_executable(smart_calculator
    src/main.cpp
    src/UserInterface.cpp
)

target_link_libraries(smart_calculator PRIVATE smartcalc_core)

# Unit test executable
enable_testing()
add_executable(calculator_tests
    tests/calculator_tests.cpp
)

target_link_libraries(calculator_tests PRIVATE smartcalc_core)
add_test(NAME SmartCalculatorTests COMMAND calculator_tests)

# Ensure data directory exists next to build/source when run
file(MAKE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data")
