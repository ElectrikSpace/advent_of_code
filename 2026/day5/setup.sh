#!/usr/bin/env bash
# Make sure a CUDA toolkit (nvcc) is available, without touching the system.
#
# If a system CUDA already exists (e.g. /usr/local/cuda), this does nothing
# and the Makefile uses it directly. Otherwise it downloads the Ubuntu
# package archive with `apt-get download` (which just fetches the .deb file
# into the current directory) and unpacks it with `dpkg -x` into ./toolchain,
# which extracts without touching the system package database.
set -euo pipefail
cd "$(dirname "$0")"

if [ -x /usr/local/cuda/bin/nvcc ]; then
	echo "system CUDA found:"
	/usr/local/cuda/bin/nvcc --version | tail -2
	exit 0
fi

# nvidia-cuda-toolkit: nvcc, the PTX compiler and the CUDA runtime headers
# and libraries needed to build and link a CUDA program.
PKGS=(
	nvidia-cuda-toolkit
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
# Ubuntu's /usr/bin/nvcc is only a wrapper; the real compiler lives here.
./toolchain/usr/lib/nvidia-cuda-toolkit/bin/nvcc --version | tail -2
