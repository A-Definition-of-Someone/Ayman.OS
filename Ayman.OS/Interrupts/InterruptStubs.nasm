; InterruptStubs.nasm

%include "../SharedHeaders/BackupRestoreRegisterMacros.inc"

section .text
extern SimplyAcknowledgeInterrupt

InterruptStub:
    BackupRegisters
       
    call SimplyAcknowledgeInterrupt

    RestoreRegisters

    iretq

section .data
global InterruptArray

align 8
    InterruptArray:
    %rep 224
    dq InterruptStub
    %endrep