default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(count_above_branch_asm)
global C_SYMBOL(count_above_branchless_asm)

; int64_t count_above_branch_asm(const int64_t *values, size_t count, int64_t threshold)
;
; The result-dependent branch is the behavior under test.
C_SYMBOL(count_above_branch_asm):
    xor eax, eax
    test A2, A2
    jz .branch_done

.branch_loop:
    mov r9, [A1]
    cmp r9, A3
    jle .branch_skip
    inc rax

.branch_skip:
    add A1, 8
    dec A2
    jnz .branch_loop

.branch_done:
    ret

; int64_t count_above_branchless_asm(const int64_t *values, size_t count, int64_t threshold)
;
; Produces a 0/1 value with SETG instead of a data-dependent jump.
C_SYMBOL(count_above_branchless_asm):
    xor eax, eax
    test A2, A2
    jz .branchless_done

.branchless_loop:
    mov r9, [A1]
    cmp r9, A3
    setg r9b
    movzx r9, r9b
    add rax, r9
    add A1, 8
    dec A2
    jnz .branchless_loop

.branchless_done:
    ret
