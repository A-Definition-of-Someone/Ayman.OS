/**
 * @file Generic.cpp
 */
#include "Generic.hpp"
#include "SharedHeaders/EDK2Headers.hpp"
#include "Interrupts/Interrupts.hpp"
#include "APICTimer/APICTimer.hpp"
namespace CPU{
    extern "C" void CPUID(UnsignedInt32 FunctionNumber, UnsignedInt32 HierarchyLevel, CPUIDResult* Result);

    UnsignedInt64 NumberOfLogicalCores{0};
    CPUCore* CPUCores{nullptr};

    UnsignedInt32 GetCurrentxAPICID();
    UnsignedInt32 GetCurrentx2APICID();
    UnsignedInt32 (*GetCurrentAPICID)() = GetCurrentxAPICID;

    CPUCore* GetCPUCorexAPIC(UnsignedInt32 APICID);
    CPUCore* GetCPUCorex2APIC(UnsignedInt32 APICID);
    CPUCore* (*GetCPUCore)(UnsignedInt32 APICID) = GetCPUCorexAPIC;

    void CPUProductDetails(){
        CPUIDResult Result;
        
        CPUID(0x0, 0, &Result);
        char VendorString[13];
        Memory::Clear::MemoryByBytes(&VendorString[0], 12);
        VendorString[12] = '\0';

        String::Format::CopyString(&VendorString[0], (const char*)&Result.ebx, 12);

        const UnsignedInt64 StringBufferSize = 300;
        char StringBuffer[StringBufferSize];
        

        CPUID(0x1, 0, &Result);
        UnsignedInt8 Stepping = Result.eax & 0xF;
        UnsignedInt8 BaseModel = (Result.eax >> 4) & 0xF;
        UnsignedInt8 BaseFamily = (Result.eax >> 8) & 0xF;
        UnsignedInt8 ExtModel = (Result.eax >> 16) & 0xF;
        UnsignedInt8 ExtFamily = (Result.eax >> 20) & 0xFF;

        PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
            "\n"
            "CPUProductDetails:\n"
            "<Vendor>: %a\n"
            "<Stepping>: %u8\n"
            "<BaseModel>: %u8\n"
            "<BaseFamily>: %u8\n"
            "<ExtModel>: %u8\n"
            "<ExtFamily>: %u8\n", 
            200, &VendorString[0], Stepping, BaseModel, BaseFamily, ExtModel, ExtFamily), 300);
    }

    bool HasRequiredCPUFeatures(){
        CPUIDResult Result;

        CPUID(0x00, 0, &Result);
        bool ExtendedFunctionSupport = Result.eax >= 0xB;

        if(!ExtendedFunctionSupport){ return false; }

        CPUID(0x0B, 1, &Result);
        UnsignedInt16 CPUCores = (UnsignedInt16)Result.ebx;
        NumberOfLogicalCores = CPUCores;
        bool CPUCoresMulti = CPUCores > 1;

        CPUID(0x01, 0, &Result);
        bool APICSupport = (Result.edx >> 9) & 1; 
        bool SysEnterSysExitSupport =  (Result.edx >> 11) & 1; 

        const UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];

        PrintTo::Everything(String::Format::ToString(StringBuffer, StringBufferSize, 
            "\n"
            "CPUProductDetails:\n"
            "<ExtendedFunctionSupport>: %b\n"
            "<MultiCpuCores>: %b\n"
            "<APICSupport>: %b\n"
            "<SysEnterSysExitSupport>: %b\n", 
            300, ExtendedFunctionSupport, CPUCoresMulti, APICSupport, SysEnterSysExitSupport), 300);

        return ExtendedFunctionSupport && CPUCoresMulti && APICSupport && SysEnterSysExitSupport;
    }

    bool hasx2APICSupport(){
        CPUIDResult Result;

        CPUID(0x1, 0, &Result);
        bool isx2APICSupported = (Result.ecx >> 21) & 1;

        const UnsignedInt64 StringBufferSize = 300;
        char StringBuffer[StringBufferSize];

        PrintTo::Everything(String::Format::ToString(StringBuffer, StringBufferSize, 
            "\n"
            "hasx2APICSupport:\n"
            "<isx2APICSupported>: %b\n", 
            200, isx2APICSupported), 300);

        return isx2APICSupported;
    }

    UnsignedInt64 InitCPUCoresStructure(){
        EFI_STATUS Status = EFI_SUCCESS;
        if(NumberOfLogicalCores == 0){ return EFI_NOT_STARTED;}
        UnsignedInt64 BufferStringSize{300};
        char BufferString[BufferStringSize];
        Status = Memory::Allocate::MemoryAddress(sizeof(CPUCore) * NumberOfLogicalCores, 16, false, (void**)&CPUCores);
        if(EFI_ERROR(Status)){
            PrintTo::Everything(String::Format::ToString(&BufferString[0], BufferStringSize, "InitCPUCoresStructure: %r\n", 200, Status), 300);
            return Status;
        }
        
        /** Check if x2APIC is supported */
        /** Map APICID to CPU Core */
        if(hasx2APICSupport()){
            GetCurrentAPICID = GetCurrentx2APICID;
            GetCPUCore = GetCPUCorex2APIC;
            Interrupts::ClearEOI = Interrupts::ClearEOIRegisterx2APIC;
            APICTimer::_StartAPICTimer = APICTimer::StartAPICTimerx2APIC;
            APICTimer::_PauseAPICTimer = APICTimer::Pausex2APICTimer;
            APICTimer::_ResumeAPICTimer = APICTimer::Resumex2APICTimer;

            new(&CPUCores[0]) CPUCore(
                GetCurrentxAPICID(),
                GetCurrentx2APICID()
            );
        }else{
            new(&CPUCores[0]) CPUCore(
                GetCurrentxAPICID(),
                0
            );
        }

        Status = CPUCores[0].SetUpTSS(
            (UnsignedInt64)&CPUCores[0].TC[0].RSP0, 
            (UnsignedInt64)&CPUCores[0].TC[0].RSP1, 
            (UnsignedInt64)&CPUCores[0].TC[0].IST1, 
            (UnsignedInt64)&CPUCores[0].TC[0].IST2
        );
        if(EFI_ERROR(Status)){
            PrintTo::Everything(String::Format::ToString(&BufferString[0], BufferStringSize, "InitCPUCoresStructure::SetUpTSS: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }

        Status = CPUCores[0].SetUpIDT(SDT::SegmentSelector(0, 0, CPUCores[0].GDTPointer->GetSelectorIndexForKernelCodeSegment()));
        if(EFI_ERROR(Status)){
            PrintTo::Everything(String::Format::ToString(&BufferString[0], BufferStringSize, "InitCPUCoresStructure::SetUpIDT: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }

        Status = CPUCores[0].SetUpGDT(
            SDT::CodeSegmentDescriptor(0, MAX_UINT32, 0, 0, 1, 0, 0, 1, 1, 0, 0), // Kernel Code
            SDT::DataSegmentDescriptor(0, __UINT32_MAX__, 0, 0, 1, 0, 1, 1, 0, 0), // Kernel Data
            SDT::DataSegmentDescriptor(0, __UINT32_MAX__, 0, 0, 1, 0, 1, 1, 3, 0), // User Data
            SDT::CodeSegmentDescriptor(0, MAX_UINT32, 0, 0, 1, 0, 0, 1, 1, 3, 0), // User Code
            SDT::SystemSegmentDescriptor(sizeof(SDT::TaskStateSegment) - 1, (UINT64)CPUCores[0].TSSPointer, 9, 0, 1, 0, 0)
        );
        if(EFI_ERROR(Status)){
            PrintTo::Everything(String::Format::ToString(&BufferString[0], BufferStringSize, "InitCPUCoresStructure::SetUpGDT: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }

        PrintTo::Everything(String::Format::ToString(&BufferString[0], BufferStringSize, 
            "\n"
            "InitCPUCoresStructure: %a\n"
            "<xAPICID>: %u\n"
            "<x2APICID>: %u\n", 
            200, String::Format::ConvertEFIStatus(Status), CPUCores[0].xAPICID, CPUCores[0].x2APICID), 300);
        
        return Status;
    }

    UnsignedInt32 GetCurrentxAPICID(){
        CPUIDResult Result;

        CPUID(0x1, 0, &Result);

        return (Result.ebx >> 24) & 0xFF;
    }

    UnsignedInt32 GetCurrentx2APICID(){
        CPUIDResult Result;

        CPUID(0xB, 0, &Result);

        return Result.edx;
    }

    CPUCore* GetCPUCorexAPIC(UnsignedInt32 APICID){
        if(CPUCores == nullptr){ return nullptr; }
        for (UnsignedInt64 CoreIndex = 0; CoreIndex < NumberOfLogicalCores; CoreIndex++)
        {
            if(CPUCores[CoreIndex].xAPICID == APICID){ return &CPUCores[CoreIndex]; }
        }
        return nullptr;
    }

    CPUCore* GetCPUCorex2APIC(UnsignedInt32 APICID){
        if(CPUCores == nullptr){ return nullptr; }
        for (UnsignedInt64 CoreIndex = 0; CoreIndex < NumberOfLogicalCores; CoreIndex++)
        {
            if(CPUCores[CoreIndex].x2APICID == APICID){ return &CPUCores[CoreIndex]; }
        }
        return nullptr;
    }

};