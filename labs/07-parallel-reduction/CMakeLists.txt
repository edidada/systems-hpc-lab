add_asm_lab(parallel_reduction_lab
    main.cpp
    false_sharing.asm
    ../01-array-sum/array_sum.asm
    ../01-array-sum/scalar.c
)
target_include_directories(parallel_reduction_lab PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../01-array-sum")

find_package(Threads REQUIRED)
target_link_libraries(parallel_reduction_lab PRIVATE Threads::Threads)
