#ifndef STRUCTS_GLOBALS_MOBY_H
#define STRUCTS_GLOBALS_MOBY_H

/*
 * Globals of mobys. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

struct Moby;

/* `blade_bot_attack_max_range`. */
struct BladeBotAttackMaxRange {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x4];
};

/* `checkpoint_message_moby`, the data at 0x68. */
struct CheckpointMessageMobyUnk68 {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 state;
    /* 0x10 */ s32 repeat;
    /* 0x14 */ s32 event;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 count;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 message;
};

/* `checkpoint_message_moby`. */
struct CheckpointMessageMoby {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0xF];
    /* 0x30 */ u8 distance;
    /* 0x31 */ u8 unk_31[0x37];
    /* 0x68 */ struct CheckpointMessageMobyUnk68 *pvars;
    /* 0x6C */ u8 unk_6C[0x44];
    /* 0xB0 */ u8 flag;
    /* 0xB1 */ u8 unk_B1[0x1];
    /* 0xB2 */ s16 index;
    /* 0xB4 */ u8 unk_B4[0x8];
    /* 0xBC */ u8 initialized;
    /* 0xBD */ u8 unk_BD[0x33];
    /* 0xF0 */ vu0_v4 rot;
};

/* `moby_class_defs`. */
struct MobyClassDefs {
    /* 0x00 */ void *packets;
    /* 0x04 */ u8 unk_04[0x2];
    /* 0x06 */ u8 metal_count;
    /* 0x07 */ u8 unk_07[0x5];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0x1];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[0x1];
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ void *unk_48;
};

/* `moby_class_update_table`. */
struct MobyClassUpdateTable {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
};

/* `moby_tex_address_pairs`. */
struct MobyTexAddressPairs {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
};

/* `tie_instances`. */
struct TieInstances {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ f32 x;
    /* 0x34 */ f32 y;
    /* 0x38 */ f32 z;
    /* 0x3C */ f32 unk_3C;
};

/* `triangle_glare_corners`. */
struct TriangleGlareCorners {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* `mp_sound_block`, the data at 0x80. */
struct MpSoundBlockUnk80 {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51[0x2F];
};

#endif
