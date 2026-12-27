#ifndef STRUCTS_GLOBALS_ENEMIES_H
#define STRUCTS_GLOBALS_ENEMIES_H

/*
 * Globals of enemies. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

/* `arena_boss_jet_params`. */
struct ArenaBossJetParams {
    /* 0x00 */ vu0_q unk_00;
};

/* `billboard_quad_corners`. */
struct BillboardQuadCorners {
    /* 0x00 */ vu0_q unk_00;
};

/* `camera_position`, the data at 0x180. */
struct CameraPositionUnk180 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 pos[4];
};

/* `camera_position`. */
struct CameraPosition {
    /* 0x000 */ vu0_v4 pos;
    /* 0x010 */ u8 unk_10[0x8];
    /* 0x018 */ f32 move_angle;
    /* 0x01C */ u8 unk_1C[0x4];
    /* 0x020 */ vu0_v4 right;
    /* 0x030 */ vu0_v4 unk_30;
    /* 0x040 */ vu0_v4 forward;
    /* 0x050 */ void *camera;
    /* 0x054 */ u8 unk_54[0xF0];
    /* 0x144 */ u8 *unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0x34];
    /* 0x180 */ struct CameraPositionUnk180 view_sub;
    /* 0x1A0 */ u8 unk_1A0[0x1E0];
    /* 0x380 */ vu0_q forward_380;
    /* 0x390 */ u8 unk_390[0x98];
    /* 0x428 */ f32 fov;
    /* 0x42C */ u8 unk_42C[0x24];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ u8 unk_454[0xC];
};

/* `checkpoint_live_record`. */
struct CheckpointLiveRecord {
    /* 0x000 */ s32 valid;
    /* 0x004 */ u8 unk_04[0xC];
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ vu0_q unk_20;
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ u8 unk_3C;
    /* 0x03D */ u8 unk_3D;
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ u8 unk_40;
    /* 0x041 */ u8 unk_41;
    /* 0x042 */ u8 unk_42[0x2];
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ u8 unk_58[0x4];
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ u8 unk_60[0x404];
    /* 0x464 */ u8 arr[1];
    /* 0x465 */ u8 unk_465[0x7FF];
    /* 0xC64 */ s32 unk_C64;
    /* 0xC68 */ s32 unk_C68;
    /* 0xC6C */ u8 unk_C6C[0x4];
};

/* `final_boss_coll_result`. */
struct FinalBossCollResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *moby;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 pos;
};

/* `final_boss_game_camera`. */
struct FinalBossGameCamera {
    /* 0x000 */ vu0_v4 pos;
    /* 0x010 */ u8 unk_10[0x10];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x10];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x4];
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0x20];
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ u8 unk_70[0x6];
    /* 0x076 */ s16 unk_76;
    /* 0x078 */ u8 unk_78[0x1C];
    /* 0x094 */ s32 unk_94;
    /* 0x098 */ s16 unk_98;
    /* 0x09A */ u8 unk_9A[0x4];
    /* 0x09E */ s16 unk_9E;
    /* 0x0A0 */ u8 unk_A0[0xA4];
    /* 0x144 */ void *unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0x234];
    /* 0x380 */ vu0_v4 unk_380;
    /* 0x390 */ u8 unk_390[0xD0];
};

/* `final_boss_particle_texture_lists`. */
struct FinalBossParticleTextureLists {
    /* 0x000 */ u8 unk_00[0xD4];
    /* 0x0D4 */ u8 *unk_D4;
    /* 0x0D8 */ u8 unk_D8[0x20];
    /* 0x0F8 */ u8 *unk_F8;
    /* 0x0FC */ u8 unk_FC[0x74];
    /* 0x170 */ u8 *unk_170;
    /* 0x174 */ u8 unk_174[0x14];
    /* 0x188 */ u8 *unk_188;
};

/* `shape_group_table`, the data at 0x20. */
struct ShapeGroupTableRecs {
    /* 0x00 */ u8 unk_00[0x12];
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ s32 *list;
    /* 0x24 */ u8 unk_24[0xC];
};

/* `shape_group_table`. */
struct ShapeGroupTable {
    /* 0x00 */ s32 count;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ struct ShapeGroupTableRecs recs[1];
};

#endif
