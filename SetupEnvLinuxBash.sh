#!bash
# Export Environment Variables
export CUSTOM_WORKSPACE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)" #This script is at the root of Workspace
export CUSTOM_EDK2_PATH="$(cd "$CUSTOM_WORKSPACE/edk2" && pwd)"  #Go to parent folder to the folder this script is in and then go to edk2 before printing the path
export CUSTOM_ACPICA_PATH="$(cd "$CUSTOM_WORKSPACE/acpica" && pwd)"
export CUSTOM_NEUTRAL_PATH="$(cd "$CUSTOM_WORKSPACE/Library.Neutral" && pwd)"
export CUSTOM_PYTHON_PATH="/usr/bin/python3"

export WORKSPACE="$CUSTOM_WORKSPACE"
# Set both Workspace and Edk2 path as package path
export PACKAGES_PATH="$WORKSPACE:$CUSTOM_EDK2_PATH:$CUSTOM_ACPICA_PATH:$CUSTOM_NEUTRAL_PATH"
BASETOOLS_PATH="$CUSTOM_EDK2_PATH/BaseTools/BinWrappers/PosixLike"
case ":$PATH:" in # Check if BASETOOLS_PATH is a substring of PATH or otherwise
    *":$BASETOOLS_PATH:"*) ;; #Do Nothing
    *) export PATH=$CUSTOM_EDK2_PATH/BaseTools/BinWrappers/PosixLike:$PATH ;;
esac
export EDK_TOOLS_PATH="$CUSTOM_EDK2_PATH/BaseTools"

# Prepare to Enter EDK2 folder and call EDK2 Setup Script
export PYTHON_COMMAND="$CUSTOM_PYTHON_PATH"
cd "$CUSTOM_WORKSPACE"
source "$CUSTOM_EDK2_PATH/edksetup.sh"

# Override variables set by EDK2 Setup Script
export WORKSPACE="$CUSTOM_WORKSPACE"
export PACKAGES_PATH="$WORKSPACE:$CUSTOM_EDK2_PATH:$CUSTOM_ACPICA_PATH:$CUSTOM_NEUTRAL_PATH"
case ":$PATH:" in # Check if BASETOOLS_PATH is a substring of PATH or otherwise
    *":$BASETOOLS_PATH:"*) ;; #Do Nothing
    *) export PATH=$CUSTOM_EDK2_PATH/BaseTools/BinWrappers/PosixLike:$PATH ;;
esac
export EDK_TOOLS_PATH="$CUSTOM_EDK2_PATH/BaseTools"

# Echo to make sure all the variabels set are correct
echo "WORKSPACE=$WORKSPACE"
echo "CUSTOMEDK2PATH=$CUSTOM_EDK2_PATH"
echo "PACKAGES_PATH=$PACKAGES_PATH"
echo "PATH=$PATH"