#!bash
Run(){
    echo "Command Executed: $@"
    "$@"

    local ReturnCode=$?
    
    if [ $ReturnCode -ne 0 ]; then
    echo "Error Detected Stopping!"
    exit $ReturnCode
    fi
}

Name="${1:-SK.img}"
Size="${2:-1G}"
echo "Img Name = $Name, Img Size = $Size"

# Use Qemu Img
Run qemu-img create -f raw "$Name" "$Size"

# Get Loop Device Path
LoopNumber=$(sudo losetup --find --show -P "$Name")
if [ -z "$LoopNumber" ]; then
    echo "Unable to obtain Loop Device for $Name"
    exit 1
fi
echo "$LoopNumber"

# Partitioning Img with EFI partition
Run sudo parted "$LoopNumber" --script mklabel gpt
Run sudo parted "$LoopNumber" --script mkpart EFI fat32 1MiB 100%
Run sudo parted "$LoopNumber" --script set 1 boot on
Run sudo parted "$LoopNumber" --script set 1 esp on

# Sleep to give time for Loop Device to be ready
Run sleep 1

# Format as Fat32
Run sudo mkfs.vfat -F32 "${LoopNumber}p1"

# Mount Img
Run sudo mount "${LoopNumber}p1" /mnt

# Create EFI Structure Folder in Img
Run sudo mkdir -p /mnt/EFI/BOOT

# Once Done, Unmount
Run sudo umount /mnt

# Final Step, Detach Loop Device
Run sudo losetup -d "$LoopNumber"
