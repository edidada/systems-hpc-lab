cmake_minimum_required(VERSION 3.20)

project(systems-hpc-lab VERSION 0.2.0 LANGUAGES C)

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

function(add_asm_lab target)
    add_executable(${target} ${ARGN})
    target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

    if(MSVC)
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C>:/W4>)
    else()
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C>:-Wall;-Wextra;-Wpedantic>)
    endif()

    add_test(NAME ${target} COMMAND ${target})
endfunction()

add_subdirectory(labs/01-array-sum)
add_subdirectory(labs/02-dot-product)
add_subdirectory(labs/03-matrix-multiply)
add_subdirectory(labs/04-cache-locality)
add_subdirectory(labs/05-branch-prediction)
add_subdirectory(labs/06-vector-filter)
