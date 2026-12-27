#ifndef STRUCTS_MP_FONT_TYPES_H
#define STRUCTS_MP_FONT_TYPES_H

/* Types that several mp font files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u32 pageAndKerning;
    /* 0x04 */ u32 metrics;
} PrintFontGlyph;

#endif
