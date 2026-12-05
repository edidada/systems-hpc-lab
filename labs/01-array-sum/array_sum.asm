default rel

; NASM follows the platform ABI: System V on Linux/macOS, Win64 on Windows.
%ifidn __OUTPUT_FORMAT__, macho64
    %define C_SYMBOL(name) _ %+ name
%else
    %define C_SYMBOL(name) name
%endif

%ifidn __OUTPUT_FORMAT__, win64
    %define ARG_PTR rcx
    %define ARG_COUNT rdx
%else
    %define ARG_PTR rdi
    %define ARG_COUNT rsi
%endif

section .text
global C_SYMBOL(array_sum_asm)

; int64_t array_sum_asm(const int64_t *values, size_t count)
C_SYMBOL(array_sum_asm):
    xor eax, eax
    test ARG_COUNT, ARG_COUNT
    jz .done

.loop:
    add rax, [ARG_PTR]
    add ARG_PTR, 8
    dec ARG_COUNT
    jnz .loop

.done:
    ret
