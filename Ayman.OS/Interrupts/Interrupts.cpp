/**
 * @file Interrupts.cpp
 */
#include "Interrupts.hpp"

extern "C" void WriteMSR(UnsignedInt32 MSRIndex, UnsignedInt64 Content);

namespace Interrupts{
    void ClearEOIRegisterxAPIC(){
        volatile UnsignedInt32* EOIRegister = reinterpret_cast<volatile UnsignedInt32*>(MSR::APICBaseAddress + EOIRegisterOffset);
        *EOIRegister = 0;
    }
    void ClearEOIRegisterx2APIC(){
        WriteMSR(0x80B, 0);
    }

    void(*ClearEOI)() = ClearEOIRegisterxAPIC;

    extern "C" void SimplyAcknowledgeInterrupt(){
        ClearEOI();
    }
}