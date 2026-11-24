; SwapGS.nasm

section .text
extern ReadMSR
global SwapGS

; extern "C" UINT64 SwapGS(UINT32 MSRIndex);
SwapGS:
    swapgs
    call ReadMSR
    ret