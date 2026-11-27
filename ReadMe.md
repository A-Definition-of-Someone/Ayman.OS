# About
A Hobby Operating System using EDK2 as launchpad for UEFI Environment including its Long Mode, barebones GDT, TSS, IDT, and Stacks before handoff to the Kernel.

# Reminder For Self
1) Use AMD64 Assembly Notations (ie RDI) when using GCC, invalid registers such as RCX are treated as 0.
2) Ensure CPP files and NASM files don't share the same name regardless of extension differences, as one will overide the other.
3) Don't expect class constructors to work properly when object class is declared globally and is involved in multiple translation files.
4) When dealing with Registers that have 64 bit address split into lower half and higher half and they are next to each other, dont declare it as 64 bit in class definition, as it constitutes as a single write into lower half of the address, an example is in QEMU source code for XHCI:
```
static void xhci_runtime_write(void *ptr, hwaddr reg,
                               uint64_t val, unsigned size)
{
    XHCIState *xhci = ptr;
    XHCIInterrupter *intr;
    int v;

    trace_usb_xhci_runtime_write(reg, val);

    if (reg < 0x20) {
        trace_usb_xhci_unimplemented("runtime write", reg);
        return;
    }

    v = (reg - 0x20) / 0x20;
    if (v >= xhci->numintrs) {
        qemu_log_mask(LOG_GUEST_ERROR,
                      "xhci: write to nonexistent interrupter %i\n", v);
        return;
    }
    intr = &xhci->intr[v];

    switch (reg & 0x1f) {
    case 0x00: /* IMAN */
        if (val & IMAN_IP) {
            intr->iman &= ~IMAN_IP;
        }
        intr->iman &= ~IMAN_IE;
        intr->iman |= val & IMAN_IE;
        xhci_intr_update(xhci, v);
        break;
    case 0x04: /* IMOD */
        intr->imod = val;
        break;
    case 0x08: /* ERSTSZ */
        intr->erstsz = val & 0xffff;
        break;
    case 0x10: /* ERSTBA low */
        if (xhci->nec_quirks) {
            /* NEC driver bug: it doesn't align this to 64 bytes */
            intr->erstba_low = val & 0xfffffff0;
        } else {
            intr->erstba_low = val & 0xffffffc0;
        }
        break;
    case 0x14: /* ERSTBA high */
        intr->erstba_high = val;
        xhci_er_reset(xhci, v);
        break;
    case 0x18: /* ERDP low */
        if (val & ERDP_EHB) {
            intr->erdp_low &= ~ERDP_EHB;
        }
        intr->erdp_low = (val & ~ERDP_EHB) | (intr->erdp_low & ERDP_EHB);
        if (val & ERDP_EHB) {
            dma_addr_t erdp = xhci_addr64(intr->erdp_low, intr->erdp_high);
            unsigned int dp_idx = (erdp - intr->er_start) / TRB_SIZE;
            if (erdp >= intr->er_start &&
                erdp < (intr->er_start + TRB_SIZE * intr->er_size) &&
                dp_idx != intr->er_ep_idx) {
                xhci_intr_raise(xhci, v);
            }
        }
        break;
    case 0x1c: /* ERDP high */
        intr->erdp_high = val;
        break;
    default:
        trace_usb_xhci_unimplemented("oper write", reg);
    }
}
```
Notice how there is a switch case for both low and high parts of ERDP address and ERST address?

5) MSR Index `C000_0083h` is not `0x83`, notice the `C`, it's part of the hex value.
6) If a function has variadic template, don't expect array will be converted to pointer automatically, need to do &arr[0] instead. 

# Environment and Toolings
1) Uses EDK2 to compile files and generate EFI
2) Builds using GCC toolchain targeted at x86_64 architecture
3) Uses Nasm and C++ 20 (Because I can)
4) Uses QEMU + OVMF for testing EFI files
5) Uses ACPICA for ACPI

# Dependencies
- Python 3++
- Nasm
- uuid-dev
- build-essential
- iasl
- ovmf (Either from OvmfPkg EDK2 or apt install)
- kpartx

# First Time Setup
## Setup EDK2
1) Clone EDK2 repository
```
git clone https://github.com/tianocore/edk2.git
```
2) Init Submodules in EDK2
```
cd edk2
```
```
git submodule update --init
```
3) Build BaseTools
```
cd edk2
```
```
make -C BaseTools
```
4) Set Env Script as executable
```
cd ..
```
```
chmod +x SetupEnvLinuxBash.sh
```
5) Copy Conf folder to the root of this workspace
```
cp -r edk2/Conf ./
```

## Create IMG (QEMU)
1) Set CreateImg.sh as executable
```
chmod +x CreateImg.sh
```
2) Launch CreateImg.sh
```
source ./CreateImg.sh
```

## Build OvmfPkg and ShellPkg
1) Build OvmfPkg and optionally ShellPkg if intend to test more than one EFI image
- Build OvmfPkg
```
build -p OvmfPkg/OvmfPkgX64.dsc -a X64 -t GCC -b RELEASE
```
- Build ShellPkg
```
build -p ShellPkg/ShellPkg.dsc -a X64 -t GCC -b RELEASE
```
2) Copy and Paste `OVMF_CODE.fd` and `OVMF_VARS.fd` from `Build/RELEASE_GCC\FV` in Workspace folder
```
cp Build/OvmfX64/RELEASE_GCC/FV/OVMF_CODE.fd Build/OvmfX64/RELEASE_GCC/FV/OVMF_VARS.fd .
```

# Building
1) Launch Env Script
```
source ./SetupEnvLinuxBash.sh
```
2) Build DoesItCountAsKernelPkg (Which is also the workspace)
- If not first time build, can use this to remove files especially when the same build error occurs even through its source is already addressed
```
build -p PkgDsc.dsc -a X64 -t GCC -b RELEASE clean
```
- Build PkgDsc.dsc for X64 platform using GCC compiler
```
build -p PkgDsc.dsc -a X64 -t GCC -b RELEASE
```
3) Attach IMG
- Map the img
```
sudo kpartx -av -p _KernelImg SK.img
```
- losetup -a (Check which loop we need to refer to, typically loop0)
```
losetup -a
```
- Mount
```
udisksctl mount -b /dev/mapper/loop*_KernelImg1
```
4) Drag and Drop EFI to root of mount
5) Unmount and Delete Loop Device
```
udisksctl unmount -b /dev/mapper/loop*_KernelImg1
```
```
sudo kpartx -d SK.img
```

# Deploying
1) Launch QEMU
- QEMU: No Reboots on Crash, Assembly Logging Enabled with in_asm, USB Attached, Full Logging, and SMT
```
qemu-system-x86_64 \
  -machine q35 \
  -drive if=pflash,format=raw,file=OVMF_CODE.fd,readonly=on \
  -drive if=pflash,format=raw,file=OVMF_VARS.fd \
  -drive file=SK.img,format=raw \
  -d int,in_asm,cpu_reset \
  -device pcie-root-port,id=pcierp0,chassis=1,slot=0 \
  -device qemu-xhci,bus=pcierp0 \
  -device usb-kbd \
  -device usb-mouse \
  -D qemu_full.log \
  -no-reboot \
  -serial stdio \
  -smp sockets=1,cores=2,threads=1 \
  -enable-kvm \
  -cpu host \
  -display sdl
```
- QEMU: No Reboots on Crash, Assembly Logging Enabled with in_asm, USB Attached, and no Logs
```
qemu-system-x86_64 \
  -machine q35 \
  -drive if=pflash,format=raw,file=OVMF_CODE.fd,readonly=on \
  -drive if=pflash,format=raw,file=OVMF_VARS.fd \
  -drive file=SK.img,format=raw \
  -drive file=CopySK.img,if=none,id=tempspace,readonly=on \
  -device pcie-root-port,id=pcierp0,chassis=1,slot=0 \
  -device qemu-xhci,bus=pcierp0 \
  -device usb-kbd \
  -device usb-mouse \
  -device usb-storage,drive=tempspace \
  -no-reboot \
  -serial stdio
```
- QEMU: No Reboots on Crash, Assembly Logging Enabled with in_asm, USB Attached + Physical, and Full Logging
```
qemu-system-x86_64 \
  -machine q35 \
  -drive if=pflash,format=raw,file=OVMF_CODE.fd,readonly=on \
  -drive if=pflash,format=raw,file=OVMF_VARS.fd \
  -drive file=SK.img,format=raw \
  -drive file=CopySK.img,if=none,id=tempspace,readonly=on \
  -d int,in_asm,cpu_reset \
  -device pcie-root-port,id=pcierp0,chassis=1,slot=0 \
  -device qemu-xhci,bus=pcierp0 \
  -device usb-kbd \
  -device usb-mouse \
  -device usb-storage,drive=tempspace \
  -device usb-host,vendorid=0x2717,productid=0xff40 \
  -D qemu_full.log \
  -no-reboot \
  -serial stdio
```

- Customized Qemu (Compiled with at least trace backend simple)
```
../qemu/build/qemu-system-x86_64 \
  -machine q35 \
  -drive if=pflash,format=raw,file=OVMF_CODE.fd,readonly=on \
  -drive if=pflash,format=raw,file=OVMF_VARS.fd \
  -drive file=SK.img,format=raw \
  -drive file=CopySK.img,if=none,id=tempspace,readonly=on \
  -d int,in_asm,cpu_reset \
  -device pcie-root-port,id=pcierp0,chassis=1,slot=0 \
  -device qemu-xhci,bus=pcierp0 \
  -device usb-kbd \
  -device usb-mouse \
  -device usb-storage,drive=tempspace \
  -D qemu_full.log \
  -no-reboot \
  -serial stdio \
  -trace enable=xhci* \
  -trace enable=usb* \
  -trace enable=usb_host* \
  -trace enable=usb_device*
```
2) Decode Qemu Trace File (If Compiled Qemu with at least trace backend simple)
```
../qemu/scripts/simpletrace.py ../qemu/build/trace/trace-events-all trace-xxxx > tracefile.txt
```
# Compiling Custom QEMU for Tracing and Further Debugging
1) git clone https://github.com/qemu/qemu.git
```
git clone https://github.com/qemu/qemu.git
```
2) CD into the cloned repo folder or open the folder in VS Code
```
cd qemu
```
3) Update Submodule
```
git submodule update --init --recursive
```
4) Create Folder `build` if it does not exist, then CD to it
```
mkdir build
```
```
cd build
```
5) Configure the Build for Tracing and Host CPU Architecture
```
../configure --enable-trace-backends=simple --target-list=x86_64-softmmu
```
6) Use Ninja and Specify Cores to dedicate for Compilation
```
ninja -j2
```

# Debugging
1) Debugging Without GDB (If Crash RIP is known)
```
addr2line -e Build/Ayman/RELEASE_GCC/X64/BOOTX64.debug -f -C 0xRIP_ADDRESS
```
2) Debugging With GDB (If addr2line couldn't find the address)
```
gdb Build/Ayman/RELEASE_GCC/X64/BOOTX64.debug
```
```
add-symbol-file Build/Ayman/RELEASE_GCC/X64/BOOTX64.debug 0xTextRegionAddress -s .data 0xDataRegionAddress
```

# First Time Setup (Using Podman)
1) Build Container Image\
Make sure Terminal or Console current directory is the workspace folder
```
podman build -f Dockerfile -v .:/edk2container -t edk2image:latest
```
2) Run Container Image\
Make sure Terminal or Console current directory is the workspace folder. \
The `-it` is so the container doesn't stop after scripts are done so any additional commands or retries on building can be done without restarting the container
```
podman run -it -v .:/edk2container --name edk2container localhost/edk2image
```
3) Build Disk Image to store OS Efi\
[Click to See Section Create Img (QEMU)](#create-img-qemu)