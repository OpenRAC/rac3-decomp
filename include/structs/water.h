#ifndef STRUCTS_WATER_H
#define STRUCTS_WATER_H

#include "common.h"
#include "vu0.h"

/* What the water surface sends to vector unit 1: the wave table and, after it, the values that this record
   names. A `.w` that is set apart carries an extra value in the unused part of a vector. */
typedef struct {
    /* 0x000 */ f32 waves[64];
    /* 0x100 */ vu0_v4 origin;   /* the grid in screen space: middle of its near edge */
    /* 0x110 */ vu0_v4 across;   /* step along the near edge; z holds how fast the grid gets wider */
    /* 0x120 */ vu0_v4 away;     /* step away from the camera */
    /* 0x130 */ vu0_v4 texture_origin;
    /* 0x140 */ vu0_v4 texture_across;
    /* 0x150 */ vu0_v4 texture_away;
    /* 0x160 */ vu0_v4 colour;
    /* 0x170 */ u8 unk_170[0x20];
    /* 0x190 */ vu0_v4 screen_scale;  /* w: fog slope */
    /* 0x1A0 */ vu0_v4 screen_offset; /* w: fog offset */
    /* 0x1B0 */ s32 grid_counts[4];
    /* 0x1C0 */ s32 strip_tag[4]; /* GIF tag of a strip of the surface */
    /* 0x1D0 */ u8 unk_1D0[0x40];
    /* 0x210 */ vu0_v4 reflection_u; /* w: scale */
    /* 0x220 */ vu0_v4 reflection_v; /* w: scale */
    /* 0x230 */ u8 unk_230[0x10];
    /* 0x240 */ s32 reflection_colour[4];
    /* 0x250 */ s32 reflection_tag[4]; /* GIF tag of a strip of the reflection */
    /* 0x260 */ vu0_v4 fog;            /* z: near value, w: far value */
    /* 0x270 */ s32 clip_flags[4];     /* masks of VU clip flags (1: +x, 2: -x, 4: +y, 8: -y, 0x30: z), by
                                       the edge of the screen that the grid starts from: the two sides
                                       next to it, then the edge itself */
    /* 0x280 */ s32 texture_tag[4];    /* GIF tag for the two register writes below */
    /* 0x290 */ long texture;
    /* 0x298 */ s32 texture_register; /* 6: TEX0_1 */
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ long reflection_texture;
    /* 0x2A8 */ s32 reflection_register; /* 7: TEX0_2 */
    /* 0x2AC */ s32 unk_2AC;
} WaterVuData;

#endif
