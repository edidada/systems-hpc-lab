add_executable(array_sum_lab
    main.c
    scalar.c
    array_sum.asm
)

target_include_directories(array_sum_lab PRIVATE .)

if(MSVC)
    target_compile_options(array_sum_lab PRIVATE $<$<COMPILE_LANGUAGE:C>:/W4>)
else()
    target_compile_options(array_sum_lab PRIVATE $<$<COMPILE_LANGUAGE:C>:-Wall;-Wextra;-Wpedantic>)
endif()

add_test(NAME array_sum COMMAND array_sum_lab)
