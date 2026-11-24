; ReadMSR.nasm

section .text

global ReadMSR

; extern "C" UINT64 ReadMSR(UINT32 MSRIndex);
ReadMSR:
    mov ecx, edi ;  Takes in 32 bit parameter
    rdmsr ; Take in ecx and return edx and eax
    shl rdx, 32 ; Shift Left From lower 32 Bits to higher 32 bits
    or rax, rdx ; OR rdx into rax as its the first register for return value
    ret