/**
 * @file Bootloader.cpp
 */
#include "Bootloader.hpp"

extern "C" UINT64 __start_text[];
extern "C" UINT64 __start_data[];

extern "C" void HandoverToKernel(__HandoverToKernel* HandoverDetails);

extern "C" EFI_STATUS EFIAPI UefiMain(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
){
    EFI_STATUS Status = EFI_SUCCESS;
    PrintTo::Everything("=== Bootloader ===\n", 300);

    const UINT64 StringBufferSize = 300;
    char StringBuffer[StringBufferSize];

    /** Show Text Region and Data Region Start */
    PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "__start_text: %llx\n", 100, __start_text), 200);
    PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "__start_data: %llx\n", 100, __start_data), 200);

    /** Get CPU Capabilities */
    CPU::CPUProductDetails();
    
    if(!CPU::HasRequiredCPUFeatures()){
        Status = EFI_NOT_READY;
        return Status;
    }
    
    Status = Memory::Allocate::InitAllocation(1000, 1000);
    if(EFI_ERROR(Status)){ return Status; }

    Status = CPU::InitCPUCoresStructure();
    if(EFI_ERROR(Status)){ return Status; }

    Status = MSR::InitMSRRegisters();

    if(!APICTimer::InstallTimerStub(0x20)){
        Status = EFI_INVALID_PARAMETER;
        return Status;
    }

    PrintTo::Everything("=== End Bootloader ===\n", 300);

    
    return Status;
}