; HandoverToKernel.nasm

%include "../SharedHeaders/HandoverToKernelStruc.inc"

section .text
global HandoverToKernel
extern KernelMain ; extern "C" void KernelMain

; extern "C" void HandoverToKernel(__HandoverToKernel* HandoverDetails);
HandoverToKernel:
    cli ; Clear Clearable Interrupts to ensure PML4 is not interrupted during switching
    mov rsp, [rdi + HandoverToKernelStruc.TopStackAddress]
    mov rsi, [rdi + HandoverToKernelStruc.CR3]
    mov cr3, rsi
    mov rsi, [rdi + HandoverToKernelStruc.GDTR]
    LGDT [rsi]
    mov rsi, [rdi + HandoverToKernelStruc.IDTR]
    LIDT [rsi]
    mov si, [rdi + HandoverToKernelStruc.TSSSelector]
    LTR si

    mov r8w, [rdi + HandoverToKernelStruc.KernelCodeSegmentSelector]
    mov r9w, [rdi + HandoverToKernelStruc.KernelDataSegmentSelector]
    call ReloadSegments

    sti ; Enable Interrupt 

    jmp KernelMain

; extern "C" void ReloadSegments(UnsignedInt16 SegmentSelectorCode);
ReloadSegments:
movzx rax, r8w    ; zero-extend 16-bit selector into rax
push  rax        ; push 8 bytes (selector in low 16 bits, zeros above)
lea   rax, [rel .FarReturnStub] ; use lea to load address instead of value of .FarReturnStub
push  rax        ; push 8-byte RIP
retfq

.FarReturnStub: ; Expects KernelDataSegmentSelector or UserDataSegmentSelector
   mov ss, r9w
   ret

; DummySysret: ; For later
 ;  sysretq