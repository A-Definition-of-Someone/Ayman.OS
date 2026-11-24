/**
 * @file PrintTo.cpp
 */
#include "Library.Neutral/Include/PrintTo/PrintTo.hpp"
#include "Drivers/SerialPort/SerialPort.hpp"

namespace PrintTo{
    void Everything(const char* Str, UnsignedInt64 GiveUpAfter){
        SerialPort::Submit(Str, GiveUpAfter);
    }
};