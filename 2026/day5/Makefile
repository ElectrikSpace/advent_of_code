# CUDA vector add on the NVIDIA GPU present on this machine.
#
#   make        build main (the CUDA vector add)
#   make run    build and run it on the GPU
#   make clean
#
# Uses the system CUDA toolkit (/usr/local/cuda, CUDA 13.0). If that is
# missing, run ./setup.sh once: it unpacks nvcc into ./toolchain as a
# fallback (NVCC below then points there).

CUDA_HOME ?= /usr/local/cuda
NVCC      := $(wildcard $(CUDA_HOME)/bin/nvcc)
ifeq ($(NVCC),)
NVCC      := $(CURDIR)/toolchain/usr/lib/nvidia-cuda-toolkit/bin/nvcc
endif

# GeForce RTX 3060 is compute capability 8.6 (sm_86).
ARCH := sm_86

NVCCFLAGS := -arch=$(ARCH) -O2

.PHONY: all run clean

all: main

input.h: input convert_input.py
	python3 convert_input.py

main: main.cu input.h
	$(NVCC) $(NVCCFLAGS) -o $@ main.cu

run: main
	./main

clean:
	rm -f main input.h
