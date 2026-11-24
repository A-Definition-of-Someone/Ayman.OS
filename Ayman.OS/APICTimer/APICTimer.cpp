/**
 * @file APICTimer.cpp
 * @cite Table 16-6 x2APIC Register AMD APM Vol 2
 */
#include "APICTimer.hpp"
#include "Drivers/CPU/Generic.hpp"
#include "MSR/MSR.hpp"

extern "C" UnsignedInt64 ReadMSR(UnsignedInt32 MSRIndex);
extern "C" void WriteMSR(UnsignedInt32 MSRIndex, UnsignedInt64 Content);
extern "C" void TimerStub();
extern "C" UnsignedInt64 InterruptArray[];

namespace APICTimer{

    void StartAPICTimerxAPIC(UnsignedInt32 DivideConfig, UnsignedInt32 InitialCount, UnsignedInt32 InterruptVector){
        volatile UnsignedInt32* DivideConfigRegister = reinterpret_cast<volatile UnsignedInt32*>(MSR::APICBaseAddress + DivideConfigurationRegisterOffset);
        volatile UnsignedInt32* InitialCountRegister = reinterpret_cast<volatile UnsignedInt32*>(MSR::APICBaseAddress + InitialCountRegisterOffset);
        volatile UnsignedInt32* APICLVTTimerRegister = reinterpret_cast<volatile UnsignedInt32*>(MSR::APICBaseAddress + 0x320);

        *DivideConfigRegister = DivideConfig;
        *InitialCountRegister = InitialCount;
        *APICLVTTimerRegister = InterruptVector | (1U << 17);
    }

    void StartAPICTimerx2APIC(UnsignedInt32 DivideConfig, UnsignedInt32 InitialCount, UnsignedInt32 InterruptVector){
        WriteMSR(0x83E, DivideConfig);
        WriteMSR(0x838, InitialCount);
        WriteMSR(0x832, InterruptVector | (1U << 17));
    }

    void(*_StartAPICTimer)(UnsignedInt32 DivideConfig, UnsignedInt32 InitialCount, UnsignedInt32 InterruptVector) = StartAPICTimerxAPIC;

    /**
     * @cite Figure 13-10 Intel SDM Volume 3
     * DivideConfig 
     * @cite Figure 13-11 Intel SDM Volume 3
     * InitialCount 
     * @cite Figure 13-8 Intel SDM Volume 3
     * InterruptVector 
     */
    void StartAPICTimer(UnsignedInt32 DivideConfig, UnsignedInt32 InitialCount, UnsignedInt32 InterruptVector){
        
        _StartAPICTimer(DivideConfig, InitialCount, InterruptVector);

        asm volatile("hlt");
    }

    void PausexAPICTimer(){
        volatile UnsignedInt32* APICLVTTimerRegister = reinterpret_cast<volatile UnsignedInt32*>(MSR::APICBaseAddress + 0x320);
        *APICLVTTimerRegister |= (1U << 16);
    }

    void Pausex2APICTimer(){
        UnsignedInt64 APICLVTTimerRegisterValue = ReadMSR(0x832);
        WriteMSR(0x832, APICLVTTimerRegisterValue |= (1U << 16));
    }

    void(*_PauseAPICTimer)() = PausexAPICTimer;

    void PauseAPICTimer(){
        
        asm volatile("hlt");

        _PauseAPICTimer();
    }

    void ResumexAPICTimer(){
        volatile UnsignedInt32* APICLVTTimerRegister = reinterpret_cast<volatile UnsignedInt32*>(MSR::APICBaseAddress + 0x320);
        *APICLVTTimerRegister &= ~(1U << 16);
    }

    void Resumex2APICTimer(){
        UnsignedInt64 APICLVTTimerRegisterValue = ReadMSR(0x832);
        WriteMSR(0x832, APICLVTTimerRegisterValue &= ~(1U << 16));
    }

    void(*_ResumeAPICTimer)() = ResumexAPICTimer;

    void ResumeAPICTimer(){
        _ResumeAPICTimer();

        asm volatile("hlt");
    }

    bool InstallTimerStub(UnsignedInt32 InterruptVector){
        if(InterruptVector < 32){return false;}
        InterruptArray[InterruptVector - 32] = (UnsignedInt64)&TimerStub;
        return true;
    }

    extern "C" void ThreadTimeTracker(ThreadContext* CurrentThread){
        CPUCore* Core = CPU::GetCPUCore(CPU::GetCurrentAPICID());
        if(Core == nullptr || CurrentThread == nullptr || Core->NumberOfActiveThreadContexts < 1){ return; }

        if(CurrentThread->TickCounter++ == MaxTicksPerThread){
            CurrentThread->TickCounter = 0;
            if(CurrentThread->Next != nullptr){ // Next Thread
                WriteMSR(0xC0000101, (UnsignedInt64)CurrentThread->Next);
            }else{ // Main Thread
                WriteMSR(0xC0000101, (UnsignedInt64)&Core->TC[0]);
            }
        }

    }
};