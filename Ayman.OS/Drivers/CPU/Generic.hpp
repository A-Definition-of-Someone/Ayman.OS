/**
 * @file Generic.hpp
 */
#pragma once
#include "Library.Neutral/Include/IntegerDefinition.hpp"
#include "SharedHeaders/CPUID.Definitions.hpp"
#include "Library.Neutral/Include/PrintTo/PrintTo.hpp"
#include "Library.Neutral/Include/String.Format/String.Format.hpp"
#include "SharedHeaders/CPU.Definitions.hpp"
#include "Library.Neutral/Include/Memory.Allocate/Memory.Allocate.hpp"
#include <new>

namespace CPU{
    void CPUProductDetails();
    bool HasRequiredCPUFeatures();
    bool hasx2APICSupport();

    UnsignedInt64 InitCPUCoresStructure();

    extern UnsignedInt64 NumberOfLogicalCores;
    extern UnsignedInt32 (*GetCurrentAPICID)();
    extern CPUCore* (*GetCPUCore)(UnsignedInt32 APICID);
};