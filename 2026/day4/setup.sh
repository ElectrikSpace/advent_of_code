#!/usr/bin/env bash
# Install an ARM Cortex-M cross toolchain + OpenOCD inside this directory
# only (no root, no apt install, nothing written outside ./toolchain).
#
# It downloads the Ubuntu package archives with `apt-get download` (which just
# fetches .deb files into the current directory) and unpacks them with
# `dpkg -x`, which extracts without touching the system package database.
#
# The cross gcc and openocd binaries link against common host libraries
# (libmpfr6, libusb-1.0, ...) that are already installed on any desktop
# Ubuntu, so only the cross packages and openocd's own private dependencies
# are shipped here.
set -euo pipefail
cd "$(dirname "$0")"

# gcc-arm-none-eabi + binutils-arm-none-eabi: compiler, assembler, linker and
# objcopy for Cortex-M targets. The target libgcc (needed if the compiled
# code ever calls a compiler helper routine) ships inside the gcc package.
#
# openocd: the debugger/flasher that talks to the ST-LINK probe over USB.
# Its Ubuntu dependencies (libusb, libftdi, libhidapi, libjim, ...) are not
# guaranteed system-wide, so ship them here as well.
PKGS=(
	gcc-arm-none-eabi
	binutils-arm-none-eabi
	openocd
	libcapstone4
	libftdi1-2
	libgpiod2t64
	libhidapi-hidraw0
	libjaylink0
	libjim0.82t64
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
./toolchain/usr/bin/arm-none-eabi-gcc --version | head -1
./toolchain/usr/bin/arm-none-eabi-objcopy --version | head -1
# openocd links against the private libs extracted above, so point the
# loader at them (same trick as day1's avrdude).
LD_LIBRARY_PATH="$PWD/toolchain/usr/lib/x86_64-linux-gnu" \
	./toolchain/usr/bin/openocd --version | head -1
