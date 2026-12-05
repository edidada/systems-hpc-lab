default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(dot_product_asm)

; double dot_product_asm(const double *a, const double *b, size_t count)
;
; SSE2 processes two doubles per iteration. Every x86-64 CPU supports SSE2,
; so the kernel runs on Linux, Windows, and Intel macOS without feature checks.
C_SYMBOL(dot_product_asm):
    mov r9, A1                  ; a
    mov r10, A2                 ; b
    mov r11, A3                 ; count
    xorpd xmm0, xmm0            ; packed accumulator
    xor ecx, ecx                ; index
    mov r8, r11
    and r8, -2                  ; largest even count
    jz .tail

.loop:
    movupd xmm1, [r9 + rcx * 8]
    movupd xmm2, [r10 + rcx * 8]
    mulpd xmm1, xmm2
    addpd xmm0, xmm1
    add rcx, 2
    cmp rcx, r8
    jb .loop

    ; Horizontal add: low lane + high lane.
    movapd xmm1, xmm0
    unpckhpd xmm1, xmm1
    addsd xmm0, xmm1

.tail:
    cmp rcx, r11
    jae .done
    movsd xmm1, [r9 + rcx * 8]
    mulsd xmm1, [r10 + rcx * 8]
    addsd xmm0, xmm1

.done:
    ret
