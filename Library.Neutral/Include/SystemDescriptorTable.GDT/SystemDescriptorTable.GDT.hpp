/**
 * @file SystemDescriptorTable.GDT.hpp
 */
#pragma once
#include "../IntegerDefinition.hpp"

namespace SDT{
    class [[gnu::packed]] SegmentSelector{
        private:
        UnsignedInt16 SS;

        public:
        /**
         * @param RPL Requestor Privilege Level (0 = Highest Privilege, 1,2 = Moderate Privilege, 3 = Least Privilege)
         * @param TI Table Indicator (0 = GDT, 1 =  LDT)
         * @param SI Selector Index Field (Index * 8 Bytes)
         */
        SegmentSelector(UnsignedInt8 RPL, UnsignedInt8 TI, UnsignedInt16 SI){
            SS = (RPL & 0x3) | ((TI & 1) << 2) | ((SI & 0x1FFF) << 3);
        }

        operator UnsignedInt16(){ return SS; }
    };

    class [[gnu::packed]] NullSegmentDescriptor{
        public:
        UnsignedInt64 Reserved{0};
    };
    /** Figure 4-20 Code Segment Descriptor - Long Mode - AMD APM VOL 2 */
    class [[gnu::packed]] CodeSegmentDescriptor{
        public:
        UnsignedInt32 Offset0{0};
        UnsignedInt32 Offset4; // D, L, P, DPL, C

        CodeSegmentDescriptor() = default;

        CodeSegmentDescriptor(UnsignedInt32 BaseAddress, UnsignedInt32 SegmentLimit, UnsignedInt8 G, UnsignedInt8 AVL, UnsignedInt8 R, UnsignedInt8 A, UnsignedInt8 D, UnsignedInt8 L, UnsignedInt8 P, UnsignedInt8 DPL, UnsignedInt8 C){
            Offset0 = (SegmentLimit & 0xFFFF) | ((BaseAddress & 0xFFFF) << 16);
            Offset4 = ((BaseAddress >> 16) & 0xFFFF) | ((A & 1) << 8) | ((R & 1) << 9) | ((C & 1) << 10) | 
            (1 << 11) | (1 << 12) | ((DPL & 0x3) << 13) | ((P & 1) << 15) | (((SegmentLimit >> 16) & 0xF) << 16) | 
            ((AVL & 1) << 20) | ((L & 1) << 21) | ((D & 1) << 22) | ((G & 1) << 23) | (((BaseAddress >> 24) & 0xFF) << 24);
        }
    };

    /** Figure 4-21 Data Segment Descriptor - Long Mode - AMD APM VOL 2 */
    class [[gnu::packed]] DataSegmentDescriptor{
        public:
        UnsignedInt32 Offset0{0};
        UnsignedInt32 Offset4; // P

        DataSegmentDescriptor() = default;

        DataSegmentDescriptor(UnsignedInt32 BaseAddress, UnsignedInt32 SegmentLimit, UnsignedInt8 G, UnsignedInt8 AVL, UnsignedInt8 W, UnsignedInt8 A, UnsignedInt8 DB, UnsignedInt8 P, UnsignedInt8 DPL, UnsignedInt8 E){
            Offset0 = (SegmentLimit & 0xFFFF) | ((BaseAddress & 0xFFFF) << 16);
            Offset4 = ((BaseAddress >> 16) & 0xFFFF) | ((A & 1) << 8) | ((W & 1) << 9) | ((E & 1) << 10) | 
            (0 << 11) | (1 << 12) | ((DPL & 0x3) << 13) | ((P & 1) << 15) | (((SegmentLimit >> 16) & 0xF) << 16) | 
            ((AVL & 1) << 20) | ((0 & 1) << 21) | ((DB & 1) << 22) | ((G & 1) << 23) | (((BaseAddress >> 24) & 0xFF) << 24);
        }
    };

    /** Figure 4-22 System Segment Descriptor - 64 Bit Mode - AMD APM VOL 2 */
    class [[gnu::packed]] SystemSegmentDescriptor{
        public:
        UnsignedInt32 Offset0; // Segment Limit, Base Address
        UnsignedInt32 Offset4; // Base Address, Type, DPL, P, Segment Limit, AVL, G
        UnsignedInt32 Offset8; // Base Address
        UnsignedInt32 Offset12{0};

        SystemSegmentDescriptor() = default;

        SystemSegmentDescriptor(UnsignedInt32 SegmentLimit, UnsignedInt64 BaseAddress, UnsignedInt8 Type, UnsignedInt8 DPL, UnsignedInt8 P, UnsignedInt8 AVL, UnsignedInt8 G){
            Offset0 = (SegmentLimit & 0xFFFF) | ((BaseAddress & 0xFFFF) << 16);
            Offset4 = ((BaseAddress >> 16) & 0xFF) | ((Type & 0xF) << 8) | ((DPL & 0x3) << 13) | ((P & 1) << 15) |
            (((SegmentLimit >> 16) & 0xF) << 16) | ((AVL & 1) << 20) | ((G & 1) << 23) | (((BaseAddress >> 24) & 0xFF) << 24);
            Offset8 = (BaseAddress >> 32) & 0xFFFFFFFF;
        }
    };

    class [[gnu::packed]] GlobalDescriptorTable{
        public:
        NullSegmentDescriptor NoDescriptor;
        CodeSegmentDescriptor KernelCSD;
        DataSegmentDescriptor KernelDSD;
        DataSegmentDescriptor UserDSD;
        CodeSegmentDescriptor UserCSD;
        SystemSegmentDescriptor TSS;

        GlobalDescriptorTable(
            NullSegmentDescriptor NoDescriptor,
            CodeSegmentDescriptor KernelCSD,
            DataSegmentDescriptor KernelDSD,
            DataSegmentDescriptor UserDSD,
            CodeSegmentDescriptor UserCSD,
            SystemSegmentDescriptor TSS
        ):NoDescriptor(NoDescriptor),  KernelCSD(KernelCSD), KernelDSD(KernelDSD), UserDSD(UserDSD), UserCSD(UserCSD),TSS(TSS){}

        UnsignedInt16 GetSelectorIndexForTSS(){
            return ((UnsignedInt64)&TSS - (UnsignedInt64)this) / sizeof(CodeSegmentDescriptor);
        }
        UnsignedInt16 GetSelectorIndexForKernelCodeSegment(){
            return ((UnsignedInt64)&KernelCSD - (UnsignedInt64)this) / sizeof(CodeSegmentDescriptor);
        }
        UnsignedInt16 GetSelectorIndexForKernelDataSegment(){
            return ((UnsignedInt64)&KernelDSD - (UnsignedInt64)this) / sizeof(DataSegmentDescriptor);
        }
        UnsignedInt16 GetSelectorIndexForUserCodeSegment(){
            return ((UnsignedInt64)&UserCSD - (UnsignedInt64)this) / sizeof(CodeSegmentDescriptor);
        }
        UnsignedInt16 GetSelectorIndexForUserDataSegment(){
            return ((UnsignedInt64)&UserDSD - (UnsignedInt64)this) / sizeof(DataSegmentDescriptor);
        }
    };
    class [[gnu::packed]] GlobalDescriptorTableRegister{
        public:
        UnsignedInt16 GDTLimit{0}; // sizeof(GDT) - 1, last valid Byte belonging to GDT
        UnsignedInt64 GDTBaseAddress{0};

        GlobalDescriptorTableRegister(UnsignedInt16 GDTLimit, UnsignedInt64 GDTBaseAddress): GDTLimit(GDTLimit), GDTBaseAddress(GDTBaseAddress){}
    };
};