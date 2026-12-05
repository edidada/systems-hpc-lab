default rel

%ifidn __OUTPUT_FORMAT__, macho64
    %define C_SYMBOL(name) _ %+ name
%else
    %define C_SYMBOL(name) name
%endif

section .text
global C_SYMBOL(cpu_has_avx2)

; int cpu_has_avx2(void)
;
; Checks CPUID.1:OSXSAVE + AVX, XCR0.SSE + XCR0.YMM, and CPUID.7.0:AVX2.
C_SYMBOL(cpu_has_avx2):
    push rbx

    xor eax, eax
    cpuid
    cmp eax, 7
    jb .no

    mov eax, 1
    cpuid
    mov eax, ecx
    and eax, (1 << 27) | (1 << 28)
    cmp eax, (1 << 27) | (1 << 28)
    jne .no

    xor ecx, ecx
    xgetbv
    and eax, 6
    cmp eax, 6
    jne .no

    mov eax, 7
    xor ecx, ecx
    cpuid
    test ebx, 1 << 5
    jz .no

    mov eax, 1
    pop rbx
    ret

.no:
    xor eax, eax
    pop rbx
    ret
