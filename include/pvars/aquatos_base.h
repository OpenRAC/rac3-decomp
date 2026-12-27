#ifndef PVARS_AQUATOS_BASE_H
#define PVARS_AQUATOS_BASE_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the aquatos base code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by aquatos_controller_init, aquatos_controller_part2_update and
   aquatos_controller_update. */
struct AquatosControllerVars {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 moby_index;
    /* 0x008 */ u8 unk_08[8];
    /* 0x010 */ s32 moby_group_index;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ s32 slot;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 cuboid_index;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ s32 flag;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 flag2;
    /* 0x03C */ u8 unk_3C[0x14];
    /* 0x050 */ u8 unk_50;
    /* 0x051 */ u8 unk_51;
    /* 0x052 */ u8 unk_52;
    /* 0x053 */ u8 unk_53;
    /* 0x054 */ s32 cuboid_index2;
    /* 0x058 */ s32 moby_index2;
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ s32 cuboid_index3;
    /* 0x068 */ u8 unk_68[4];
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ u8 unk_70[4];
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ s32 cuboid_index4;
    /* 0x07C */ u8 unk_7C[4];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ s32 moby_index3;
    /* 0x094 */ u8 unk_94[0x10];
    /* 0x0A4 */ s32 moby_index5;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ s32 cuboid_index5;
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ s32 unk_B4;
    /* 0x0B8 */ void *volume;
    /* 0x0BC */ s32 unk_BC;
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ u8 unk_C4[0x14];
    /* 0x0D8 */ s32 moby_index4;
    /* 0x0DC */ s32 counter;
    /* 0x0E0 */ u8 unk_E0[0xc];
    /* 0x0EC */ s32 unk_EC;
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ u8 unk_F8[8];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u8 unk_118[0xc];
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 unk_128[4];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ vu0_v4 curve;
    /* 0x140 */ vu0_v4 unk_140;
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[0x80];
    /* 0x1E0 */ s32 unk_1E0;
};

/* Used by aquatos_security_beam_draw. */
struct AquatosSecurityBeamVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ u8 unk_130[0x20];
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ u8 unk_154[4];
    /* 0x158 */ s32 unk_158;
};

/* Used by enter_state_32_if_flagged. */
struct EnterState32IfFlaggedVars {
    /* 0x000 */ u8 unk_00[0x48c];
    /* 0x48C */ s32 unk_48C;
};

/* Used by floor_button_is_pressed_aquatos_base. */
struct FloorButtonIsPressedAquatosBaseVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 level_visited_index;
};

#endif
