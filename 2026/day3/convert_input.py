#!/usr/bin/env python3
"""Convert the AoC day3 input grid into a C header file with a bit array."""

import sys

INPUT = "input"
OUTPUT = "grid.h"


def main() -> None:
    with open(INPUT) as f:
        lines = [line.rstrip("\n") for line in f if line.strip()]

    height = len(lines)
    width = len(lines[0])

    # Flatten grid into a single list of bits (row-major order)
    bits = []
    for line in lines:
        for ch in line:
            bits.append(1 if ch == "#" else 0)

    with open(OUTPUT, "w") as out:
        out.write("#ifndef GRID_H\n#define GRID_H\n\n")
        out.write(f"#define HEIGHT {height}\n")
        out.write(f"#define WIDTH {width}\n\n")
        out.write(f"static const unsigned char grid[HEIGHT * WIDTH] = {{\n")
        for row in range(height):
            row_bits = bits[row * width : (row + 1) * width]
            out.write("    " + ", ".join(str(b) for b in row_bits) + ",\n")
        out.write("};\n\n")
        out.write("#endif /* GRID_H */\n")

    print(f"Wrote {OUTPUT}: {height}x{width} = {height * width} bits")


if __name__ == "__main__":
    main()
