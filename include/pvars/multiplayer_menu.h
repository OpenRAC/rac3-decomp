#ifndef PVARS_MULTIPLAYER_MENU_H
#define PVARS_MULTIPLAYER_MENU_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the multiplayer menu code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by func_L39_00537208. */
struct ClassL39_00537208Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x26];
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 second;
    /* 0x40 */ u8 unk_40[0x11];
    /* 0x51 */ u8 unk_51;
    /* 0x52 */ u8 unk_52[0xa];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ u16 unk_7C;
};

/* Used by func_L39_0054CB98. */
struct ClassL39_0054cb98Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 second;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 gravity;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
};

#endif
