/**
 * @file String.Format.hpp
 */
#pragma once
#include "../IntegerDefinition.hpp"
#include "../Memory.Clear/Memory.Clear.hpp"

namespace String::Format{
    UnsignedInt64 IntegerToHex(UnsignedInt64 Integer, char* Destination, UnsignedInt64 MaxLength);
    UnsignedInt64 IntegerToDecimal(UnsignedInt64 Integer, char* Destination, UnsignedInt64 MaxLength);
    bool CompareString(const char* Target, const char* ToBeComparedAgainst, UnsignedInt64 GiveUpAfter);
    UnsignedInt64 CopyString(char* Destination, const char* Source, UnsignedInt64 GiveUpAfter);
    UnsignedInt64 LengthString(const char* Target, UnsignedInt64 GiveUpAfter);
    UnsignedInt64 ConvertBool(const bool TruthValue, char* Destination);

    /**
     * NOTE: Format Specifier:
     * - %x64 Hex for Unsigned64Bit
     * - %x32 Hex for Unsigned32Bit
     * - %x16 Hex for Unsigned16Bit
     * - %x8 Hex for Unsigned8Bit
     * - %u64 Dec for Unsigned64Bit
     * - %u32 Dec for Unsigned32Bit
     * - %u16 Dec for Unsigned16Bit
     * - %u8 Dec for Unsigned8Bit
     */
    template<typename... Args>
    const char* ToString(char* StringBuffer, UnsignedInt64 StringBufferSize, const char* Format, UnsignedInt64 GiveUpAfter, Args&&... Arguments){
        Memory::Clear::MemoryByBytes(StringBuffer, StringBufferSize);

        UnsignedInt64 FormatStringLength = LengthString(Format, GiveUpAfter);
        UnsignedInt64 ArgsCount = sizeof...(Args);

        UnsignedInt64 ArgsIndex = 0;
        UnsignedInt64 FormatIndex = 0;
        UnsignedInt64 StringBufferIndex = 0;

        const VOID* Arr[] = {&Arguments...};

        while (Format[FormatIndex] != '\0' && StringBufferIndex < StringBufferSize - 1)
        {
            if(Format[FormatIndex] == '%' && FormatIndex + 1 < FormatStringLength && ArgsIndex < ArgsCount){
                if(CompareString(&Format[FormatIndex] + 1, "a", 1)){
                    StringBufferIndex += CopyString(&StringBuffer[StringBufferIndex], *reinterpret_cast<const char* const*>(Arr[ArgsIndex]), (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=2;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "llu", 3)){
                    StringBufferIndex += IntegerToDecimal(*reinterpret_cast<const UnsignedInt64*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=4;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "u64", 3)){
                    StringBufferIndex += IntegerToDecimal(*reinterpret_cast<const UnsignedInt64*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=4;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "u32", 3)){
                    StringBufferIndex += IntegerToDecimal(*reinterpret_cast<const UnsignedInt32*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=4;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "u16", 3)){
                    StringBufferIndex += IntegerToDecimal(*reinterpret_cast<const UnsignedInt16*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=4;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "u8", 2)){
                    StringBufferIndex += IntegerToDecimal(*reinterpret_cast<const UnsignedInt8*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=3;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "u", 1)){
                    StringBufferIndex += IntegerToDecimal(*reinterpret_cast<const UnsignedInt32*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=2;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "llx", 3)){
                    StringBufferIndex += IntegerToHex(*reinterpret_cast<const UnsignedInt64*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=4;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "x64", 3)){
                    StringBufferIndex += IntegerToHex(*reinterpret_cast<const UnsignedInt64*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=4;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "x32", 3)){
                    StringBufferIndex += IntegerToHex(*reinterpret_cast<const UnsignedInt32*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=4;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "x16", 3)){
                    StringBufferIndex += IntegerToHex(*reinterpret_cast<const UnsignedInt16*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=4;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "x8", 2)){
                    StringBufferIndex += IntegerToHex(*reinterpret_cast<const UnsignedInt8*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=3;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "x", 1)){
                    StringBufferIndex += IntegerToHex(*reinterpret_cast<const UnsignedInt32*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex], (StringBufferSize - 1) - StringBufferIndex);
                    FormatIndex+=2;
                    ArgsIndex++;
                }else if(CompareString(&Format[FormatIndex] + 1, "b", 1)){
                    StringBufferIndex += ConvertBool(*reinterpret_cast<const bool*>(Arr[ArgsIndex]), &StringBuffer[StringBufferIndex]);
                    FormatIndex+=2;
                    ArgsIndex++;
                }else{ // Invalid Format Specifier
                    StringBuffer[StringBufferIndex] = Format[FormatIndex];
                    StringBufferIndex++;
                    FormatIndex++;
                }
            }else{
                StringBuffer[StringBufferIndex] = Format[FormatIndex];
                StringBufferIndex++;
                FormatIndex++;
            }
        }

        StringBuffer[StringBufferIndex] = '\0';

        return StringBuffer;
    }
};