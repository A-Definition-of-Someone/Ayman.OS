/**
 * @file SystemDescriptorTable.TSS.cpp
 */
#pragma once
#include "../IntegerDefinition.hpp"

namespace SDT{
    /** Figure 12-8 TSS Format for Long Mode AMD APM Vol 2  */
    class [[gnu::packed]] TaskStateSegment{
        public:
        UnsignedInt32 Reserved0h;
        UnsignedInt64 RSP0;
        UnsignedInt64 RSP1;
        UnsignedInt64 RSP2;
        UnsignedInt64 Reserved1Ch;
        UnsignedInt64 IST1;
        UnsignedInt64 IST2;
        UnsignedInt64 IST3;
        UnsignedInt64 IST4;
        UnsignedInt64 IST5;
        UnsignedInt64 IST6;
        UnsignedInt64 IST7;
        UnsignedInt64 Reserved5Ch;
        UnsignedInt16 Reserved64h;
        UnsignedInt16 IOMapBaseAddress;

        TaskStateSegment(UnsignedInt64 RSP0, UnsignedInt64 RSP1, UnsignedInt64 IST1, UnsignedInt64 IST2):RSP0(RSP0), RSP1(RSP1), IST1(IST1), IST2(IST2){}
    };
};