/**
 * @file SerialPort.cpp
 */
#include "SerialPort.hpp"

namespace SerialPort{
    void Submit(const char* MSG, UnsignedInt64 GiveUpAfter){
        UnsignedInt64 Length = String::Format::LengthString(MSG, GiveUpAfter);
        for (UnsignedInt64 i = 0; i < Length; i++)
        {
            SubmitChar(MSG[i]);
        }
    }
};