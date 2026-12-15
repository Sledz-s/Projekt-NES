// Plik wygenerowany automatycznie. Nie edytuj go ręcznie.
// Generated automatically. Do not edit manually.
// sl3DZ 2026-2027

#ifndef MATH_LIB_H
#define MATH_LIB_H

#include <stdint.h>

extern const int8_t sin_table[256];

#define FAST_SIN(angle) (sin_table[(uint8_t)(angle)])
#define FAST_COS(angle) (sin_table[(uint8_t)((angle) + 64)])

#endif
