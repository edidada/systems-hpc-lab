default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(array_sum_asm)
global C_SYMBOL(array_sum_unroll4_asm)
global C_SYMBOL(array_sum_multi4_asm)
global C_SYMBOL(array_sum_sse2_asm)
global C_SYMBOL(array_sum_avx2_asm)

; int64_t array_sum_asm(const int64_t *values, size_t count)
;
; Stage 2: straightforward scalar assembly.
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

; int64_t array_sum_unroll4_asm(const int64_t *values, size_t count)
;
; Stage 3: four loads/adds per loop iteration, one dependency chain.
C_SYMBOL(array_sum_unroll4_asm):
    mov r11, A1
    mov r8, A2
    xor eax, eax
    mov rcx, r8
    and rcx, -4
    jz .tail

.loop:
    add rax, [r11]
    add rax, [r11 + 8]
    add rax, [r11 + 16]
    add rax, [r11 + 24]
    add r11, 32
    sub rcx, 4
    jnz .loop

.tail:
    mov rcx, r8
    and rcx, 3
    jz .done

.tail_loop:
    add rax, [r11]
    add r11, 8
    dec rcx
    jnz .tail_loop

.done:
    ret

; int64_t array_sum_multi4_asm(const int64_t *values, size_t count)
;
; Stage 4: four independent accumulators shorten the dependency chain.
C_SYMBOL(array_sum_multi4_asm):
    mov r11, A1
    mov r8, A2
    xor eax, eax
    mov rcx, r8
    and rcx, -4
    jz .tail

    xor edx, edx
    xor r9d, r9d
    xor r10d, r10d

.loop:
    add rax, [r11]
    add rdx, [r11 + 8]
    add r9, [r11 + 16]
    add r10, [r11 + 24]
    add r11, 32
    sub rcx, 4
    jnz .loop

    add rax, rdx
    add r9, r10
    add rax, r9

.tail:
    mov rcx, r8
    and rcx, 3
    jz .done

.tail_loop:
    add rax, [r11]
    add r11, 8
    dec rcx
    jnz .tail_loop

.done:
    ret

; int64_t array_sum_sse2_asm(const int64_t *values, size_t count)
;
; Stage 5: two 64-bit lanes per iteration.
C_SYMBOL(array_sum_sse2_asm):
    mov r11, A1
    mov r8, A2
    mov rcx, r8
    and rcx, -2
    pxor xmm0, xmm0
    jz .reduce

.loop:
    movdqu xmm1, [r11]
    paddq xmm0, xmm1
    add r11, 16
    sub rcx, 2
    jnz .loop

.reduce:
    movdqa xmm1, xmm0
    psrldq xmm1, 8
    paddq xmm0, xmm1
    movq rax, xmm0

.tail:
    mov rcx, r8
    and rcx, 1
    jz .done
    add rax, [r11]

.done:
    ret

; int64_t array_sum_avx2_asm(const int64_t *values, size_t count)
;
; Stage 5+: four 64-bit lanes per iteration. Caller must verify AVX2 support.
C_SYMBOL(array_sum_avx2_asm):
    mov r11, A1
    mov r8, A2
    mov rcx, r8
    and rcx, -4
    vpxor ymm0, ymm0, ymm0
    jz .reduce

.loop:
    vmovdqu ymm1, [r11]
    vpaddq ymm0, ymm0, ymm1
    add r11, 32
    sub rcx, 4
    jnz .loop

.reduce:
    vextracti128 xmm1, ymm0, 1
    vpaddq xmm0, xmm0, xmm1
    vpsrldq xmm1, xmm0, 8
    vpaddq xmm0, xmm0, xmm1
    vmovq rax, xmm0
    vzeroupper

.tail:
    mov rcx, r8
    and rcx, 3
    jz .done

.tail_loop:
    add rax, [r11]
    add r11, 8
    dec rcx
    jnz .tail_loop

.done:
    ret
