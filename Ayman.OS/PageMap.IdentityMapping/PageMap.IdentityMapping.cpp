/**
 * @file PageMap.IdentityMapping.cpp
 */
#include "PageMap.IdentityMapping.hpp"
#include "SharedHeaders/EDK2Headers.hpp"
#include "PrintTo/PrintTo.hpp"
#include "String.Format/String.Format.hpp"
#include "Library.Neutral/Include/String.Format/String.Format.hpp"

namespace PageMap{
    UnsignedInt64* PML4{nullptr};

    UnsignedInt64 IdentityMap(void* PageAlignedAddress, UnsignedInt64 NumberOfPages, char* TAG){
        EFI_STATUS Status = EFI_SUCCESS;
        UnsignedInt64 StringBufferSize{300};
        char StringBuffer[StringBufferSize];
        if(PageAlignedAddress == nullptr || NumberOfPages == 0 || TAG == nullptr){
            Status = EFI_INVALID_PARAMETER;
            PrintTo::Everything(String::Format::ToString(StringBuffer, StringBufferSize, "IdentityMap @ %a %a\n", 200, TAG, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }else if((UnsignedInt64)PageAlignedAddress % EFI_PAGE_SIZE != 0){
            Status = EFI_INVALID_PARAMETER;
            PrintTo::Everything(String::Format::ToString(StringBuffer, StringBufferSize, "IdentityMap @ %a Address Not Page Aligned!! %a\n", 200, TAG, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }else if((UnsignedInt64)PageAlignedAddress == MAX_UINT64 && NumberOfPages > 1){
            Status = EFI_INVALID_PARAMETER;
            PrintTo::Everything(String::Format::ToString(StringBuffer, StringBufferSize, "IdentityMap @ %a Address Overflow!! %a\n", 200, TAG, String::Format::ConvertEFIStatus(Status)), 300);
            return Status;
        }

        PrintTo::Everything(String::Format::ToString(StringBuffer, StringBufferSize, "IdentityMap @ %a %a\n", 200, TAG, String::Format::ConvertEFIStatus(Status)), 300);
        return Status;
    }
};