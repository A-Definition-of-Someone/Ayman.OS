#!/bin/bash
# Build EFI Image
source /edk2container/SetupEnvLinuxBash.sh
build -p PkgDsc.dsc -a X64 -t GCC -b RELEASE
