default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(array_sum_asm)

; int64_t array_sum_asm(const int64_t *values, size_t count)
C_SYMBOL(array_sum_asm):
    xor eax, eax
    test A2, A2
    jz .done

.loop:
    add rax, [A1]
    add A1, 8
    dec A2
    jnz .loop

.done:
    ret
