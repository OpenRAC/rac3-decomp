#ifndef STRUCTS_STARSHIP_PHOENIX_RECORDS_H
#define STRUCTS_STARSHIP_PHOENIX_RECORDS_H

/* Records that the starship phoenix code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by challenge_menu_update. */
struct ChallengeMenuRecord {
    /* 0x000 */ u8 unk_00[0xff];
    /* 0x0FF */ u8 unk_FF;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ u8 unk_104[0xe];
    /* 0x112 */ u8 unk_112;
};

/* Used by challenge_spawner_release. */
struct ChallengeSpawnerReleaseRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[2];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24[0xd4];
    /* 0xF8 */ f32 rotation_z;
};

/* Used by lobber_enemy_set_state. */
struct LobberEnemyRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ s32 unk_38;
};

/* Used by lobber_enemy_set_state. */
struct LobberEnemyVars2 {
    /* 0x000 */ u8 unk_00[0x188];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x178];
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ u8 unk_308[8];
    /* 0x310 */ s16 unk_310;
};

/* Used by sprayer_enemy_set_state. */
struct SprayerEnemySlowValues {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* Used by sprayer_enemy_set_state. */
struct SprayerEnemyMoveValues {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* In item_owned. Used by vr_course_begin and vr_course_pad_init. */
struct ItemOwnedRecord {
    /* 0x00 */ u8 unk_00[0xb];
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[8];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[1];
    /* 0x16 */ u8 unk_16;
};

/* Used by vr_course_pad_update. */
struct VrCoursePadVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ s32 unk_08;
};

/* Used by challenge_enemy_steer_around. */
struct ChallengeEnemySteerAroundOtherBytes {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by challenge_menu_refresh. */
struct ChallengeMenuRefreshRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by challenge_rule_icons. */
struct ChallengeRuleIconsRow {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by challenge_set_open_sections. */
struct ChallengeSetOpenSectionsVars {
    /* 0x00 */ u8 unk_00[0xf6];
    /* 0xF6 */ u8 mask;
    /* 0xF7 */ s8 unk_F7;
};

/* Used by func_L03_003A2C68. */
struct ClassL03_003A2C68Record {
    /* 0x0000 */ u8 unk_00[0xa48];
    /* 0x0A48 */ s32 swingshot_released;
    /* 0x0A4C */ u8 unk_A4C[0x1b78];
    /* 0x25C4 */ s32 state;
};

/* Used by enemy_group_attack_order_next. */
struct EnemyGroupAttackOrderNextBlock {
    /* 0x00 */ u8 unk_00[0x1a];
    /* 0x1A */ s16 order;
    /* 0x1C */ u8 unk_1C;
};

/* Used by enemy_group_attack_order_release. */
struct EnemyGroupAttackOrderReleaseBlock {
    /* 0x00 */ u8 unk_00[0x1a];
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 unk_1C;
};

/* Used by lobber_enemy_draw_ring. */
struct LobberEnemyDrawRingArg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
};

/* Used by lunger_enemy_draw_ring. */
struct LungerEnemyDrawRingRecord {
    /* 0x000 */ u8 unk_00[0x454];
    /* 0x454 */ f32 unk_454;
    /* 0x458 */ u8 unk_458[0x3];
    /* 0x45B */ u8 unk_45B;
};

/* Used by phoenix_armor_restore_trigger_update. */
struct PhoenixArmorRestoreTriggerTab {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u16 unk_40;
    /* 0x42 */ u8 unk_42[0x36];
    /* 0x78 */ u16 unk_78;
};

/* Used by phoenix_help_controller_update. */
struct PhoenixHelpControllerHeroBase {
    /* 0x0000 */ u8 unk_00[0xa48];
    /* 0x0A48 */ s32 swingshot_released;
    /* 0x0A4C */ u8 unk_A4C[0x1b78];
    /* 0x25C4 */ s32 state;
};

/* Used by phoenix_use_prompt_spot_update. */
struct PhoenixUsePromptSpotRatchet {
    /* 0x0000 */ u8 unk_00[0x360];
    /* 0x0360 */ s32 ground_frames;
    /* 0x0364 */ u8 unk_364[0x225c];
    /* 0x25C0 */ void *body_moby;
};

/* Used by sprayer_enemy_draw_ring. */
struct SprayerEnemyDrawRingArg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
};

/* Used by challenge_award_prize and challenge_group_apply. */
struct ChallengeAwardPrizeVars {
    /* 0x000 */ u8 unk_00[0xc0];
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ u8 unk_C4[0x44];
    /* 0x108 */ s32 prize;
};

/* Used by vr_course_camera_update. */
struct VrCourseCameraVolume {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

#endif
