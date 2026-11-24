/**
 * @file APICTimer.hpp
 */
#pragma once
#include "Library.Neutral/Include/IntegerDefinition.hpp"

namespace APICTimer{
    constexpr UnsignedInt64 DivideConfigurationRegisterOffset{0x03E0};
    constexpr UnsignedInt64 InitialCountRegisterOffset{0x380};
    bool InstallTimerStub(UnsignedInt32 InterruptVector);
    
    /**
     * @cite Figure 13-10 Intel SDM Volume 3
     * DivideConfig 
     * @cite Figure 13-11 Intel SDM Volume 3
     * InitialCount 
     * @cite Figure 13-8 Intel SDM Volume 3
     * InterruptVector 
     */
    void StartAPICTimer(UnsignedInt32 DivideConfig, UnsignedInt32 InitialCount, UnsignedInt32 InterruptVector);
    void PauseAPICTimer();
    void ResumeAPICTimer();

    extern void(*_ResumeAPICTimer)();
    extern void(*_PauseAPICTimer)();
    extern void(*_StartAPICTimer)(UnsignedInt32 DivideConfig, UnsignedInt32 InitialCount, UnsignedInt32 InterruptVector);

    void StartAPICTimerx2APIC(UnsignedInt32 DivideConfig, UnsignedInt32 InitialCount, UnsignedInt32 InterruptVector);
    void Pausex2APICTimer();
    void Resumex2APICTimer();

};