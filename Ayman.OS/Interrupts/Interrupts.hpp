/**
 * @file Interrupts.hpp
 */
#pragma once
#include "Library.Neutral/Include/IntegerDefinition.hpp"
#include "MSR/MSR.hpp"

namespace Interrupts{
    constexpr UnsignedInt64 EOIRegisterOffset{0x0B0};
    void ClearEOIRegisterx2APIC();
    extern void (*ClearEOI)();
};