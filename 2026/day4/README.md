# Advent of Code 2026 - Day 4 - STM32L031

Target of the day: STM32L031 (ARM Cortex-M0+), connected over USB through
its ST-LINK probe.

The hello world is written in plain C, compiled with the GCC arm-none-eabi
toolchain and flashed with OpenOCD. The firmware prints "Hello, world!" on
USART2, which the ST-LINK exposes as a virtual COM port (`/dev/ttyACM0`).

Run `./setup.sh` once to install the toolchain and OpenOCD locally in
`./toolchain`, then see the `Makefile`:

- `make` - build `main.elf` / `main.bin`
- `make run` - upload to the board and reset it
- `make monitor` - watch the output on the virtual COM port
