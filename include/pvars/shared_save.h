#ifndef PVARS_SHARED_SAVE_H
#define PVARS_SHARED_SAVE_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared save code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by aim_at_target. */
struct AimAtTargetVars {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by slot_machine_explode, slot_machine_init and 4 more. */
struct SlotMachineVars {
    /* 0x000 */ u8 unk_00[0x1e0];
    /* 0x1E0 */ f32 angle;
    /* 0x1E4 */ u8 unk_1E4[0x28];
    /* 0x20C */ f32 unk_20C;
    /* 0x210 */ u8 unk_210[0xc];
    /* 0x21C */ f32 slew;
    /* 0x220 */ u8 unk_220[4];
    /* 0x224 */ s32 reel_target_quarters;
    /* 0x228 */ u8 unk_228[4];
    /* 0x22C */ s32 timer;
    /* 0x230 */ u8 unk_230[0xc];
    /* 0x23C */ u8 rate[4];
    /* 0x240 */ s32 prize;
    /* 0x244 */ s32 reel_symbol_244;
    /* 0x248 */ s32 reel_symbol_248;
    /* 0x24C */ s32 reel_symbol_24C;
    /* 0x250 */ s32 explode;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ f32 angle2;
    /* 0x25C */ f32 unk_25C;
    /* 0x260 */ s32 jackpot_flash;
    /* 0x264 */ u8 unk_264;
    /* 0x265 */ u8 unk_265;
    /* 0x266 */ u8 unk_266;
    /* 0x267 */ u8 unk_267[1];
    /* 0x268 */ s32 sound_id;
};

/* Used by transport_walk_hero. */
struct TransportWalkHeroVars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ u8 unk_100;
};

#endif
