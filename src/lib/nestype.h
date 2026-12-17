// this lib exists only because I hate naming in stdint

#ifndef NESTYPE_H
#define NESTYPE_H

#include <stdint.h>

#define zeropage __attribute__((section(".zp.bss")))

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;

typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;

typedef union {
    u16 addr;
    struct {
        u8 low;
        u8 high;
    };
} addr16;

#endif