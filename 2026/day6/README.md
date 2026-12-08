# Advent of Code 2026 - Day 6 - GD32VF103 (RISC-V 32-bit)

Target of the day: GigaDevice GD32VF103 (RISC-V RV32IMAC, Bumblebee core).

The hello world is written in plain C, compiled with the GCC
riscv64-unknown-elf toolchain (`-march=rv32imac -mabi=ilp32`) and flashed
with dfu-util through the chip's ROM USB DFU bootloader. The firmware prints
"Hello, world!" on USART0 (PA9 = TX, 115200 baud).

Run `./setup.sh` once to install the toolchain and dfu-util locally in
`./toolchain`, then see the `Makefile`:

- `make` - build `main.elf` / `main.bin`
- `make run` - flash the board (enter DFU mode first: hold BOOT0, reset)
- `make monitor` - watch the output on the serial port
