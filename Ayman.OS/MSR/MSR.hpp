/**
 * @file MSR.hpp
 */
#pragma once
#include "Library.Neutral/Include/PrintTo/PrintTo.hpp"
#include "Library.Neutral/Include/String.Format/String.Format.hpp"
#include "String.Format/String.Format.hpp"

namespace MSR{
    UnsignedInt64 InitMSRRegisters();
    /*UnsignedInt64 PrepareReloadCS(UnsignedInt16 KernelCode_SegmentSelector, UnsignedInt16 KernelData_SegmentSelector);*/
    extern UnsignedInt64 APICBaseAddress;

    namespace Index{
        constexpr UINT64 EFER{0xC0000080};
        constexpr UINT64 STAR{0xC0000081};
        constexpr UINT64 LSTAR{0xC0000082};
        constexpr UINT64 CSTAR{0xC0000083};
    };
};