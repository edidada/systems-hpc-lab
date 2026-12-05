default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(matrix_multiply_asm)

; void matrix_multiply_asm(const double *a, const double *b, double *c, size_t n)
;
; i-k-j loop order with an SSE2 update of two C columns per iteration.
; c[i][j] is accumulated as a row so the hot inner loop is sequential.
C_SYMBOL(matrix_multiply_asm):
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15

    mov r12, A1                 ; a
    mov r13, A2                 ; b
    mov r14, A3                 ; c
    mov r15, A4                 ; n
    xor ebx, ebx                ; i

.i_loop:
    cmp rbx, r15
    jae .done

    ; r10 = c + i * n
    mov r10, rbx
    imul r10, r15
    shl r10, 3
    add r10, r14

    ; Zero the destination row.
    xor r9, r9
.clear_row:
    cmp r9, r15
    jae .clear_done
    mov qword [r10 + r9 * 8], 0
    inc r9
    jmp .clear_row

.clear_done:
    xor ebp, ebp                ; k

.k_loop:
    cmp rbp, r15
    jae .next_i

    ; xmm0 = broadcast(a[i][k])
    mov rax, rbx
    imul rax, r15
    add rax, rbp
    movsd xmm0, [r12 + rax * 8]
    unpcklpd xmm0, xmm0

    ; r11 = b + k * n
    mov r11, rbp
    imul r11, r15
    shl r11, 3
    add r11, r13

    ; j = 0 .. n-2 in pairs
    mov r8, r15
    and r8, -2
    xor r9, r9

.j_vector:
    cmp r9, r8
    jae .j_tail

    movupd xmm1, [r11 + r9 * 8]
    movupd xmm2, [r10 + r9 * 8]
    mulpd xmm1, xmm0
    addpd xmm2, xmm1
    movupd [r10 + r9 * 8], xmm2

    add r9, 2
    jmp .j_vector

.j_tail:
    cmp r9, r15
    jae .next_k

    movsd xmm1, [r11 + r9 * 8]
    mulsd xmm1, xmm0
    addsd xmm1, [r10 + r9 * 8]
    movsd [r10 + r9 * 8], xmm1

.next_k:
    inc rbp
    jmp .k_loop

.next_i:
    inc rbx
    jmp .i_loop

.done:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
