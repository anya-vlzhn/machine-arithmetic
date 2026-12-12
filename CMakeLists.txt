cmake_minimum_required(VERSION 3.20)
project(MachineArithmetic)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT MSVC)
    add_compile_options(-fno-fast-math)
endif()

add_executable(float_surprises experiments/float_surprises.cpp)
add_executable(integer_bytes experiments/integer_bytes.cpp)
add_executable(ieee_inspector experiments/ieee_inspector.cpp)
add_executable(rounding experiments/rounding.cpp)
add_executable(absorption experiments/absorption.cpp)
add_executable(cancellation experiments/cancellation.cpp)
add_executable(summation experiments/summation.cpp)