default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(dot_product_asm)
global C_SYMBOL(dot_product_asm_scalar)
global C_SYMBOL(dot_product_asm_unroll4)
global C_SYMBOL(dot_product_asm_multi4)
global C_SYMBOL(dot_product_asm_avx2)

; double dot_product_asm_scalar(const double *a, const double *b, size_t count)
;
; Stage 2: scalar assembly baseline.
C_SYMBOL(dot_product_asm_scalar):
    mov r9, A1
    mov r10, A2
    mov r11, A3
    xorpd xmm0, xmm0
    xor ecx, ecx
    test r11, r11
    jz .done

.loop:
    movsd xmm1, [r9 + rcx * 8]
    mulsd xmm1, [r10 + rcx * 8]
    addsd xmm0, xmm1
    inc rcx
    cmp rcx, r11
    jb .loop

.done:
    ret

; double dot_product_asm(const double *a, const double *b, size_t count)
;
; Stage 5: SSE2, two doubles per iteration and one accumulator.
C_SYMBOL(dot_product_asm):
    mov r9, A1
    mov r10, A2
    mov r11, A3
    xorpd xmm0, xmm0
    xor ecx, ecx
    mov r8, r11
    and r8, -2
    jz .tail

.loop:
    movupd xmm1, [r9 + rcx * 8]
    movupd xmm2, [r10 + rcx * 8]
    mulpd xmm1, xmm2
    addpd xmm0, xmm1
    add rcx, 2
    cmp rcx, r8
    jb .loop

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

; double dot_product_asm_unroll4(const double *a, const double *b, size_t count)
;
; Stage 3: four products per loop iteration, still one dependency chain.
C_SYMBOL(dot_product_asm_unroll4):
    mov r9, A1
    mov r10, A2
    mov r11, A3
    xorpd xmm0, xmm0
    xor ecx, ecx
    mov r8, r11
    and r8, -4
    jz .tail

.loop:
    movsd xmm1, [r9 + rcx * 8]
    mulsd xmm1, [r10 + rcx * 8]
    addsd xmm0, xmm1

    movsd xmm1, [r9 + rcx * 8 + 8]
    mulsd xmm1, [r10 + rcx * 8 + 8]
    addsd xmm0, xmm1

    movsd xmm1, [r9 + rcx * 8 + 16]
    mulsd xmm1, [r10 + rcx * 8 + 16]
    addsd xmm0, xmm1

    movsd xmm1, [r9 + rcx * 8 + 24]
    mulsd xmm1, [r10 + rcx * 8 + 24]
    addsd xmm0, xmm1

    add rcx, 4
    cmp rcx, r8
    jb .loop

.tail:
    cmp rcx, r11
    jae .done

.tail_loop:
    movsd xmm1, [r9 + rcx * 8]
    mulsd xmm1, [r10 + rcx * 8]
    addsd xmm0, xmm1
    inc rcx
    cmp rcx, r11
    jb .tail_loop

.done:
    ret

; double dot_product_asm_multi4(const double *a, const double *b, size_t count)
;
; Stage 4: four independent scalar accumulators.
C_SYMBOL(dot_product_asm_multi4):
    mov r9, A1
    mov r10, A2
    mov r11, A3
    xorpd xmm0, xmm0
    xorpd xmm1, xmm1
    xorpd xmm2, xmm2
    xorpd xmm3, xmm3
    xor ecx, ecx
    mov r8, r11
    and r8, -4
    jz .reduce

.loop:
    movsd xmm4, [r9 + rcx * 8]
    mulsd xmm4, [r10 + rcx * 8]
    addsd xmm0, xmm4

    movsd xmm4, [r9 + rcx * 8 + 8]
    mulsd xmm4, [r10 + rcx * 8 + 8]
    addsd xmm1, xmm4

    movsd xmm4, [r9 + rcx * 8 + 16]
    mulsd xmm4, [r10 + rcx * 8 + 16]
    addsd xmm2, xmm4

    movsd xmm4, [r9 + rcx * 8 + 24]
    mulsd xmm4, [r10 + rcx * 8 + 24]
    addsd xmm3, xmm4

    add rcx, 4
    cmp rcx, r8
    jb .loop

.reduce:
    addsd xmm0, xmm1
    addsd xmm2, xmm3
    addsd xmm0, xmm2

.tail:
    cmp rcx, r11
    jae .done

.tail_loop:
    movsd xmm1, [r9 + rcx * 8]
    mulsd xmm1, [r10 + rcx * 8]
    addsd xmm0, xmm1
    inc rcx
    cmp rcx, r11
    jb .tail_loop

.done:
    ret

; double dot_product_asm_avx2(const double *a, const double *b, size_t count)
;
; Stage 5+: AVX2, eight doubles per iteration with two accumulators.
; Caller must verify AVX2 support before calling this function.
C_SYMBOL(dot_product_asm_avx2):
    mov r9, A1
    mov r10, A2
    mov r11, A3
    vxorpd ymm0, ymm0, ymm0
    vxorpd ymm3, ymm3, ymm3
    xor ecx, ecx
    mov r8, r11
    and r8, -8
    jz .tail4

.loop8:
    vmovupd ymm1, [r9 + rcx * 8]
    vmovupd ymm2, [r10 + rcx * 8]
    vmulpd ymm1, ymm1, ymm2
    vaddpd ymm0, ymm0, ymm1

    vmovupd ymm4, [r9 + rcx * 8 + 32]
    vmovupd ymm5, [r10 + rcx * 8 + 32]
    vmulpd ymm4, ymm4, ymm5
    vaddpd ymm3, ymm3, ymm4

    add rcx, 8
    cmp rcx, r8
    jb .loop8

    vaddpd ymm0, ymm0, ymm3

.tail4:
    mov r8, r11
    and r8, -4
    cmp rcx, r8
    jae .reduce

    vmovupd ymm1, [r9 + rcx * 8]
    vmovupd ymm2, [r10 + rcx * 8]
    vmulpd ymm1, ymm1, ymm2
    vaddpd ymm0, ymm0, ymm1
    add rcx, 4

.reduce:
    vextractf128 xmm1, ymm0, 1
    vaddpd xmm0, xmm0, xmm1
    vhaddpd xmm0, xmm0, xmm0
    vzeroupper

.tail:
    cmp rcx, r11
    jae .done

.tail_loop:
    movsd xmm1, [r9 + rcx * 8]
    mulsd xmm1, [r10 + rcx * 8]
    addsd xmm0, xmm1
    inc rcx
    cmp rcx, r11
    jb .tail_loop

.done:
    ret
