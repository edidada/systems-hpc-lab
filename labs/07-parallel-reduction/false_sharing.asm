default rel

%include "../../asm/x86_64_abi.inc"

section .text
global C_SYMBOL(increment_counter_asm)
global C_SYMBOL(atomic_increment_asm)

; void increment_counter_asm(int64_t *counter, size_t iterations)
;
; A minimal hot loop used by the false-sharing benchmark. Packed counters put
; all threads' slots on one cache line; padded counters give each thread its own.
C_SYMBOL(increment_counter_asm):
    test A2, A2
    jz .done

.loop:
    add qword [A1], 1
    dec A2
    jnz .loop

.done:
    ret

; void atomic_increment_asm(int64_t *counter, size_t iterations)
;
; Same loop with a LOCK prefix. On x86-64 a locked instruction also acts as a
; full memory barrier, so this measures the cost of an atomic read-modify-write.
C_SYMBOL(atomic_increment_asm):
    test A2, A2
    jz .atomic_done

.atomic_loop:
    lock add qword [A1], 1
    dec A2
    jnz .atomic_loop

.atomic_done:
    ret
