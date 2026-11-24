; WriteMSR.nasm

section .text

global WriteMSR

; Page 512 WRMSR Write to Model-Specific Register AMD APM Vol 3
; extern "C" VOID WriteMSR(UINT32 MSRIndex, UINT64 Content);
WriteMSR:
    mov ecx, edi ;  Takes in 32 bit parameter MSRIndex
    mov eax, esi ; Takes in 32 bit Lower Half of Content
    mov rdx, rsi
    shr rdx, 32 ; Shift Upper 32 Bit of Content to Lower Half
    wrmsr ; Take in ecx as MSR Index and takes content stored in edx and eax
    ret