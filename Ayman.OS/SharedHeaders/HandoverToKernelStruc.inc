; HandoverToKernelStruc.inc

struc HandoverToKernelStruc
    .CR3: resq 1;
    .GDTR: resq 1;
    .IDTR: resq 1;
    .TSSSelector: resw 1;
    .KernelCodeSegmentSelector: resw 1;
    .KernelDataSegmentSelector: resw 1;
    .TopStackAddress: resq 1;
endstruc