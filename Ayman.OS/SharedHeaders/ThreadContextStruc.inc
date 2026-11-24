; ThreadContextStruc.inc

struc ThreadContextStruct
    .ThreadID: resq 1;
    .RSP0: resq 8000;
    .RSP1: resq 8000;
    .IST1: resq 8000;
    .IST2: resq 8000;
    .rax: resq 1;
    .rcx: resq 1;
    .rdx: resq 1;
    .rbx: resq 1;
    .rbp: resq 1;
    .rsi: resq 1;
    .rdi: resq 1;
    .r8: resq 1;
    .r9: resq 1;
    .r10: resq 1;
    .r11: resq 1;
    .r12: resq 1;
    .r13: resq 1;
    .r14: resq 1;
    .r15: resq 1;
    .rip: resq 1;
    .rsp: resq 1;
    .rflags: resq 1;
    .cs: resq 1;
    .ss: resq 1;
    .TickCounter: resq 1;
    .Next: resq 1;
    .Previous: resq 1;
    .ResumeFromSavedPoint resb 1;
    
endstruc
