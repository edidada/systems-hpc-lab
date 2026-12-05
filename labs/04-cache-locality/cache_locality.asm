default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(matrix_sum_rows_asm)
global C_SYMBOL(matrix_sum_cols_asm)

; int64_t matrix_sum_rows_asm(const int64_t *matrix, size_t n)
;
; Sequential access pattern: every load hits the next cache line.
C_SYMBOL(matrix_sum_rows_asm):
    mov r9, A1                  ; matrix
    mov r10, A2                 ; n
    mov r11, r10
    imul r11, r10               ; n * n
    xor eax, eax                ; sum
    xor ecx, ecx                ; index

.loop:
    cmp rcx, r11
    jae .done
    add rax, [r9 + rcx * 8]
    inc rcx
    jmp .loop

.done:
    ret

; int64_t matrix_sum_cols_asm(const int64_t *matrix, size_t n)
;
; Strided access pattern: consecutive loads are n * 8 bytes apart.
C_SYMBOL(matrix_sum_cols_asm):
    mov r9, A1                  ; matrix
    mov r10, A2                 ; n
    mov r11, r10
    shl r11, 3                  ; row stride in bytes
    xor eax, eax                ; sum
    xor r8, r8                  ; column

.outer:
    cmp r8, r10
    jae .done

    lea rdx, [r9 + r8 * 8]      ; matrix[0][column]
    xor ecx, ecx                ; row

.inner:
    cmp rcx, r10
    jae .next_column
    add rax, [rdx]
    add rdx, r11
    inc rcx
    jmp .inner

.next_column:
    inc r8
    jmp .outer

.done:
    ret
