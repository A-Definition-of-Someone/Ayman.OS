/**
 * @file Kernel.cpp
 */
#include "Kernel.hpp"



extern "C" void KernelMain(){
    PrintTo::Everything("\n\nEntered Kernel Main\n", 300);
    //UnsignedInt64 StringBufferSize{300};
    //char StringBuffer[StringBufferSize];
    //PrintTo::Everything(String::Format::ToString(&StringBuffer[0], StringBufferSize, "\n", 200, ));
    APICTimer::StartAPICTimer(0b1001, 1000000, 0x20);
}