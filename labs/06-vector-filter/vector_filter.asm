default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(filter_ge_asm)

; size_t filter_ge_asm(const int64_t *input, size_t count, int64_t threshold, int64_t *output)
;
; Compacts all values >= threshold into output and returns the number written.
C_SYMBOL(filter_ge_asm):
    mov r10, A3                 ; threshold
    mov r11, A4                 ; output
    xor r8, r8                  ; number written
    test A2, A2
    jz .done

.loop:
    mov r9, [A1]
    cmp r9, r10
    jl .skip
    mov [r11 + r8 * 8], r9
    inc r8

.skip:
    add A1, 8
    dec A2
    jnz .loop

.done:
    mov rax, r8
    ret
