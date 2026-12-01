#!/usr/bin/env bash
# Install an AVR toolchain inside this directory only (no root, no apt install,
# nothing written outside ./toolchain).
#
# It downloads the Ubuntu package archives with `apt-get download` (which just
# fetches .deb files into the current directory) and unpacks them with
# `dpkg -x`, which extracts without touching the system package database.
set -euo pipefail
cd "$(dirname "$0")"

# gcc-avr/binutils-avr/avr-libc: compiler, linker, libc for the AVR.
# avrdude: the uploader. Its optional USB backends (ftdi/hidapi/libusb-0.1)
# are not installed system-wide on every machine, so ship them here as well.
PKGS=(
	gcc-avr
	binutils-avr
	avr-libc
	avrdude
	libftdi1
	libusb-0.1-4
	libhidapi-libusb0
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
./toolchain/usr/bin/avr-gcc --version | head -1
LD_LIBRARY_PATH="$PWD/toolchain/usr/lib/x86_64-linux-gnu" \
	./toolchain/usr/bin/avrdude -C toolchain/etc/avrdude.conf -v 2>&1 |
	grep -m1 'avrdude: Version'
