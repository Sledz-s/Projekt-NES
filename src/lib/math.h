// Plik wygenerowany automatycznie. Nie edytuj go ręcznie.
// Generated automatically. Do not edit manually.
// sl3DZ 2026-2027

#ifndef MATH_LIB_H
#define MATH_LIB_H

#include <nestype.h> 

extern const i8 sin_table[256];

extern const u8 atan2_table[33];

u8 fast_atan2(i16 dx, i16 dy);

#define FAST_SIN(angle) (sin_table[(u8)(angle)])
#define FAST_COS(angle) (sin_table[(u8)((angle) + 64)])

#endif
