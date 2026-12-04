#!/usr/bin/env bash
# Install an m68k cross toolchain inside this directory only (no root, no
# apt install, nothing written outside ./toolchain).
#
# It downloads the Ubuntu package archives with `apt-get download` (which just
# fetches .deb files into the current directory) and unpacks them with
# `dpkg -x`, which extracts without touching the system package database.
#
# The cross gcc binary links against common host libraries (libgmp10,
# libmpfr6, zlib1g, ...) that are already installed on any desktop Ubuntu,
# so only the cross packages themselves are shipped here.
set -euo pipefail
cd "$(dirname "$0")"

# gcc-13-m68k-linux-gnu + cpp + binutils: compiler, assembler, linker, and
# objcopy for the m68k. libgcc-13-dev-m68k-cross provides the target libgcc
# (needed if the compiled code ever calls a compiler helper routine).
# The gcc-m68k-linux-gnu/cpp-m68k-linux-gnu metapackages add the
# unversioned m68k-linux-gnu-gcc / -cpp symlinks on top of the versioned
# binaries.
PKGS=(
	gcc-m68k-linux-gnu
	cpp-m68k-linux-gnu
	gcc-13-m68k-linux-gnu-base
	cpp-13-m68k-linux-gnu
	gcc-13-m68k-linux-gnu
	binutils-m68k-linux-gnu
	libgcc-13-dev-m68k-cross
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
# The cross binutils link against the private libbfd/libctf extracted above,
# so point the loader at them (same trick as day1's avrdude).
export LD_LIBRARY_PATH="$PWD/toolchain/usr/lib/x86_64-linux-gnu"
./toolchain/usr/bin/m68k-linux-gnu-gcc --version | head -1
./toolchain/usr/bin/m68k-linux-gnu-objcopy --version | head -1
