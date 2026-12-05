cmake_minimum_required(VERSION 3.20)

project(systems-hpc-lab VERSION 0.4.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(CTest)

if(NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    message(STATUS "Skipping x86-64 assembly labs on ${CMAKE_SYSTEM_PROCESSOR}")
    return()
endif()

enable_language(ASM_NASM)

function(enable_c_scalar_flags target)
    if(MSVC)
        target_compile_options(${target} PRIVATE
            $<$<COMPILE_LANGUAGE:C>:/W4>
            $<$<COMPILE_LANGUAGE:CXX>:/W4>
        )
    else()
        target_compile_options(${target} PRIVATE
            $<$<COMPILE_LANGUAGE:C>:-Wall;-Wextra;-Wpedantic>
            $<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>
        )

        if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
            target_compile_options(${target} PRIVATE
                $<$<COMPILE_LANGUAGE:C>:-fno-tree-vectorize;-fno-tree-slp-vectorize>)
        elseif(CMAKE_C_COMPILER_ID MATCHES "Clang")
            target_compile_options(${target} PRIVATE
                $<$<COMPILE_LANGUAGE:C>:-fno-vectorize;-fno-slp-vectorize>)
        endif()
    endif()
endfunction()

add_library(bench STATIC bench/bench.c)
target_include_directories(bench PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/bench")
enable_c_scalar_flags(bench)

function(add_asm_lab target)
    add_executable(${target} ${ARGN} "${CMAKE_SOURCE_DIR}/asm/cpu_features.asm")
    target_include_directories(${target} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${CMAKE_SOURCE_DIR}/asm"
        "${CMAKE_SOURCE_DIR}/bench"
    )
    target_link_libraries(${target} PRIVATE bench)
    enable_c_scalar_flags(${target})

    add_test(NAME ${target} COMMAND ${target})
endfunction()

add_subdirectory(labs/01-array-sum)
add_subdirectory(labs/02-dot-product)
add_subdirectory(labs/03-matrix-multiply)
add_subdirectory(labs/04-cache-locality)
add_subdirectory(labs/05-branch-prediction)
add_subdirectory(labs/06-vector-filter)
add_subdirectory(labs/07-parallel-reduction)
