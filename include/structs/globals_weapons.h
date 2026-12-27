#ifndef STRUCTS_GLOBALS_WEAPONS_H
#define STRUCTS_GLOBALS_WEAPONS_H

/*
 * Globals of weapons. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

struct Moby;

/* `aim_candidate_pool_mp`. */
struct AimCandidatePoolMp {
    /* 0x00 */ struct Moby *obj;
    /* 0x04 */ f32 score;
    /* 0x08 */ void *next;
    /* 0x0C */ void **prev;
    /* 0x10 */ vu0_q pos;
};

/* `camera_forward`. */
struct CameraForward {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* `coll_line_result`. */
struct CollLineResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ struct Moby *moby;
    /* 0x1C */ s32 surface;
    /* 0x20 */ vu0_v4 position;
};

/* `dread_flame_particles`. */
struct DreadFlameParticles {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 dir;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 spin_end;
    /* 0x34 */ f32 angle;
    /* 0x38 */ f32 rise_start;
    /* 0x3C */ f32 rise;
    /* 0x40 */ f32 rise_end;
    /* 0x44 */ f32 size_start;
    /* 0x48 */ f32 size;
    /* 0x4C */ f32 size_end;
    /* 0x50 */ u8 unk_50[0x4];
    /* 0x54 */ s32 timer;
    /* 0x58 */ s32 duration;
    /* 0x5C */ s32 alpha_start;
    /* 0x60 */ s32 alpha;
    /* 0x64 */ s32 color_start;
    /* 0x68 */ s32 color;
    /* 0x6C */ s32 color_end;
    /* 0x70 */ s32 blend;
    /* 0x74 */ s32 state;
    /* 0x78 */ s32 kind;
    /* 0x7C */ void *owner;
};

/* `impact_burst_ember_blends`. */
struct ImpactBurstEmberBlends {
    /* 0x00 */ s32 unk_00[2];
};

/* `item_xp`. */
struct ItemXp {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ u8 unk_48[0x1D4];
    /* 0x21C */ s32 total;
    /* 0x220 */ u8 unk_220[0x3C];
    /* 0x25C */ s32 bolts;
};

/* `koros_particle_texture_lists`. */
struct KorosParticleTextureLists {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ u8 *unk_10;
    /* 0x014 */ u8 unk_14[0x48];
    /* 0x05C */ u8 *unk_5C;
    /* 0x060 */ u8 unk_60[0x124];
    /* 0x184 */ u8 *unk_184;
};

/* `lava_pools`. */
struct LavaPools {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ vu0_q flame_pos[2];
    /* 0x040 */ u8 unk_40[0x4A0];
    /* 0x4E0 */ s32 kind[2];
    /* 0x4E8 */ u8 unk_4E8[0x8];
    /* 0x4F0 */ f32 u_speed[4];
    /* 0x500 */ f32 unk_500[4];
    /* 0x510 */ f32 strength;
    /* 0x514 */ s32 active;
    /* 0x518 */ s32 phase;
    /* 0x51C */ f32 rate;
    /* 0x520 */ s32 hold;
    /* 0x524 */ u8 unk_524[0xC];
};

/* `lava_stream_points`. */
struct LavaStreamPoints {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ vu0_q vel;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 curve_slot;
    /* 0x3C */ u8 unk_3C[0x4];
};

/* `miniturret_list`. */
struct MiniturretList {
    /* 0x000 */ s32 unk_00[64];
    /* 0x100 */ s32 unk_100[64];
    /* 0x200 */ s32 unk_200[8];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ s32 unk_228;
};

/* `particle_type_textures`. */
struct ParticleTypeTextures {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 *unk_10;
    /* 0x14 */ u8 unk_14[0x48];
    /* 0x5C */ u8 *id;
    /* 0x60 */ u8 unk_60[0x4];
    /* 0x64 */ u8 *first;
    /* 0x68 */ u8 unk_68[0x20];
    /* 0x88 */ u8 *unk_88;
    /* 0x8C */ u8 unk_8C[0x48];
    /* 0xD4 */ u8 *texture;
};

/* `shot_event_active_list`, the data at 0x28. */
struct ShotEventActiveListUnk28 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
};

/* `shot_event_active_list`, the data at 0x40. */
struct ShotEventActiveListOwnA {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ u8 *target;
};

/* `shot_event_active_list`, the data at 0x44. */
struct ShotEventActiveListOwnB {
    /* 0x000 */ u8 unk_00[0x2D0];
    /* 0x2D0 */ u8 *target;
};

/* `shot_event_active_list`, the data at 0x48. */
struct ShotEventActiveListOwnC {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ u8 *target;
};

struct ShotEventActiveList;
struct ShotEventNode;

/* `shot_event_active_list`. */
struct ShotEventActiveList {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ struct ShotEventNode *prev;
    /* 0x24 */ struct ShotEventActiveList *next;
    /* 0x28 */ struct ShotEventActiveListUnk28 *unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x2];
    /* 0x36 */ s16 state;
    /* 0x38 */ s32 timer;
    /* 0x3C */ u8 unk_3C[0x4];
    /* 0x40 */ struct ShotEventActiveListOwnA *own_a;
    /* 0x44 */ struct ShotEventActiveListOwnB *own_b;
    /* 0x48 */ struct ShotEventActiveListOwnC *own_c;
    /* 0x4C */ u8 *moby;
    /* 0x50 */ u8 unk_50[0x8];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[0x4];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 spawned;
};

/* `team_colour_red_table`. */
struct TeamColourRedTable {
    /* 0x00 */ u8 unk_00[1];
};

/* `team_colour_table_mp`. */
struct TeamColourTableMp {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
};

/* `unlock_menu_rows`. */
struct UnlockMenuRows {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `weapon_menu_grid`. */
struct WeaponMenuGrid {
    /* 0x00 */ s32 item;
    /* 0x04 */ s32 level_text_ids[16];
};

/* `weapon_upgrade_glows`. */
struct WeaponUpgradeGlows {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ vu0_q vel;
    /* 0x20 */ f32 inner_size;
    /* 0x24 */ f32 outer_size;
    /* 0x28 */ f32 spin_step;
    /* 0x2C */ f32 angle;
    /* 0x30 */ s32 start_alpha;
    /* 0x34 */ s32 alpha;
    /* 0x38 */ s32 color;
    /* 0x3C */ s32 start_life2;
    /* 0x40 */ s32 start_life;
    /* 0x44 */ u8 *owner;
    /* 0x48 */ u8 unk_48[0x8];
};

/* `weapon_upgrade_strands`. */
struct WeaponUpgradeStrands {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *owner;
    /* 0x20 */ f32 scale;
    /* 0x24 */ u8 unk_24[0xC];
};

/* `mp_dome_blast_light`. */
struct MpDomeBlastLight {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 x;
    /* 0x24 */ f32 y;
    /* 0x28 */ f32 z;
};

/* `mp_video_state`. */
struct MpVideoState {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ unsigned long page;
    /* 0x018 */ u8 unk_18[0x58];
    /* 0x070 */ unsigned long nloop;
    /* 0x078 */ unsigned long eop;
    /* 0x080 */ u8 unk_80[0x28];
    /* 0x0A8 */ unsigned long nreg;
    /* 0x0B0 */ unsigned long regs0;
    /* 0x0B8 */ u8 unk_B8[0x8];
    /* 0x0C0 */ unsigned long page_C0;
    /* 0x0C8 */ u8 unk_C8[0x80];
    /* 0x148 */ unsigned long nloop_148;
    /* 0x150 */ s16 width;
    /* 0x152 */ s16 height;
    /* 0x154 */ u8 unk_154[0x4];
    /* 0x158 */ s16 storage_width;
    /* 0x15A */ s16 storage_height;
    /* 0x15C */ u8 unk_15C[0x4];
    /* 0x160 */ s16 w;
    /* 0x162 */ s16 height2;
    /* 0x164 */ s16 psm;
    /* 0x166 */ s16 fbp;
    /* 0x168 */ u8 unk_168[0x4];
    /* 0x16C */ s16 zpsm;
    /* 0x16E */ s16 zbp;
    /* 0x170 */ u8 unk_170[0x10];
    /* 0x180 */ unsigned long nreg_180;
    /* 0x188 */ unsigned long regs0_188;
    /* 0x190 */ u8 unk_190[0x8];
    /* 0x198 */ unsigned long page_198;
    /* 0x1A0 */ u8 unk_1A0[0x80];
    /* 0x220 */ s16 width_220;
    /* 0x222 */ s16 height_222;
    /* 0x224 */ s16 pixel_format;
    /* 0x226 */ s16 frame_page;
    /* 0x228 */ s16 storage_width_228;
    /* 0x22A */ s16 storage_height_22A;
    /* 0x22C */ s16 display_format;
    /* 0x22E */ s16 display_page;
    /* 0x230 */ u8 unk_230[0x4];
    /* 0x234 */ s16 reserved164;
    /* 0x236 */ u8 unk_236[0x2];
    /* 0x238 */ s16 offset_x;
    /* 0x23A */ s16 offset_y;
    /* 0x23C */ s16 depth_format;
    /* 0x23E */ s16 depth_page;
    /* 0x240 */ s32 status;
    /* 0x244 */ u8 unk_244[0x4];
};

/* `mp_weapon_table`. */
struct MpWeaponTable {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ s16 msg;
    /* 0x04 */ s16 primary;
    /* 0x06 */ s16 secondary;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x1];
    /* 0x0A */ s8 unk_0A;
    /* 0x0B */ s8 tag;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 animation;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u16 text_id;
    /* 0x14 */ u8 unk_14[0x8];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 enabled;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ s8 mp_weapon_index2;
    /* 0x22 */ u8 unk_22[0x2];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 rate;
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ f32 damage;
    /* 0x34 */ f32 damage2;
    /* 0x38 */ u8 unk_38[0x48];
};

#endif
