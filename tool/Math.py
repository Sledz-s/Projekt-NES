import math

AMPLITUDE = 127.0

GEN_TEXT =  "// Plik wygenerowany automatycznie. Nie edytuj go ręcznie.\n" \
            "// Generated automatically. Do not edit manually.\n" \
            "// sl3DZ 2026-2027\n\n"

ATAN2_NAME  =   "const uint8_t atan2_table[33]"
SIN_NAME    =   "const int8_t sin_table[256]"

def generate_sin_table() -> str:
    TABLE_SIZE = 256

    table_content = SIN_NAME + " = {\n"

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

    table_content += "};\n\n"
    return table_content

def generate_atan2() -> str:
    TABLE_SIZE = 33

    table_content = ATAN2_NAME + " = {\n"

    atan2_array = []
    for i in range(TABLE_SIZE):
        atan2_var = round(math.atan(i / 32.0) * (256.0 / (2.0 * math.pi)))
        atan2_array.append(f"{atan2_var:2d}")

    for row in range(0, TABLE_SIZE, 16):
        chunk = ", ".join(atan2_array[row:row + 16])
        comma = "," if row + 16 < TABLE_SIZE else ""
        table_content += f"    {chunk}{comma}\n"

    table_content += "};\n\n"
    return table_content

ATAN2_FUNC = """
uint8_t fast_atan2(int16_t dx, int16_t dy) {
    uint8_t a, abs_dx, abs_dy;

    if (dx == 0 && dy == 0) return 0;

    uint16_t udx = (dx < 0) ? -dx : dx;
    uint16_t udy = (dy < 0) ? -dy : dy;

    while (udx > 255 || udy > 255) {
        udx >>= 1;
        udy >>= 1;
    }

    abs_dx = (uint8_t)udx;
    abs_dy = (uint8_t)udy;

    if (abs_dx >= abs_dy) {
        a = atan2_table[((uint16_t)abs_dy << 5) / abs_dx];
    } else {
        a = 64 - atan2_table[((uint16_t)abs_dx << 5) / abs_dy];
    }

    if (dx >= 0 && dy >= 0) return a;
    if (dx < 0  && dy >= 0) return 128 - a;
    if (dx < 0  && dy < 0)  return 128 + a;
    return (uint8_t)(256 - a);
}"""

def generate_math_lib() -> None:

    # math.c
    with open("src/lib/math.c", "w", encoding="utf-8") as f:
        f.write(GEN_TEXT)
        f.write("#include <stdint.h>\n\n")

        # content
        f.write(generate_sin_table())
        f.write(generate_atan2())
        f.write(ATAN2_FUNC)
        
        f.write("\n")

    # math.h
    with open("src/lib/math.h", "w", encoding="utf-8") as f:
        f.write(GEN_TEXT)
        f.write("#ifndef MATH_LIB_H\n#define MATH_LIB_H\n\n")
        f.write("#include <stdint.h>\n\n")
        f.write(f"extern {SIN_NAME};\n\n")
        f.write(f"extern {ATAN2_NAME};\n\n")

        f.write("uint8_t fast_atan2(int16_t dx, int16_t dy);\n\n")

        f.write("#define FAST_SIN(angle) (sin_table[(uint8_t)(angle)])\n")
        f.write("#define FAST_COS(angle) (sin_table[(uint8_t)((angle) + 64)])\n\n")
        f.write("#endif\n")

if __name__ == "__main__":
    print("Generating math.c and math.h \n")
    generate_math_lib()
