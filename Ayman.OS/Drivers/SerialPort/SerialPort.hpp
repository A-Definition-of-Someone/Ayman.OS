/**
 * @file SerialPort.hpp
 */
#pragma once
#include "Library.Neutral/Include/IntegerDefinition.hpp"
#include "Library.Neutral/Include/String.Format/String.Format.hpp"

namespace SerialPort{
    void Submit(const char* MSG, UnsignedInt64 GiveUpAfter);
    extern "C" void SubmitChar(char Character);
};