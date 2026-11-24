/**
 * @file Memory.Clear.cpp
 */
#include "Memory.Clear.hpp"

namespace Memory::Clear{
    void MemoryByBytes(void* Ptr, UnsignedInt64 SizeInBytes){
        char* _Ptr = reinterpret_cast<char*>(Ptr);
        for (UnsignedInt64 ByteIndex = 0; ByteIndex < SizeInBytes; ByteIndex++)
        {
            *_Ptr = 0;
        }
    }
};