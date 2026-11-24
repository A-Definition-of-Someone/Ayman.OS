; CPUID.nasm

struc CPUIDResult
    .eax: resd 1
    .ebx: resd 1
    .edx: resd 1
    .ecx: resd 1
endstruc

section .text
global CPUID

; extern "C" VOID CPUID(UINT32 FunctionNumber, UINT32 HierarchyLevel, CPUIDResult* Result);
; rdi = UINT32 FunctionNumber
; rsi = UINT32 HierarchyLevel
; rdx = CPUIDResult* Result
CPUID:
    push rbx ; rbx is callee saved registers, so need to backup it and later restore
    mov eax, edi
    mov ecx, esi
    mov r8, rdx
    cpuid
    mov [r8 + CPUIDResult.eax], eax
    mov [r8 + CPUIDResult.ebx], ebx
    mov [r8 + CPUIDResult.edx], edx
    mov [r8 + CPUIDResult.ecx], ecx
    pop rbx
    ret