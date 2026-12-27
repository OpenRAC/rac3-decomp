#ifndef STRUCTS_SOUND_H
#define STRUCTS_SOUND_H

#include "common.h"
#include "vu0.h"

struct Moby;

/*
 * A slot of the sound table, as the code reaches it: the table plus slot * 0x80. The table has a
 * head of 0x80 bytes, so each slot's own fields start at 0x80. There are 52 slots.
 */
struct SoundSlot {
    /* 0x000 */ u8 table_head[0x80];
    /* 0x080 */ u8 unk_80[0x10];
    /* 0x090 */ u32 unk_90;
    /* 0x094 */ u8 unk_94[0x10];
    /* 0x0A4 */ u32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x8];
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ s32 reverb_depth;
    /* 0x0B8 */ s32 count;
    /* 0x0BC */ void *table;
    /* 0x0C0 */ u32 unk_C0;
    /* 0x0C4 */ void *definition; /* struct MobyClassSound: distances, volumes, pitch range */
    /* 0x0C8 */ s16 unk_C8;
    /* 0x0CA */ s16 unk_CA;
    /* 0x0CC */ s16 volume;
    /* 0x0CE */ s16 unk_CE;
    /* 0x0D0 */ u8 state; /* 0: free, 1 and 2: playing, 7: asked for, not started yet */
    /* 0x0D1 */ u8 unk_D1[0x2];
    /* 0x0D3 */ u8 serial;
    /* 0x0D4 */ s32 pitch;
    /* 0x0D8 */ s32 pitch_offset; /* added to the pitch change that the Doppler effect gives */
    /* 0x0DC */ struct Moby *owner;
    /* 0x0E0 */ vu0_v4 position;
    /* 0x0F0 */ vu0_v4 offset; /* from the owner, with flag 0x40 */
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u32 flags;
    /* 0x11C */ u8 unk_11C[0x4];
};

#endif
