/**
 * @file Memory.Allocate.hpp
 */
#pragma once
#include "../IntegerDefinition.hpp"
#include "../PrintTo/PrintTo.hpp"
#include "../String.Format/String.Format.hpp"
#include "../Memory.Clear/Memory.Clear.hpp"

namespace Memory::Allocate{
    class MemoryNode{
        public:
        UnsignedInt64 ActualAllocatedAddress{0};
        UnsignedInt64 AlignedAllocatedAddress{0};
        UnsignedInt64 ActualSizeInBytesAllocated{0}; // Size Allocated, due to alignment, could be more than the Size User requested
        bool is32BitAddressing{false};

        MemoryNode* Next{nullptr};
        MemoryNode* Previous{nullptr};

        MemoryNode(UnsignedInt64 ActualAllocatedAddress, UnsignedInt64 AlignedAllocatedAddress, UnsignedInt64 ActualSizeInBytesAllocated, bool is32BitAddressing): 
        ActualAllocatedAddress(ActualAllocatedAddress), AlignedAllocatedAddress(AlignedAllocatedAddress), ActualSizeInBytesAllocated(ActualSizeInBytesAllocated),
        is32BitAddressing(is32BitAddressing){}
    };
    UnsignedInt64 InitAllocation(UnsignedInt64 NumberOfPages64BitAddressing, UnsignedInt64 NumberOfPages32BitAddressing);
    UnsignedInt64 AlignAddress(UnsignedInt64 AddressToBeAligned, UnsignedInt64 AlignByBytes);
    bool FreeMemory(void* Ptr);
    UnsignedInt64 MemoryAddress(UnsignedInt64 SizeInBytes, UnsignedInt64 AlignByBytes, bool is32BitAddressing, void** Ptr);
};
namespace Memory::Allocate::Address64Bit{
    extern UnsignedInt64 InitialAddress; // First Address to be allocated
    extern UnsignedInt64 NextAddress; // Next Address for Allocation
    extern UnsignedInt64 OutsideRangeAddress; // Any Address matching or above this Address is Outside of the Range of Allocated Addresses
};
namespace Memory::Allocate::Address32Bit{
    extern UnsignedInt64 InitialAddress; // First Address to be allocated
    extern UnsignedInt64 NextAddress; // Next Address for Allocation
    extern UnsignedInt64 OutsideRangeAddress; // Any Address matching or above this Address is Outside of the Range of Allocated Addresses
};