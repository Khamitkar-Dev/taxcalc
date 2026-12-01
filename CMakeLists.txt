cmake_minimum_required(VERSION 3.20)
project(taxcalc VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(TAXCALC_BUILD_TESTS "Build unit tests (needs Boost.Test)" ON)

# Common warnings for GCC/Clang and MSVC
add_library(taxcalc_warnings INTERFACE)
if(MSVC)
    target_compile_options(taxcalc_warnings INTERFACE /W4 /permissive-)
else()
    target_compile_options(taxcalc_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Core library
add_library(taxcalc_core src/tax_calculator.cpp)
target_include_directories(taxcalc_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(taxcalc_core PRIVATE taxcalc_warnings)

# Command-line app
add_executable(taxcalc app/main.cpp)
target_link_libraries(taxcalc PRIVATE taxcalc_core taxcalc_warnings)

# Unit tests
if(TAXCALC_BUILD_TESTS)
    find_package(Boost REQUIRED COMPONENTS unit_test_framework)
    enable_testing()
    add_executable(taxcalc_tests tests/test_tax_calculator.cpp)
    target_link_libraries(taxcalc_tests PRIVATE taxcalc_core taxcalc_warnings Boost::unit_test_framework)
    target_compile_definitions(taxcalc_tests PRIVATE BOOST_TEST_DYN_LINK)
    add_test(NAME taxcalc_tests COMMAND taxcalc_tests)
endif()
