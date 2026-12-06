#!/usr/bin/env python3
"""Convert the AoC day4 input into a C header file with a char array.

Each line of the input becomes its characters followed by a '\\n', and the
array is terminated by a 0 (C string convention).
"""

INPUT = "input"
OUTPUT = "input.h"


def main() -> None:
    with open(INPUT) as f:
        lines = [line.rstrip("\n") for line in f if line.strip()]

    chars = []
    for line in lines:
        chars.extend(line)
        chars.append("\\n")
    chars.append("\\0")

    with open(OUTPUT, "w") as out:
        out.write("#ifndef INPUT_H\n#define INPUT_H\n\n")
        out.write(f"#define INPUT_LEN {len(chars)}\n\n")
        out.write(f"static const char input[INPUT_LEN] = {{\n")
        for i in range(0, len(chars), 16):
            chunk = ", ".join(f"'{c}'" for c in chars[i : i + 16])
            out.write("    " + chunk + ",\n")
        out.write("};\n\n")
        out.write("#endif /* INPUT_H */\n")

    print(f"Wrote {OUTPUT}: {len(chars)} chars ({len(lines)} lines)")


if __name__ == "__main__":
    main()
