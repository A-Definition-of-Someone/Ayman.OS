/**
 * @file MSR.cpp
 * @cite https://sandpile.org/x86/msr.htm
 */
#include "MSR.hpp"
#include "SharedHeaders/EDK2Headers.hpp"

extern "C" UINT64 ReadMSR(UINT32 MSRIndex);
extern "C" VOID WriteMSR(UINT32 MSRIndex, UINT64 Content);
/*extern "C" VOID DummySysret();*/

namespace MSR{
    UnsignedInt64 APICBaseAddress{0};

    UnsignedInt64 InitMSRRegisters(){
        PrintTo::Everything("======\n\n", 300);
        
        UnsignedInt64 Status = EFI_SUCCESS;
        
        APICBaseAddress = ((ReadMSR(0x1B) >> 12) & 0xFFFFFF) * EFI_PAGE_SIZE;
        
        PrintTo::Everything("\n======\n", 300);
        return Status;
    }

    /** 6.1.1 Syscall and Sysret AMD APM Vol 2  */
    /** As long as Data Segment Descriptor comes after Code Segment Descriptor, No Need to worry about providing Data Segment Desc for Syscall */
    /*
    UnsignedInt64 PrepareReloadCS(UnsignedInt16 KernelCode_SegmentSelector, UnsignedInt16 KernelData_SegmentSelector){
        PrintTo::Everything("======\n\n", 300);
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        
        UnsignedInt64 Status = EFI_SUCCESS;
        UINT64 EFER = ReadMSR(Index::EFER);
        PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "EFER SCE: %llu\n", 20, EFER & 1), 50);
        if((EFER & 1) == 0){ // Syscall not enabled! Proceed to Enable them
            WriteMSR(Index::EFER, EFER | 1);
            EFER = ReadMSR(Index::EFER); // Read Again
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "EFER SCE After Enabled: %llu\n", 50, EFER & 1), 100);
            if((EFER & 1) == 0){
                Status = EFI_NOT_READY;
                PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "EFER SCE Enabling Status: %llu %r\n", 70, EFER & 1, Status), 100);
            }
        }
        WriteMSR(Index::STAR, ((UINT64)KernelCode_SegmentSelector << 32) | ((UINT64)KernelData_SegmentSelector << 48));
        WriteMSR(Index::LSTAR, (UINT64)DummySysret);
        
        PrintTo::Everything("\n======\n", 300);
        return Status;
    }
    */
};