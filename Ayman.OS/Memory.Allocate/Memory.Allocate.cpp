/**
 * @file Memory.Allocate.hpp
 */
#include "Library.Neutral/Include/Memory.Allocate/Memory.Allocate.hpp"
#include "SharedHeaders/EDK2Headers.hpp"
#include "String.Format/String.Format.hpp"
#include <new>

namespace Memory::Allocate{
    MemoryNode* ActiveNodesHead{nullptr};
    MemoryNode* ActiveNodesTail{nullptr};

    MemoryNode* DeletedNodesHead{nullptr};
    MemoryNode* DeletedNodesTail{nullptr};

    UnsignedInt64 InitAllocation(UnsignedInt64 NumberOfPages64BitAddressing, UnsignedInt64 NumberOfPages32BitAddressing){
        EFI_STATUS Status = EFI_SUCCESS;
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        if(NumberOfPages64BitAddressing > 0){
            Status = gBS->AllocatePages(EFI_ALLOCATE_TYPE::AllocateAnyPages, EFI_MEMORY_TYPE::EfiRuntimeServicesData, NumberOfPages64BitAddressing, &Address64Bit::InitialAddress);
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
                "UnsignedInt64 Memory::Allocate::Address64Bit::InitAllocation(%llu Pages): %a\n", 200, 
                NumberOfPages64BitAddressing, String::Format::ConvertEFIStatus(Status)), 300);

            if(EFI_ERROR(Status)){
                return Status;
            }

            UnsignedInt64 SizeInBytes = EFI_PAGES_TO_SIZE(NumberOfPages64BitAddressing);
            Memory::Clear::MemoryByBytes((void*)Address64Bit::InitialAddress, SizeInBytes);
            Address64Bit::NextAddress = Address64Bit::InitialAddress;
            Address64Bit::OutsideRangeAddress = Address64Bit::InitialAddress + SizeInBytes;
        }

        if(NumberOfPages32BitAddressing > 0){
            Status = gBS->AllocatePages(EFI_ALLOCATE_TYPE::AllocateAnyPages, EFI_MEMORY_TYPE::EfiRuntimeServicesData, NumberOfPages32BitAddressing, &Address32Bit::InitialAddress);
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
                "UnsignedInt64 Memory::Allocate::Address32Bit::InitAllocation(%llu Pages): %a\n", 200, 
                NumberOfPages32BitAddressing, String::Format::ConvertEFIStatus(Status)), 300);

            if(EFI_ERROR(Status)){
                return Status;
            }

            UnsignedInt64 SizeInBytes = EFI_PAGES_TO_SIZE(NumberOfPages32BitAddressing);
            Memory::Clear::MemoryByBytes((void*)Address32Bit::InitialAddress, SizeInBytes);
            Address32Bit::NextAddress = Address32Bit::InitialAddress;
            Address32Bit::OutsideRangeAddress = Address32Bit::InitialAddress + SizeInBytes;
        }

        return Status;
    }

    /** AlignByBytes need to be Power of 2 value, ie: 8, 16, 32. Invalid AlignByBytes wll default to 16 Bytes */
    UnsignedInt64 AlignAddress(UnsignedInt64 AddressToBeAligned, UnsignedInt64 AlignByBytes){
        if(AlignByBytes == 0 || (AlignByBytes & (AlignByBytes - 1)) != 0){ AlignByBytes = 16; }

        if((AddressToBeAligned % AlignByBytes) == 0){ return AddressToBeAligned; }
        return (AddressToBeAligned + (AlignByBytes - 1)) & ~(AlignByBytes - 1);
    }

    /** Split Node (When Recycled a Node that has very large allocations compared to user request + alignment), can split if remaining node can host 16 bytes memory */
    bool SplitNode(MemoryNode* TargetNode, UnsignedInt64 SizeInBytesUsed){
        if(TargetNode == nullptr || (TargetNode->ActualSizeInBytesAllocated < SizeInBytesUsed + sizeof(MemoryNode) + 16)){ return false; }

        UnsignedInt64 AddressRemaining = TargetNode->ActualAllocatedAddress + SizeInBytesUsed;
        MemoryNode* NewNode = reinterpret_cast<MemoryNode*>(AddressRemaining);
        UnsignedInt64 AddressRemainingAfterNode = AddressRemaining + sizeof(MemoryNode);
        UnsignedInt64 SizeInBytesRemaining = TargetNode->ActualSizeInBytesAllocated - (SizeInBytesUsed + sizeof(MemoryNode));

        Memory::Clear::MemoryByBytes(NewNode, sizeof(MemoryNode));
        new(NewNode) MemoryNode(
            AddressRemainingAfterNode,
            AddressRemainingAfterNode,
            SizeInBytesRemaining,
            TargetNode->is32BitAddressing
        );

        /** Shrink Target Node */
        TargetNode->ActualSizeInBytesAllocated = SizeInBytesUsed;

        /** Add the new Node to tail */
        DeletedNodesTail->Next = NewNode;
        NewNode->Previous = DeletedNodesTail;
        DeletedNodesTail = DeletedNodesTail->Next;

        return true;
    }

    /** Move Active to Deleted Node */
    void MoveActiveToDeletedNode(MemoryNode* TargetNode){
        if(TargetNode == nullptr){ return; }
        
        if(TargetNode->Next != nullptr && TargetNode->Previous != nullptr){ // It's in between Nodes
            TargetNode->Next->Previous = TargetNode->Previous;
            TargetNode->Previous->Next = TargetNode->Next;
        }
        
        if(TargetNode == ActiveNodesHead){
            ActiveNodesHead = ActiveNodesHead->Next;
            if(ActiveNodesHead != nullptr)
            ActiveNodesHead->Previous = nullptr;
        }
        
        if(TargetNode == ActiveNodesTail){
            ActiveNodesTail = ActiveNodesTail->Previous;
            if(ActiveNodesTail != nullptr)
            ActiveNodesTail->Next = nullptr;
        }

        TargetNode->Next = nullptr;

        if(DeletedNodesHead != nullptr){
            DeletedNodesTail->Next = TargetNode;
            TargetNode->Previous = DeletedNodesTail;
            DeletedNodesTail = DeletedNodesTail->Next;
        }else{ // DeletedNodesHead empty
            DeletedNodesHead = TargetNode;
            DeletedNodesTail = TargetNode;
            TargetNode->Previous = nullptr;
        }
        
    }
    bool FreeMemory(void* Ptr){
        if(Ptr == nullptr){ return false; }
        MemoryNode* CursorHead = Memory::Allocate::ActiveNodesHead;
        MemoryNode* CursorTail = Memory::Allocate::ActiveNodesTail;
        while (CursorHead != nullptr && CursorTail != nullptr)
        {
            if(CursorHead->AlignedAllocatedAddress == (UnsignedInt64)Ptr){
                MoveActiveToDeletedNode(CursorHead);
                Memory::Clear::MemoryByBytes((void*)CursorHead->ActualAllocatedAddress, CursorHead->ActualSizeInBytesAllocated);
                return true;
            }
            if(CursorTail->AlignedAllocatedAddress == (UnsignedInt64)Ptr){
                MoveActiveToDeletedNode(CursorTail);
                Memory::Clear::MemoryByBytes((void*)CursorTail->ActualAllocatedAddress, CursorTail->ActualSizeInBytesAllocated);
                return true;
            }
            CursorHead = CursorHead->Next;
            CursorTail = CursorTail->Previous;
        }

        return false;
    }

    /** Move Deleted to Active Node (Recycle) */
    void MoveDeletedToActiveNode(MemoryNode* TargetNode){
        if(TargetNode == nullptr){ return; }
        
        if(TargetNode->Next != nullptr && TargetNode->Previous != nullptr){ // It's in between Nodes
            TargetNode->Next->Previous = TargetNode->Previous;
            TargetNode->Previous->Next = TargetNode->Next;
        }
        
        if(TargetNode == DeletedNodesHead){
            DeletedNodesHead = DeletedNodesHead->Next;
            if(DeletedNodesHead != nullptr)
            DeletedNodesHead->Previous = nullptr;
        }
        
        if(TargetNode == DeletedNodesTail){
            DeletedNodesTail = DeletedNodesTail->Previous;
            if(DeletedNodesTail != nullptr)
            DeletedNodesTail->Next = nullptr;
        }

        TargetNode->Next = nullptr;

        if(ActiveNodesHead != nullptr){
            ActiveNodesTail->Next = TargetNode;
            TargetNode->Previous = ActiveNodesTail;
            ActiveNodesTail = ActiveNodesTail->Next;
        }else{ // ActiveNodesHead is empty
            ActiveNodesHead = TargetNode;
            ActiveNodesTail = TargetNode;
            TargetNode->Previous = nullptr;
        }
        
    }
    MemoryNode* Recycle(UnsignedInt64 SizeInBytesBeforeAlignment, UnsignedInt64 AlignByBytes, bool is32BitAddressing){
        if(DeletedNodesHead == nullptr){ return nullptr; }
        MemoryNode* CursorHead = DeletedNodesHead;
        MemoryNode* CursorTail = DeletedNodesTail;
        while (CursorHead != nullptr && CursorTail != nullptr)
        {
            if(CursorHead->ActualSizeInBytesAllocated == (SizeInBytesBeforeAlignment + AlignByBytes) && CursorHead->is32BitAddressing == is32BitAddressing){ 
                CursorHead->AlignedAllocatedAddress = AlignAddress(CursorHead->ActualAllocatedAddress, AlignByBytes);
                MoveDeletedToActiveNode(CursorHead);
                return CursorHead; 
            }
            if(CursorHead->ActualSizeInBytesAllocated >= (SizeInBytesBeforeAlignment + AlignByBytes) && CursorHead->is32BitAddressing == is32BitAddressing){
                if(!SplitNode(CursorHead, SizeInBytesBeforeAlignment + AlignByBytes)){ return nullptr; }
                MoveDeletedToActiveNode(CursorHead);
                return CursorHead;
            }
            if(CursorTail->ActualSizeInBytesAllocated == (SizeInBytesBeforeAlignment + AlignByBytes) && CursorTail->is32BitAddressing == is32BitAddressing){ 
                CursorTail->AlignedAllocatedAddress = AlignAddress(CursorTail->ActualAllocatedAddress, AlignByBytes);
                MoveDeletedToActiveNode(CursorTail);
                return CursorTail; 
            }
            if(CursorTail->ActualSizeInBytesAllocated >= (SizeInBytesBeforeAlignment + AlignByBytes) && CursorTail->is32BitAddressing == is32BitAddressing){
                if(!SplitNode(CursorTail, SizeInBytesBeforeAlignment + AlignByBytes)){ return nullptr; }
                MoveDeletedToActiveNode(CursorTail);
                return CursorTail;
            }
            CursorHead = CursorHead->Next;
            CursorTail = CursorTail->Previous;
        }
        return nullptr;
    }

    /** Allocate Memory, this function doesn't allow memory addresses range to be completely exhausted so the last memory request that would put
     * NextAddress = OutsideRangeAddress is rejected even though technically its a valid request
     */
    UnsignedInt64 MemoryAddress(UnsignedInt64 SizeInBytes, UnsignedInt64 AlignByBytes, bool is32BitAddressing, void** Ptr){
        EFI_STATUS Status = EFI_SUCCESS;
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        if(SizeInBytes == 0 || AlignByBytes == 0 || Ptr == nullptr){ 
            Status = EFI_INVALID_PARAMETER;
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
                "MemoryAddress [SizeInBytes = %llu, AlignByBytes = %llu, is32BitAddressing = %llu]: %a\n", 
                200, SizeInBytes, AlignByBytes, is32BitAddressing, String::Format::ConvertEFIStatus(Status)), 300);
            return Status; 
        }

        MemoryNode* Node = Recycle(SizeInBytes, AlignByBytes, is32BitAddressing);
        if(Node != nullptr){
            Node->AlignedAllocatedAddress = AlignAddress(Node->ActualAllocatedAddress, AlignByBytes);
            *Ptr = reinterpret_cast<void*>(Node->AlignedAllocatedAddress);
            
            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
                "MemoryAddress [SizeInBytes = %llu, AlignByBytes = %llu, is32BitAddressing = %llu]: %a\n", 
                200, SizeInBytes, AlignByBytes, is32BitAddressing, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }

        /** If no Recyling, make a new Node, NOTE: New Node always use 64 Bit Addressng, the address within the Node may be 32 Bit addressing */
        UnsignedInt64 NextAddressAfterNode = Address64Bit::NextAddress + sizeof(MemoryNode);

        if(!is32BitAddressing){ // Use 64 Bits for Address returned
            UnsignedInt64 NextAddressAfterAllocated = NextAddressAfterNode + SizeInBytes + AlignByBytes;
            if(NextAddressAfterAllocated >= Address64Bit::OutsideRangeAddress){
                Status = EFI_OUT_OF_RESOURCES;
                PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
                    "MemoryAddress [SizeInBytes = %llu, AlignByBytes = %llu, is32BitAddressing = %llu]: %a\n", 
                    200, SizeInBytes, AlignByBytes, is32BitAddressing, String::Format::ConvertEFIStatus(Status)), 300);
                return Status; 
            }

            Node = reinterpret_cast<MemoryNode*>(Address64Bit::NextAddress);
            new(Node) MemoryNode(
                NextAddressAfterNode,
                AlignAddress(NextAddressAfterNode, AlignByBytes),
                SizeInBytes + AlignByBytes,
                is32BitAddressing
            );

            *Ptr = reinterpret_cast<void*>(Node->AlignedAllocatedAddress);
            
            Address64Bit::NextAddress = NextAddressAfterAllocated;

            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
                "MemoryAddress [SizeInBytes = %llu, AlignByBytes = %llu, is32BitAddressing = %llu]: %a\n", 
                200, SizeInBytes, AlignByBytes, is32BitAddressing, String::Format::ConvertEFIStatus(Status)), 300);

        }else{ // Use 32 Bit Addressing
            UnsignedInt64 NextAddressAfterAllocated = Address32Bit::NextAddress + SizeInBytes + AlignByBytes;
            if(NextAddressAfterAllocated >= Address32Bit::OutsideRangeAddress){
                Status = EFI_OUT_OF_RESOURCES;
                PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
                    "MemoryAddress [SizeInBytes = %llu, AlignByBytes = %llu, is32BitAddressing = %llu]: %a\n", 
                    200, SizeInBytes, AlignByBytes, is32BitAddressing, String::Format::ConvertEFIStatus(Status)), 300);
                return Status; 
            }

            Node = reinterpret_cast<MemoryNode*>(Address64Bit::NextAddress);
            new(Node) MemoryNode(
                Address32Bit::NextAddress,
                AlignAddress(Address32Bit::NextAddress, AlignByBytes),
                SizeInBytes + AlignByBytes,
                is32BitAddressing
            );

            *Ptr = reinterpret_cast<void*>(Node->AlignedAllocatedAddress);
            
            Address32Bit::NextAddress = NextAddressAfterAllocated;

            PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, 
                "MemoryAddress [SizeInBytes = %llu, AlignByBytes = %llu, is32BitAddressing = %llu]: %a\n", 
                200, SizeInBytes, AlignByBytes, is32BitAddressing, String::Format::ConvertEFIStatus(Status)), 300);
                
        }

        if(ActiveNodesHead != nullptr){
            ActiveNodesTail->Next = Node;
            Node->Previous = ActiveNodesTail;
            ActiveNodesTail = ActiveNodesTail->Next;
        }else{ // ActiveNodesHead is empty
            ActiveNodesHead = Node;
            ActiveNodesTail = Node;
        }
        
        return Status;
    }
};
namespace Memory::Allocate::Address64Bit{
    UnsignedInt64 InitialAddress{0}; // First Address to be allocated
    UnsignedInt64 NextAddress{0}; // Next Address for Allocation
    UnsignedInt64 OutsideRangeAddress{0}; // Any Address matching or above this Address is Outside of the Range of Allocated Addresses
};
namespace Memory::Allocate::Address32Bit{
    UnsignedInt64 InitialAddress{0}; // First Address to be allocated
    UnsignedInt64 NextAddress{0}; // Next Address for Allocation
    UnsignedInt64 OutsideRangeAddress{0}; // Any Address matching or above this Address is Outside of the Range of Allocated Addresses
};