cmake_minimum_required(VERSION 3.20)

project(systems-hpc-lab VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(CTest)

if(NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    message(STATUS "Skipping x86-64 assembly labs on ${CMAKE_SYSTEM_PROCESSOR}")
    return()
endif()

enable_language(ASM_NASM)

add_subdirectory(labs/01-array-sum)
