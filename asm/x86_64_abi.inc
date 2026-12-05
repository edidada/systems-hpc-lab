; Shared x86-64 ABI helpers for the NASM labs.
%ifndef SYSTEMS_HPC_LAB_X86_64_ABI_INC
%define SYSTEMS_HPC_LAB_X86_64_ABI_INC

; Mach-O C symbols have a leading underscore. ELF and COFF do not.
%ifidn __OUTPUT_FORMAT__, macho64
    %define C_SYMBOL(name) _ %+ name
%else
    %define C_SYMBOL(name) name
%endif

; The first four integer/pointer arguments.
%ifidn __OUTPUT_FORMAT__, win64
    %define A1 rcx
    %define A2 rdx
    %define A3 r8
    %define A4 r9
%else
    %define A1 rdi
    %define A2 rsi
    %define A3 rdx
    %define A4 rcx
%endif

%endif
