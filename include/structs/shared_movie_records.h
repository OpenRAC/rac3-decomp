#ifndef STRUCTS_SHARED_MOVIE_RECORDS_H
#define STRUCTS_SHARED_MOVIE_RECORDS_H

/* Records that the shared movie code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by annihilation_cutscene_screens_update, cutscene_screen_setup and 8 more. */
struct Picture {
    /* 0x00 */ s32 picture;
    /* 0x04 */ s32 frame;
    /* 0x08 */ u8 unk_08[0xc];
    /* 0x14 */ s32 unk_14;
};

/* Used by func_L03_0040E258, func_L05_0041A6E8 and func_L07_004218C0. */
struct CutsceneScreenSetupRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 frame;
    /* 0x58 */ s32 unk_58;
};

/* Used by fps_cam_apply_to_scripted_mp. */
struct FpsCamApplyRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 position[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[0x1c];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64[0x70];
    /* 0xD4 */ f32 angle;
    /* 0xD8 */ f32 angle2;
};

/* Used by movie_queue_reset_mp. */
struct MovieQueueResetRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 unk_08[0x50];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s8 unk_6C;
};

/* Used by galactic_ranger_fire. */
struct GalacticRangerFireOwnerVars {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ f32 damage;
    /* 0x84 */ f32 unk_84;
};

/* Used by movie_build_frame_upload. */
struct MovieBuildFrameUploadOut {
    /* 0x00 */ unsigned long unk_00;
    /* 0x08 */ unsigned long unk_08;
    /* 0x10 */ unsigned long unk_10;
    /* 0x18 */ unsigned long unk_18;
    /* 0x20 */ unsigned long unk_20;
    /* 0x28 */ unsigned long unk_28;
    /* 0x30 */ unsigned long unk_30;
    /* 0x38 */ unsigned long unk_38;
    /* 0x40 */ unsigned long unk_40;
    /* 0x48 */ unsigned long unk_48;
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ u32 unk_54;
    /* 0x58 */ unsigned long unk_58;
};

/* Used by galactic_ranger_update. */
struct GalacticRangerClassData2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 mode_flags;
};

/* Used by galactic_ranger_fire. */
struct GalacticRangerFireRecord {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *owner_vars;
    /* 0x6C */ u8 unk_6C[0x4c];
    /* 0xB8 */ void *unk_B8;
};

/* Used by galactic_ranger_hide. */
struct GalacticRangerHideRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by galactic_ranger_update. */
struct GalacticRangerRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x46];
    /* 0xB2 */ s16 unk_B2;
    /* 0xB4 */ u8 unk_B4[0x4];
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ u8 unk_BC[0x34];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by galactic_ranger_update. */
struct GalacticRangerRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by galactic_ranger_update. */
struct GalacticRangerRecord3 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by galactic_ranger_take_damage. */
struct GalacticRangerTakeDamageRecord {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x6];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0x2f];
    /* 0x6F */ u8 unk_6F;
};

/* Used by movie_build_frame_upload. */
struct MovieBuildFrameUploadOut2 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
};

#endif
