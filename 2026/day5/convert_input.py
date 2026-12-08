#!/usr/bin/env python3
"""Convert the AoC day5 input into a C header with an instruction array.

Each bracketed token of the input, e.g. "[*9]", becomes one `instruction`:
the opcode is an enum member derived from the token (a lone digit -> OP_IMM,
a symbol -> its spelled-out name, a word -> OP_<WORD>), and the argument is
the trailing number (0 when there is none, e.g. "[9]" -> { OP_9, 0 }).
A "a->b" token is a replace: { OP_REPLACE, a, b } with two arguments.
"""

import re

INPUT = "input"
OUTPUT = "input.h"

SYMBOLS = {"*": "OP_MUL", "/": "OP_DIV", "+": "OP_ADD", "-": "OP_SUB"}


def opcode_name(token: str) -> str:
    if token.isdigit():
        return "OP_IMM"
    if token in SYMBOLS:
        return SYMBOLS[token]
    if token.isalpha():
        return f"OP_{token.upper()}"
    raise ValueError(f"cannot turn {token!r} into an opcode")


def parse(line: str) -> list[tuple[str, int, int]]:
    instructions = []
    for token in re.findall(r"\[([^\]]*)\]", line):
        if "->" in token:
            src, dst = token.split("->", 1)
            instructions.append(("OP_REPLACE", int(src), int(dst)))
            continue
        m = re.search(r"(\d+)$", token[1:])
        arg = int(m.group(1)) if m else 0
        end = 1 + m.start() if m else len(token)
        base = token[:end]
        if base.isdigit() and not m:
            arg = int(base)  # a lone digit is an immediate value, not an opcode
        instructions.append((opcode_name(base), arg, 0))
    return instructions


def main() -> None:
    with open(INPUT) as f:
        instructions = parse(f.read())

    with open(OUTPUT, "w") as out:
        out.write("#ifndef INPUT_H\n#define INPUT_H\n\n")
        names = sorted({name for name, _, _ in instructions})
        out.write("typedef enum {\n")
        for name in names:
            out.write(f"    {name},\n")
        out.write("} opcode_t;\n\n")
        out.write("typedef struct {\n")
        out.write("    opcode_t opcode;\n")
        out.write("    int arg0;\n")
        out.write("    int arg1;\n")
        out.write("} instruction;\n\n")
        out.write(f"#define INPUT_LEN {len(instructions)}\n\n")
        out.write("static const instruction input[INPUT_LEN] = {\n")
        for opcode, arg0, arg1 in instructions:
            out.write(f"    {{ {opcode}, {arg0}, {arg1} }},\n")
        out.write("};\n\n")
        out.write("#endif /* INPUT_H */\n")

    print(f"Wrote {OUTPUT}: {len(instructions)} instructions")


if __name__ == "__main__":
    main()
