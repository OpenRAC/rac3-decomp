#ifndef COMMON_H
#define COMMON_H

/* Base integer/float typedefs used throughout the project. Matches the
 * set localdecomp already generates for its own isolated single-function
 * builds (see localdecomp_common.h in server.py) -- kept identical so a
 * function's behavior under a full project build matches what it showed
 * under localdecomp.
 */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

/* An angle in degrees as radians. The game's source has its angles in degrees: Korea's build, whose
 * compiler option folds a division into another last digit, shows where (docs/build/asian-versions.md).
 */
#define DEG_TO_RAD(degrees) ((degrees) * (3.1415927f / 180.0f))

/* The time of one frame in seconds on NTSC discs, for amounts a second. PAL's is 1.0f / 50.0f. */
#define NTSC_FRAME_TIME (1.0f / 60.0f)
#define NTSC_FRAME_TIME_SQUARED (1.0f / 3600.0f)

/* INCLUDE_ASM / INCLUDE_RODATA -- lets a not-yet-decompiled function pull
 * in its target .s directly via inline asm .include, resolved by the
 * assembler at compile time (see include/include_asm.h for the real
 * macro definitions).
 */
#include "include_asm.h"

#endif /* COMMON_H */
