#!/bin/bash
# Build Ovmf and Paste in Root of Workspace
source /edk2container/SetupEnvLinuxBash.sh
build -p OvmfPkg/OvmfPkgX64.dsc -a X64 -t GCC -b RELEASE
cp Build/OvmfX64/RELEASE_GCC/FV/OVMF_CODE.fd Build/OvmfX64/RELEASE_GCC/FV/OVMF_VARS.fd .

