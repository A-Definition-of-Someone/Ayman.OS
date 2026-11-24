; ExceptionStubs.nasm

%include "../SharedHeaders/BackupRestoreRegisterMacros.inc"

; Parameter = NameOfError
%macro ExceptionWithErrorCode 1
    ISR_%1:
        BackupRegisters
        mov rdi, .STR_%1
        mov rsi, [rsp]
        call WithErrorCode

        RestoreRegisters

        add rsp, 8 ; so stack moves away from error code and into the last RIP before crash, resuming the instruction that previously caused crash
        iretq
    .STR_%1:
        db %str(%1), 0
%endmacro

; Parameter = NameOfError
%macro ExceptionNoErrorCode 1
    ISR_%1:
        BackupRegisters
        mov rdi, .STR_%1
       
        call WithNoErrorCode

        RestoreRegisters

        iretq
    .STR_%1:
        db %str(%1), 0
%endmacro

section .text
extern WithErrorCode
extern WithNoErrorCode

ExceptionNoErrorCode DivideError
ExceptionNoErrorCode DebugException
ExceptionNoErrorCode NMIInterrupt
ExceptionNoErrorCode Breakpoint
ExceptionNoErrorCode Overflow
ExceptionNoErrorCode BOUNDRangeExceeded
ExceptionNoErrorCode InvalidOpcode
ExceptionNoErrorCode DeviceNotAvailable
ExceptionWithErrorCode DoubleFault
ExceptionNoErrorCode CoprocessorSegmentOverrun
ExceptionWithErrorCode InvalidTSS
ExceptionWithErrorCode SegmentNotPresent
ExceptionWithErrorCode StackSegmentFault
ExceptionWithErrorCode GeneralProtection
ExceptionWithErrorCode PageFault
ExceptionNoErrorCode IntelReserved ; 0x0F or 15th ISR is Intel Reserved
ExceptionNoErrorCode x87FPUFloatingPointError
ExceptionWithErrorCode AlignmentCheck
ExceptionNoErrorCode MachineCheck
ExceptionNoErrorCode SIMDFloatingPointException
ExceptionNoErrorCode IntelReserved2 ; 20th ISR is Intel Reserved
ExceptionWithErrorCode ControlProtectionException
; ExceptionNoErrorCode VirtualizationException

; 0x16 - 0x1F or 22 - 31 ISR is for CPU exception vectors (I'm lazy to include these)

section .data
global ExceptionArray

    align 8
    ExceptionArray dq ISR_DivideError, ISR_DebugException, ISR_NMIInterrupt, ISR_Breakpoint, ISR_Overflow, \
    ISR_BOUNDRangeExceeded, ISR_InvalidOpcode, ISR_DeviceNotAvailable, ISR_DoubleFault, ISR_CoprocessorSegmentOverrun, \
    ISR_InvalidTSS, ISR_SegmentNotPresent, ISR_StackSegmentFault, ISR_GeneralProtection, ISR_PageFault, ISR_IntelReserved, \
    ISR_x87FPUFloatingPointError, ISR_AlignmentCheck, ISR_MachineCheck, ISR_SIMDFloatingPointException, ISR_IntelReserved2, \
    ISR_ControlProtectionException