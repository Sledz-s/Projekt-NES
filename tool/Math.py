import math

TABLE_SIZE = 256
AMPLITUDE = 127.0

GEN_TEXT =  "// Plik wygenerowany automatycznie. Nie edytuj go ręcznie.\n" \
            "// Generated automatically. Do not edit manually.\n" \
            "// sl3DZ 2026-2027\n\n"

def generate_sin_table() -> str:
    table_content = "const int8_t sin_table[256] = {\n"

    sin_values = []
    for i in range(TABLE_SIZE):
        radians = (2.0 * math.pi * i) / TABLE_SIZE
        sin_float = math.sin(radians)

        sin_fixed = round(sin_float * AMPLITUDE)
        sin_values.append(f"{sin_fixed:4d}")

    for row in range(0, TABLE_SIZE, 16):
        chunk = ", ".join(sin_values[row:row + 16])
        comma = "," if row + 16 < TABLE_SIZE else ""
        table_content += f"    {chunk}{comma}\n"

    table_content += "};"
    return table_content

def generate_math_lib():

    # math.c
    with open("src/lib/math.c", "w") as f:
        f.write(GEN_TEXT)
        f.write("#include <stdint.h>\n\n")

        # content
        f.write(generate_sin_table())

        f.write("\n")

    # math.h
    with open("src/lib/math.h", "w") as f:
        f.write(GEN_TEXT)
        f.write("#ifndef MATH_LIB_H\n#define MATH_LIB_H\n\n")
        f.write("#include <stdint.h>\n\n")
        f.write("extern const int8_t sin_table[256];\n\n")
        f.write("#define FAST_SIN(angle) (sin_table[(uint8_t)(angle)])\n")
        f.write("#define FAST_COS(angle) (sin_table[(uint8_t)((angle) + 64)])\n\n")
        f.write("#endif\n")

if __name__ == "__main__":
    print("Generating math.c and math.h \n")
    generate_math_lib()
