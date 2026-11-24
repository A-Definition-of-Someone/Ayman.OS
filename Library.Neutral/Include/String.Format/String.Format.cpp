/**
 * @file String.Format.cpp
 */
#include "String.Format.hpp"

namespace String::Format{
    UnsignedInt64 IntegerToHex(UnsignedInt64 Integer, char* Destination, UnsignedInt64 MaxLength){
        const UnsignedInt64 Base16 = 16;
        const UnsignedInt64 ZeroASCII = 0x30;
        const UnsignedInt64 AASCII = 0x41;
        UnsignedInt64 HexDigitCount = 0;

        /** Get Amount of Digits expected for Hex */
        UnsignedInt64 QuotientOfHex = Integer;
        do
        {
            QuotientOfHex /= Base16;
            HexDigitCount++;
        } while (QuotientOfHex != 0);

        /** If HexDigitCount exceeds MaxLength, Don't write anything */
        if(HexDigitCount >= MaxLength){ return HexDigitCount; }

        int HexIndex = HexDigitCount - 1;
        
        UnsignedInt64 Quotient = Integer;
        UnsignedInt64 Remainder = 0;

        if(Quotient >= 16) // So the do while loop only executes when Initial Quotient 16 and up
        do
        {
            Remainder = Quotient % Base16;
            Quotient /= Base16;
            if(Remainder < 10){
                Destination[HexIndex--] = (char)(ZeroASCII + Remainder);
            }else if(Remainder >= 10){
                Destination[HexIndex--] = (char)(AASCII + Remainder - 10);
            }
        } while (Quotient >= 16 && HexIndex >= 0);

        /** When Quotient < 16, the final hex digit */
        if(Quotient < 10){
            Destination[HexIndex] = (char)(ZeroASCII + Quotient);
        }else if(Quotient >= 10){
            Destination[HexIndex] = (char)(AASCII + Quotient - 10);
        }

        return HexDigitCount;
    }

    UnsignedInt64 IntegerToDecimal(UnsignedInt64 Integer, char* Destination, UnsignedInt64 MaxLength){
        const UnsignedInt64 Base10 = 10;
        const UnsignedInt64 ZeroASCII = 0x30;
        UnsignedInt64 DecimalDigitCount = 0;

        /** Get Amount of Digits expected for Dec */
        UnsignedInt64 QuotientOfDec = Integer;
        do
        {
            QuotientOfDec /= Base10;
            DecimalDigitCount++;
        } while (QuotientOfDec != 0);

        /** If Digits are longer than String can hold, Don't Write anything */
        if(DecimalDigitCount >= MaxLength){ return DecimalDigitCount; }
        
        UnsignedInt64 DecIndex = DecimalDigitCount - 1;

        UnsignedInt64 Quotient = Integer;
        UnsignedInt64 Remainder = 0;

        do
        {
            Remainder = Quotient % Base10;
            Quotient /= Base10;

            Destination[DecIndex--] = (char)(ZeroASCII + Remainder);
        } while (Quotient != 0);
        
        return DecimalDigitCount;
    }

    UnsignedInt64 ConvertBool(const bool TruthValue, char* Destination){
        if(!TruthValue){ return CopyString(Destination, "False", 5); }
        return CopyString(Destination, "True", 4);
    }

    UnsignedInt64 LengthString(const char* Target, UnsignedInt64 GiveUpAfter){
        UnsignedInt64 Counter = 0;
        while (Target[Counter] != '\0' && Counter < GiveUpAfter)
        {
            Counter++;
        }
        return Counter;
    }

    bool CompareString(const char* Target, const char* ToBeComparedAgainst, UnsignedInt64 GiveUpAfter){
        bool isMatch = true;
        UnsignedInt64 ComparisonLength = LengthString(ToBeComparedAgainst, GiveUpAfter);

        for (UnsignedInt64 i = 0; i < ComparisonLength; i++)
        {
            if(Target[i] != ToBeComparedAgainst[i]){
                isMatch = false;
                break;
            }
        }
        

        return isMatch;
    }

    UnsignedInt64 CopyString(char* Destination, const char* Source, UnsignedInt64 GiveUpAfter){
        UnsignedInt64 CharCount = 0;
        while (CharCount < GiveUpAfter && Source[CharCount] != '\0')
        {
            Destination[CharCount] = Source[CharCount];
            CharCount++;
        }

        return CharCount;
    }
};