// this lib exists only because I hate naming in stdint

#ifndef NESTYPE_H
#define NESTYPE_H

#include <stdint.h>

#define zeropage    __attribute__((section(".zp.bss")))
#define PRG_0       __attribute__((section(".prg_rom_0")))
#define ROM_USED    __attribute__((used))


typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;

typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;

typedef u16      word;
typedef u8       byte;

typedef union {
    u16 addr;
    struct {
        u8 low;
        u8 high;
    };
} addr16;

typedef struct {    // whole struct 3 bytes
    union {         // 2 bytes
        u16 addr;

        void *ptr; 
        void (*ptr_func)(void);
    };
    u8 bank;        // 1 byte
} farptr;

#endif