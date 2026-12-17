cmake_minimum_required(VERSION 3.20)
project(latticeq VERSION 0.1.0 LANGUAGES CXX)

option(LATTICEQ_BUILD_TESTS "Build the unit tests" ON)
option(LATTICEQ_SANITIZE "Build with AddressSanitizer and UBSan" OFF)

# Header-only for now: an INTERFACE target that carries the include path and C++20.
add_library(latticeq INTERFACE)
add_library(latticeq::latticeq ALIAS latticeq)
target_include_directories(latticeq INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_compile_features(latticeq INTERFACE cxx_std_20)

if(LATTICEQ_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
