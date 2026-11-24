#include "Library.Neutral/Include/IntegerDefinition.hpp"
#include "Library.Neutral/Include/SystemDescriptorTable.GDT/SystemDescriptorTable.GDT.hpp"
#include "Library.Neutral/Include/SystemDescriptorTable.IDT/SystemDescriptorTable.IDT.hpp"
#include "Library.Neutral/Include/SystemDescriptorTable.TSS/SystemDescriptorTable.TSS.hpp"
#include "String.Format/String.Format.hpp"
#include "Library.Neutral/Include/Memory.Allocate/Memory.Allocate.hpp"
#include <new>
constexpr UnsignedInt64 NumberOf8Bytes{8000}; // Make sure to change this value in ThreadContextStruc.inc as well
constexpr UnsignedInt64 TotalThreadContexts{5};
constexpr UnsignedInt64 MaxTicksPerThread{150};
class [[gnu::packed]] __HandoverToKernel{
    public:
    UnsignedInt64 CR3;
    UnsignedInt64 GDTR;
    UnsignedInt64 IDTR;
    UnsignedInt16 TSSSelector;
    UnsignedInt16 KernelCodeSegmentSelector;
    UnsignedInt16 KernelDataSegmentSelector;
    UnsignedInt64 TopStackAddress;
};
class ThreadContext{
    public:
    UnsignedInt64 ThreadID;
    UnsignedInt64 RSP0[NumberOf8Bytes];
    UnsignedInt64 RSP1[NumberOf8Bytes];
    UnsignedInt64 IST1[NumberOf8Bytes];
    UnsignedInt64 IST2[NumberOf8Bytes];
    UnsignedInt64 rax;
    UnsignedInt64 rcx;
    UnsignedInt64 rdx;
    UnsignedInt64 rbx;
    UnsignedInt64 rbp;
    UnsignedInt64 rsi;
    UnsignedInt64 rdi;
    UnsignedInt64 r8;
    UnsignedInt64 r9;
    UnsignedInt64 r10;
    UnsignedInt64 r11;
    UnsignedInt64 r12;
    UnsignedInt64 r13;
    UnsignedInt64 r14;
    UnsignedInt64 r15;
    UnsignedInt64 rip;
    UnsignedInt64 rsp;
    UnsignedInt64 rflags;
    UnsignedInt64 cs;
    UnsignedInt64 ss;
    UnsignedInt64 TickCounter{0};
    ThreadContext* Next{nullptr};
    ThreadContext* Previous{nullptr};
    bool ResumeFromSavedPoint{false};
};
class CPUCore{
    public:
    UnsignedInt32 xAPICID{0};
    UnsignedInt32 x2APICID{0};

    SDT::GlobalDescriptorTable* GDTPointer{nullptr};
    SDT::GlobalDescriptorTableRegister* GDTRPointer{nullptr};
    SDT::InterruptGate* IDTPointer{nullptr};
    SDT::InterruptDescriptorTableRegister* IDTRPointer{nullptr};
    SDT::TaskStateSegment* TSSPointer{nullptr};

    ThreadContext TC[TotalThreadContexts];
    ThreadContext* NonBusyTCHead{nullptr};
    ThreadContext* NonBusyTCTail{nullptr};
    ThreadContext* BusyTCHead{nullptr};
    ThreadContext* BusyTCTail{nullptr};
    UnsignedInt64 NumberOfActiveThreadContexts{1}; // 1 Because Default Thread = Main Thread

    CPUCore(UnsignedInt32 xAPICID, UnsignedInt32 x2APICID): xAPICID(xAPICID), x2APICID(x2APICID){
        if(TotalThreadContexts == 2){
            NonBusyTCHead = &TC[1];
            NonBusyTCTail = &TC[1];
        }else if(TotalThreadContexts > 2){
            NonBusyTCHead = &TC[1];
            ThreadContext* Cursor = NonBusyTCHead;
            for (UnsignedInt64 TCIndex = 2; TCIndex < TotalThreadContexts; TCIndex++)
            {
                Cursor->Next = &TC[TCIndex];
                Cursor = Cursor->Next;
            }
            NonBusyTCTail = &TC[TotalThreadContexts - 1];
        }
       BusyTCHead = &TC[0];
       BusyTCTail = &TC[0]; 
    }

    UnsignedInt64 SetUpTSS(UnsignedInt64 RSP0, UnsignedInt64 RSP1, UnsignedInt64 IST1, UnsignedInt64 IST2){
        UnsignedInt64 Status = Memory::Allocate::MemoryAddress(sizeof(SDT::TaskStateSegment), 16, false, (void**)&TSSPointer);
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        if(Status != 0){
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "CPUCore::SetUpTSS: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }
        new(TSSPointer) SDT::TaskStateSegment(
            RSP0,
            RSP1,
            IST1,
            IST2
        );

        PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "CPUCore::SetUpTSS: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
        return Status;
    }

    UnsignedInt64 SetUpIDT(UnsignedInt16 TargetSelector){
        UnsignedInt64 Status = Memory::Allocate::MemoryAddress(sizeof(SDT::InterruptGate) * SDT::IDTSize, 16, false, (void**)&IDTPointer);
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        if(Status != 0){
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "CPUCore::SetUpIDT::IDT: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }
        for (UnsignedInt64 ExceptionIndex = 0; ExceptionIndex < SDT::AmountofExceptions; ExceptionIndex++)
        {
            new(&IDTPointer[ExceptionIndex]) SDT::InterruptGate(
                (UnsignedInt64)&SDT::ExceptionArray[ExceptionIndex],
                TargetSelector,
                1,
                14,
                0,
                1
            );
        }
        for (UnsignedInt64 InterruptIndex = 0; InterruptIndex < SDT::AmountofInterrupts; InterruptIndex++)
        {
            new(&IDTPointer[32 + InterruptIndex]) SDT::InterruptGate(
                (UnsignedInt64)&SDT::ExceptionArray[InterruptIndex],
                TargetSelector,
                2,
                14,
                0,
                1
            );
        }

        Status = Memory::Allocate::MemoryAddress(sizeof(SDT::InterruptDescriptorTableRegister), 16, false, (void**)&IDTRPointer);
        if(Status != 0){
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "CPUCore::SetUpIDT::IDTR: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }
        new(IDTRPointer) SDT::InterruptDescriptorTableRegister(
            (sizeof(SDT::InterruptGate) * SDT::IDTSize) - 1,
            (UnsignedInt64) IDTPointer
        );

        PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "CPUCore::SetUpIDT: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
        return Status;
    }

    UnsignedInt64 SetUpGDT(
        SDT::CodeSegmentDescriptor KernelCSD, 
        SDT::DataSegmentDescriptor KernelDSD, 
        SDT::DataSegmentDescriptor UserDSD, 
        SDT::CodeSegmentDescriptor UserCSD, 
        SDT::SystemSegmentDescriptor TSS
    ){
        UnsignedInt64 Status = Memory::Allocate::MemoryAddress(sizeof(SDT::GlobalDescriptorTable), 16, false, (void**)&GDTPointer);
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        if(Status != 0){
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "CPUCore::SetUpGDT::GDT: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }
        new(GDTPointer) SDT::GlobalDescriptorTable(
            SDT::NullSegmentDescriptor(),
            KernelCSD,
            KernelDSD,
            UserDSD,
            UserCSD,
            TSS
        );
        Status = Memory::Allocate::MemoryAddress(sizeof(SDT::GlobalDescriptorTableRegister), 16, false, (void**)&GDTRPointer);
        if(Status != 0){
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "CPUCore::SetUpGDT::GDTR: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }
        new(GDTRPointer) SDT::GlobalDescriptorTableRegister(
            sizeof(SDT::GlobalDescriptorTable) - 1,
            (UnsignedInt64)GDTPointer
        );

        PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "CPUCore::SetUpGDT: %a\n", 200, String::Format::ConvertEFIStatus(Status)), 300);
        return Status;
    }
};