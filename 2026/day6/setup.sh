#!/usr/bin/env bash
# Install a RISC-V bare-metal cross toolchain + dfu-util inside this
# directory only (no root, nothing written outside ./toolchain).
#
# It downloads the Ubuntu package archives with `apt-get download` (which just
# fetches .deb files into the current directory) and unpacks them with
# `dpkg -x`, which extracts without touching the system package database.
set -euo pipefail
cd "$(dirname "$0")"

# gcc-riscv64-unknown-elf + binutils-riscv64-unknown-elf: the GD32VF103 is an
# RV32IMAC core (Bumblebee), built here with -march=rv32imac -mabi=ilp32; the
# multilib shipped with the compiler provides the matching libgcc.
#
# dfu-util: flashes through the GD32VF103 ROM USB DFU bootloader.
PKGS=(
	gcc-riscv64-unknown-elf
	binutils-riscv64-unknown-elf
	dfu-util
	libusb-1.0-0
)

cache=.debs
mkdir -p "$cache" toolchain
cd "$cache"
apt-get download "${PKGS[@]}"
cd ..

for deb in "$cache"/*.deb; do
	echo "unpacking $(basename "$deb")"
	dpkg -x "$deb" toolchain/
done

echo
echo "toolchain ready:"
./toolchain/usr/bin/riscv64-unknown-elf-gcc --version | head -1
./toolchain/usr/bin/riscv64-unknown-elf-objcopy --version | head -1
LD_LIBRARY_PATH="$PWD/toolchain/usr/lib/x86_64-linux-gnu" \
	./toolchain/usr/bin/dfu-util --version | head -1
