#ifndef STRUCTS_ANIMATION_TYPES_H
#define STRUCTS_ANIMATION_TYPES_H

/* Types that several animation files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 key;
    /* 0x01 */ u8 start_frame;
    /* 0x02 */ u8 pad[2];
    /* 0x04 */ f32 extra_accel;
    /* 0x08 */ f32 horizontal_speed;
    /* 0x0C */ f32 vertical_speed;
    /* 0x10 */ f32 horizontal_accel;
    /* 0x14 */ f32 vertical_accel;
    /* 0x18 */ f32 first_limit;
    /* 0x1C */ f32 second_limit;
} KnockbackPickAnimView;

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ KnockbackPickAnimView *e;
} MobyPickReactionSequenceView;

typedef struct {
    /* 0x00 */ u8 pad[0xC];
    /* 0x0C */ u8 n;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ MobyPickReactionSequenceView *arr[1];
} MpPickReactionSequenceView;

#endif
