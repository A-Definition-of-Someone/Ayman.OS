/**
 * @file SystemDescriptorTable.IDT.hpp
 */
#pragma once
#include "../IntegerDefinition.hpp"

namespace SDT{
    extern "C" UnsignedInt64 ExceptionArray[];
    extern "C" UnsignedInt64 InterruptArray[];

    constexpr UnsignedInt16 IDTSize{256};
    constexpr UnsignedInt64 AmountofExceptions{22};
    constexpr UnsignedInt64 AmountofInterrupts{224};

    /** Figure 4-24. Interrupt-Gate and Trap-Gate Descriptors—Long Mode */
    class [[gnu::packed]] InterruptGate{
        public:
        UnsignedInt32 Offset0; // Target Offset, Target Selector
        UnsignedInt32 Offset4; // IST, TYPE, DPL, P, , Target Offset
        UnsignedInt32 Offset8; // Target Offset
        UnsignedInt32 Reserved;

        InterruptGate(UnsignedInt64 TargetOffset, UnsignedInt16 TargetSelector, UnsignedInt8 IST, UnsignedInt8 Type, UnsignedInt8 DPL, UnsignedInt8 P){
            Offset0 = (TargetOffset & 0xFFFF) | (TargetSelector << 16);
            Offset4 = (IST & 0x3) | ((Type & 0xF) << 8) | ((DPL & 0x3) << 13) | ((P & 1) << 15) | (((TargetOffset >> 16) & 0xFFFF) << 16);
            Offset8 = ((TargetOffset >> 32) & 0xFFFFFFFF);
        }

        void UpdateTargetOffset(UnsignedInt64 TargetOffset){
            Offset0 = (TargetOffset & 0xFFFF);
            Offset4 = (((TargetOffset >> 16) & 0xFFFF) << 16);
            Offset8 = ((TargetOffset >> 32) & 0xFFFFFFFF);
        }
    };

    class [[gnu::packed]] InterruptDescriptorTableRegister{
        public:
        UnsignedInt16 IDTLimit{0}; // sizeof(IDT) - 1, last valid Byte belonging to IDT
        UnsignedInt64 IDTBaseAddress{0};

        InterruptDescriptorTableRegister(UnsignedInt16 IDTLimit, UnsignedInt64 IDTBaseAddress): IDTLimit(IDTLimit), IDTBaseAddress(IDTBaseAddress){}
    };
};