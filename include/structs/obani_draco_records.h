#ifndef STRUCTS_OBANI_DRACO_RECORDS_H
#define STRUCTS_OBANI_DRACO_RECORDS_H

/* Records that the obani draco code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by Angle, obani_shockwave_damage and obani_shockwave_update. */
struct ObaniShockwaveRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x50];
    /* 0x68 */ void *unk_68;
};

/* Used by boss_fight_boss_send_to_spot. */
struct BossFightBossRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0xc0];
    /* 0xF0 */ vu0_v4 facing;
};

/* Used by boss_fight_tally_fighters. */
struct BossFightTallyHelperFuncs {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ void *unk_28;
    /* 0x2C */ void *unk_2C;
    /* 0x30 */ void *unk_30;
};

/* Used by boss_fight_tally_fighters. */
struct BossFightTallyBossFuncs {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ void *unk_2C;
    /* 0x30 */ void *unk_30;
};

/* Used by obani_shockwave_draw_us. */
struct ObaniShockwaveRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_v4 rot;
};

/* Used by obani_teleporter_reset. */
struct ObaniTeleporterResetDamageRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[8];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[0x20];
    /* 0x2F */ u8 unk_2F;
};

/* Used by obani_teleporter_reset. */
struct ObaniTeleporterResetTargetRecord {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[0x2e];
    /* 0x38 */ s16 unk_38;
};

/* Used by obani_timed_blast_hazard_update and obani_timed_blast_shot_spawn. */
struct ObaniTimedBlastMember {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x8a];
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ u8 unk_AC[0x14];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x10];
    /* 0xE0 */ vu0_v4 unk_E0;
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by Angle_003B1B58. */
struct Angle003B1B58Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by boss_fight_boss_place_opposite_hero. */
struct BossFightBossPlaceOppositeHeroBossFuncs {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ u8 unk_14[0x4];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ void *unk_1C;
};

/* Used by boss_fight_boss_send_to_spot. */
struct BossFightBossSendToSpotBossFuncs {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ u8 unk_14[0x4];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ void *unk_28;
};

/* Used by boss_fight_boss_withdraw. */
struct BossFightBossWithdrawBossFuncs {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 unk_0C[0x24];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *unk_34;
};

/* Used by boss_fight_controller. */
struct BossFightControllerRecord {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x4c];
    /* 0xB8 */ void *moby;
};

/* Used by boss_fight_group_follow_health. */
struct BossFightGroupFollowHealthBossPvars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
};

/* Used by boss_fight_health_below_percent. */
struct BossFightHealthBelowPercentBossPvars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
};

/* Used by boss_fight_helpers_deploy_floor. */
struct BossFightHelpersDeployFloorHelper {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ void *unk_1C;
};

/* Used by boss_fight_helpers_fill_spots. */
struct BossFightHelpersFillSpotsHelperFuncs {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[0x8];
    /* 0x28 */ void *unk_28;
};

/* Used by boss_fight_helpers_order_attacks. */
struct BossHelperMethods {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ void *unk_40;
};

/* Used by boss_fight_helpers_recall. */
struct BossFightHelpersRecallHelperFuncs {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 unk_0C[0x28];
    /* 0x34 */ void *unk_34;
};

/* Used by boss_fight_tally_fighters. */
struct BossFightTallyFightersBossPvars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
};

/* Used by obani_boss_set_movement_enabled. */
struct ObaniBossSetMovementEnabledVars {
    /* 0x00 */ u8 unk_00[0xec];
    /* 0xEC */ f32 unk_EC;
    /* 0xF0 */ f32 unk_F0;
};

/* Used by obani_shockwave_update. */
struct ObaniShockwaveState {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s16 unk_78;
    /* 0x7A */ u16 unk_7A;
};

/* Used by obani_teleporter_set_movement. */
struct ObaniTeleporterSetMovementRecord {
    /* 0x00 */ u8 unk_00[0xec];
    /* 0xEC */ f32 unk_EC;
    /* 0xF0 */ f32 unk_F0;
};

/* Used by obani_boss_appear, obani_boss_get_order and 8 more. */
struct ObaniBossAppearVars2 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x2cc];
    /* 0x300 */ s8 unk_300;
    /* 0x301 */ s8 order;
    /* 0x302 */ s8 unk_302;
    /* 0x303 */ u8 unk_303;
    /* 0x304 */ s16 unk_304;
};

/* Used by obani_shockwave_damage and obani_teleporter_update. */
struct ObaniShockwaveDamageDL21 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x8e];
    /* 0xAA */ s16 unk_AA;
};

/* Used by obani_teleporter_get_spot, obani_teleporter_get_status and 6 more. */
struct ObaniTeleporterGetSpotVars {
    /* 0x000 */ u8 unk_00[0x300];
    /* 0x300 */ s8 unk_300;
    /* 0x301 */ s8 order;
    /* 0x302 */ s8 unk_302;
};

#endif
