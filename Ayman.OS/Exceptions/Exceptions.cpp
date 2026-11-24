/**
 * @file Exceptions.cpp
 */
#include "Library.Neutral/Include/IntegerDefinition.hpp"
#include "Library.Neutral/Include/PrintTo/PrintTo.hpp"
#include "Library.Neutral/Include/String.Format/String.Format.hpp"

namespace Exceptions{
    extern "C" void WithNoErrorCode(char* ExceptionName){
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "Exception Occured: %a\n", 100, ExceptionName), 200);
        while (true)
        {
            asm volatile("hlt");
        }
    }
    extern "C" void WithErrorCode(char* ExceptionName, UnsignedInt64 ErrorCode){
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "Exception Occured: %a %llu\n", 100, ExceptionName, ErrorCode), 200);
        while (true)
        {
            asm volatile("hlt");
        }
    }
};