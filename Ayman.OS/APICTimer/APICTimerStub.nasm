; APICTimerStub.nasm

%include "../SharedHeaders/ThreadContextStruc.inc"

section .text
extern SimplyAcknowledgeInterrupt
extern ThreadTimeTracker; extern "C" VOID ThreadTimeTracker(ThreadState CurrentThread)
extern ReadMSR
global TimerStub
TimerStub: ; Stack handling refer to: Figure 8-10 AMD APM Vol 2, the offsets are modified to accomodate 64 bit RSP
    mov qword [gs:ThreadContextStruct.r15], r15 ; Save r15 first since this register will be overwritten

    mov r15, [rsp] ; Since rip is at top of stack
    mov qword [gs:ThreadContextStruct.rip], r15 ; Since rip is at top of stack
    mov r15, [rsp + 8] ; cs
    mov qword [gs:ThreadContextStruct.cs], r15 ; cs
    mov r15, [rsp + 16] ; rflags
    mov qword [gs:ThreadContextStruct.rflags], r15 ; rflags
    mov r15, [rsp + 24] ; rsp
    mov qword [gs:ThreadContextStruct.rsp], r15 ; rsp
    mov r15, [rsp + 32] ; ss
    mov qword [gs:ThreadContextStruct.ss], r15 ; ss

    mov qword [gs:ThreadContextStruct.rax], rax 
    mov qword [gs:ThreadContextStruct.rcx], rcx
    mov qword [gs:ThreadContextStruct.rdx], rdx
    mov qword [gs:ThreadContextStruct.rbx], rbx
    mov qword [gs:ThreadContextStruct.rbp], rbp
    mov qword [gs:ThreadContextStruct.rsi], rsi
    mov qword [gs:ThreadContextStruct.rdi], rdi
    mov qword [gs:ThreadContextStruct.r8], r8
    mov qword [gs:ThreadContextStruct.r9], r9
    mov qword [gs:ThreadContextStruct.r10], r10
    mov qword [gs:ThreadContextStruct.r11], r11
    mov qword [gs:ThreadContextStruct.r12], r12
    mov qword [gs:ThreadContextStruct.r13], r13
    mov qword [gs:ThreadContextStruct.r14], r14

    mov rdi, 0xC0000101
    call ReadMSR
    mov rdi, rax
    call ThreadTimeTracker
    call SimplyAcknowledgeInterrupt

    mov rax, qword [gs:ThreadContextStruct.rax]
    mov rcx, qword [gs:ThreadContextStruct.rcx]
    mov rdx, qword [gs:ThreadContextStruct.rdx]
    mov rbx, qword [gs:ThreadContextStruct.rbx]
    mov rbp, qword [gs:ThreadContextStruct.rbp]
    mov rsi, qword [gs:ThreadContextStruct.rsi]
    mov rdi, qword [gs:ThreadContextStruct.rdi]
    mov r8,  qword [gs:ThreadContextStruct.r8]
    mov r9,  qword [gs:ThreadContextStruct.r9]
    mov r10, qword [gs:ThreadContextStruct.r10]
    mov r11, qword [gs:ThreadContextStruct.r11]
    mov r12, qword [gs:ThreadContextStruct.r12]
    mov r13, qword [gs:ThreadContextStruct.r13]
    mov r14, qword [gs:ThreadContextStruct.r14]

    mov r15, qword [gs:ThreadContextStruct.ss] ; ss
    mov [rsp + 32], r15 ; ss
    mov r15, qword [gs:ThreadContextStruct.rsp] ; rsp
    mov [rsp + 24], r15  ; rsp
    mov r15, qword [gs:ThreadContextStruct.rflags] ; rflags
    mov [rsp + 16], r15 ; rflags
    mov r15, qword [gs:ThreadContextStruct.cs] ; cs
    mov [rsp + 8], r15 ; cs
    mov r15, qword [gs:ThreadContextStruct.rip] ; Since rip is at top of stack
    mov [rsp], r15 ; Since rip is at top of stack

    mov r15, qword [gs:ThreadContextStruct.r15] ; Restore r15 since this register has been overwritten
    
    iretq
