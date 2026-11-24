; SerialPortDriver.nasm

section .text
global SubmitChar

CheckLineStatusRegister:
    mov dx, 0x3FD ; 0x3F8 + 5, COM 1, Offset Line Status Register
    in al, dx
    test al, 0x20 ; Check 5th bit if its empty, result will be 1
    jz CheckLineStatusRegister

; dil = CHAR8
; extern "C" VOID SubmitChar(CHAR8 Character);
SubmitChar:
    ;call CheckLineStatusRegister
    mov dx, 0x3F8
    mov al, dil
    out dx, al
    ret