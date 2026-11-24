/**
 * @file String.Format.cpp
 */
#include "String.Format.hpp"
#include "SharedHeaders/EDK2Headers.hpp"

namespace String::Format{
    const char* ConvertEFIStatus(UnsignedInt64 Status){
        if(Status == EFI_SUCCESS){
            return "EFI_SUCCESS";
        }else if(Status == EFI_INVALID_PARAMETER){
            return "EFI_INVALID_PARAMETER";
        }else if(Status == EFI_UNSUPPORTED){
            return "EFI_UNSUPPORTED";
        }else if(Status == EFI_BAD_BUFFER_SIZE){
            return "EFI_BAD_BUFFER_SIZE";
        }else if(Status == EFI_BUFFER_TOO_SMALL){
            return "EFI_BUFFER_TOO_SMALL";
        }else if(Status == EFI_NOT_READY){
            return "EFI_NOT_READY";
        }else if(Status == EFI_DEVICE_ERROR){
            return "EFI_DEVICE_ERROR";
        }else if(Status == EFI_WRITE_PROTECTED){
            return "EFI_WRITE_PROTECTED";
        }else if(Status == EFI_OUT_OF_RESOURCES){
            return "EFI_OUT_OF_RESOURCES";
        }else if(Status == EFI_VOLUME_CORRUPTED){
            return "EFI_VOLUME_CORRUPTED";
        }else if(Status == EFI_VOLUME_FULL){
            return "EFI_VOLUME_FULL";
        }else if(Status == EFI_NO_MEDIA){
            return "EFI_NO_MEDIA";
        }else if(Status == EFI_MEDIA_CHANGED){
            return "EFI_MEDIA_CHANGED";
        }else if(Status == EFI_NOT_FOUND){
            return "EFI_NOT_FOUND";
        }else if(Status == EFI_ACCESS_DENIED){
            return "EFI_ACCESS_DENIED";
        }else if(Status == EFI_NO_RESPONSE){
            return "EFI_NO_RESPONSE";
        }else if(Status == EFI_NO_MAPPING){
            return "EFI_NO_MAPPING";
        }else if(Status == EFI_TIMEOUT){
            return "EFI_TIMEOUT";
        }else if(Status == EFI_NOT_STARTED){
            return "EFI_NOT_STARTED";
        }else if(Status == EFI_ALREADY_STARTED){
            return "EFI_ALREADY_STARTED";
        }else if(Status == EFI_ABORTED){
            return "EFI_ABORTED";
        }else if(Status == EFI_ICMP_ERROR){
            return "EFI_ICMP_ERROR";
        }else if(Status == EFI_TFTP_ERROR){
            return "EFI_TFTP_ERROR";
        }else if(Status == EFI_PROTOCOL_ERROR){
            return "EFI_PROTOCOL_ERROR";
        }else if(Status == EFI_INCOMPATIBLE_VERSION){
            return "EFI_INCOMPATIBLE_VERSION";
        }else if(Status == EFI_SECURITY_VIOLATION){
            return "EFI_SECURITY_VIOLATION";
        }else if(Status == EFI_CRC_ERROR){
            return "EFI_CRC_ERROR";
        }else if(Status == EFI_END_OF_MEDIA){
            return "EFI_END_OF_MEDIA";
        }else if(Status == EFI_END_OF_FILE){
            return "EFI_END_OF_FILE";
        }else if(Status == EFI_INVALID_LANGUAGE){
            return "EFI_INVALID_LANGUAGE";
        }else if(Status == EFI_COMPROMISED_DATA){
            return "EFI_COMPROMISED_DATA";
        }else if(Status == EFI_IP_ADDRESS_CONFLICT){
            return "EFI_IP_ADDRESS_CONFLICT";
        }else if(Status == EFI_HTTP_ERROR){
            return "EFI_HTTP_ERROR";
        }else if(Status == EFI_LOAD_ERROR){
            return "EFI_LOAD_ERROR";
        }else{
            return "EFI_ERROR";
        }
    }
};