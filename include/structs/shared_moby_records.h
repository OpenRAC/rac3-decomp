#ifndef STRUCTS_SHARED_MOBY_RECORDS_H
#define STRUCTS_SHARED_MOBY_RECORDS_H

/* Records that the shared moby code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by aquatos_actor_look_at_update and moby_look_at_update. */
struct AquatosActorLookRecord {
    /* 0x000 */ vu0_v4 look;
    /* 0x010 */ u8 layer[0x64];
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ u8 unk_7C[4];
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0xc];
    /* 0x090 */ u8 layer2[0x64];
    /* 0x0F4 */ f32 unk_F4;
    /* 0x0F8 */ f32 unk_F8;
    /* 0x0FC */ u8 unk_FC[0x14];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 yaw_118;
    /* 0x11C */ f32 yaw_11C;
    /* 0x120 */ f32 gain;
    /* 0x124 */ f32 damping;
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ s32 split_to_layers;
    /* 0x130 */ u8 unk_130[8];
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ s32 timer_15_c;
    /* 0x14C */ u8 unk_14C;
    /* 0x14D */ u8 unk_14D[3];
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ s32 timer_158;
    /* 0x15C */ s32 timer_15C;
    /* 0x160 */ f32 pitch;
    /* 0x164 */ f32 yaw_164;
};

/* Used by class_sound_play. */
struct ClassSoundPlaySlotBase {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 sound_index;
    /* 0x0CC */ u8 unk_CC[0x10];
    /* 0x0DC */ s32 owner;
    /* 0x0E0 */ u8 unk_E0[0x28];
    /* 0x108 */ s32 class_id;
};

/* Used by class_sound_play_mp. */
struct ClassSoundPlayRecord {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 unk_CA;
    /* 0x0CC */ u8 unk_CC[0x10];
    /* 0x0DC */ void *moby;
    /* 0x0E0 */ u8 unk_E0[0x28];
    /* 0x108 */ s32 class_id;
};

/* Used by controller_copy_actor_settings. */
struct ControllerCopyActorDestVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by controller_copy_actor_settings. */
struct ControllerCopyActorSourceVars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74[8];
    /* 0x7C */ s32 unk_7C;
};

/* Used by controller_release_actor. */
struct ControllerReleaseActorRecord {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 class_id;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ s32 unk_50;
};

/* Used by controller_set_entry_move. */
struct ControllerSetEntryActorData {
    /* 0x000 */ u8 unk_00[0x480];
    /* 0x480 */ f32 distance;
    /* 0x484 */ f32 unk_484;
    /* 0x488 */ f32 unk_488;
    /* 0x48C */ f32 unk_48C;
};

/* Used by controller_set_entry_move. */
struct ControllerSetEntryRecord {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 class_id;
    /* 0x44 */ u8 unk_44[0xc];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[0x18];
    /* 0x6C */ s32 unk_6C;
};

/* Used by controller_spawn_actor. */
struct ControllerSpawnActorActorData {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[4];
    /* 0x008 */ void *unk_08;
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ void *unk_10;
    /* 0x014 */ u8 unk_14[8];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x450];
    /* 0x470 */ s32 unk_470;
};

/* Used by func_L01_003BACE8. */
struct ClassL01_003bace8Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x39];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x26];
    /* 0x96 */ u16 unk_96;
    /* 0x98 */ s32 unk_98;
};

/* Used by func_L01_0044FCD0. */
struct ClassL01_0044fcd0Record {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ u8 state;
    /* 0x11 */ u8 unk_11[9];
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B[0x1d];
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[6];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 substate;
    /* 0x49 */ u8 unk_49[0xf];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 unk_60[0x10];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 unk_72[3];
    /* 0x75 */ u8 unk_75;
    /* 0x76 */ u8 unk_76[1];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x30];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ u8 unk_B0[4];
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ s32 unk_BC;
};

/* Used by func_L01_0044FCD0. */
struct ClassL01_0044fcd0Health {
    /* 0x00 */ f32 damage;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x11];
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18[0x17];
    /* 0x2F */ u8 unk_2F;
};

/* Used by func_L01_0044FCD0. */
struct ClassL01_0044fcd0Hit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 length;
    /* 0x20 */ struct Moby *attacker;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[3];
    /* 0x2C */ f32 original;
    /* 0x30 */ s32 unk_30;
};

/* Used by func_L01_00452FB0. */
struct ClassL01_00452fb0Health {
    /* 0x00 */ f32 damage_0;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x11];
    /* 0x17 */ u8 damage_17;
    /* 0x18 */ u8 unk_18[0x17];
    /* 0x2F */ u8 unk_2F;
};

/* Used by func_L01_00452FB0. */
struct ClassL01_00452fb0Hit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 length;
    /* 0x20 */ struct Moby *attacker;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[3];
    /* 0x2C */ f32 original;
    /* 0x30 */ s32 unk_30;
};

/* Used by megabot_fire_mortar, megabot_thruster_effect and 3 more. */
struct MegabotFireMortarVars {
    /* 0x000 */ u8 unk_00[0x45];
    /* 0x045 */ u8 damage;
    /* 0x046 */ u8 unk_46[0xca];
    /* 0x110 */ vu0_v4 jet_velocity;
    /* 0x120 */ u8 unk_120[0x140];
    /* 0x260 */ void *moby;
    /* 0x264 */ u8 unk_264[0xf8];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ s32 unk_360;
};

/* Used by moby_burst_debris. */
struct MobyBurstDebrisRecord {
    /* 0x00 */ f32 minimum_0;
    /* 0x04 */ f32 minimum_4;
    /* 0x08 */ f32 minimum_8;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 maximum_10;
    /* 0x14 */ f32 maximum_14;
    /* 0x18 */ f32 maximum_18;
};

/* Used by moby_look_at_update. */
struct MobyLookRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xc2];
    /* 0xF8 */ f32 angle;
};

/* Used by moby_play_sound_mp. */
struct MobyPlaySoundRecord {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 unk_CA;
    /* 0x0CC */ u8 unk_CC[0x10];
    /* 0x0DC */ s32 moby;
    /* 0x0E0 */ u8 unk_E0[0x28];
    /* 0x108 */ s32 unk_108;
};

/* Used by moby_saved_value_store. */
struct MobySavedValueNewEntry {
    /* 0x00 */ s32 offset;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u16 size;
    /* 0x0A */ s16 tag;
    /* 0x0C */ s16 uid;
    /* 0x0E */ s16 class_id;
};

/* Used by moby_set_coll_entry. */
struct MobySetCollRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ vu0_v4 local;
};

/* Used by moby_spawn_at_moby. */
struct MobySpawnAtRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 type;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long unk_38;
    /* 0x40 */ u8 unk_40[0xb0];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by moby_spawn_copy. */
struct MobySpawnCopyRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[1];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0xb0];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by moby_spawn_copy_random_turn. */
struct MobySpawnCopyRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 kind;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0xb0];
    /* 0xF0 */ vu0_v4 angles;
};

/* Used by morphed_player_end_mp. */
struct MorphedPlayerEndRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by morphed_player_spawn_mp. */
struct MorphedPlayerRecord {
    /* 0x0000 */ u8 unk_00[0x40];
    /* 0x0040 */ u8 unk_40[0x60];
    /* 0x00A0 */ vu0_v4 unk_A0;
    /* 0x00B0 */ u8 unk_B0[0x228];
    /* 0x02D8 */ s16 unk_2D8;
    /* 0x02DA */ u8 unk_2DA[0x226a];
    /* 0x2544 */ s32 unk_2544;
};

/* Used by shrub_class_prepare_mp. */
struct ShrubClassPrepareRecord {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
};

/* Used by shrub_class_register. */
struct ShrubClassRegisterBillboard {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
};

/* Used by sound_start_mp. */
struct SoundStartSoundDef {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19[1];
    /* 0x1A */ u16 unk_1A;
};

/* Used by tyhrranoid_one_eyed_copy_settings. */
struct TyhrranoidOneEyedSourceVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x68];
    /* 0x88 */ s32 unk_88;
};

/* Used by tyhrranoid_one_eyed_warp_in_us. */
struct TyhrranoidOneEyedRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ f32 ground_z;
    /* 0x1C */ u8 unk_1C[0x8];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x9];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xd];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x51];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 unk_96[2];
    /* 0x98 */ s32 unk_98;
};

/* Used by unit_take_hit_mp. */
struct UnitTakeHitParams {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 state;
    /* 0x11 */ u8 unk_11[9];
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B[0x1d];
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[6];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 substate;
    /* 0x49 */ u8 unk_49[0xf];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 unk_60[0x10];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 unk_72[3];
    /* 0x75 */ u8 unk_75;
    /* 0x76 */ u8 unk_76[1];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x30];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
};

/* Used by unit_take_hit_mp. */
struct UnitTakeHitRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ void *attacker;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 raw_damage;
    /* 0x30 */ s32 unk_30;
};

/* Used by unit_take_hit_mp. */
struct UnitTakeHitHealthBlock {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0x11];
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s16 unk_1C;
};

/* Used by class_sound_play. */
struct ClassSoundPlayClassData {
    /* 0x00 */ u8 unk_00[0xd];
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E[0x1a];
    /* 0x28 */ void *unk_28;
};

/* Used by draw_object_ribbon_pair_pal. */
struct DrawObjectRibbonPairPalRecord {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 count;
    /* 0x30 */ u8 unk_30[0x8];
    /* 0x38 */ s32 unk_38;
};

/* Used by enemy_infection_update. */
struct EnemyInfectionSpheres {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by enemy_record_ground_material. */
struct EnemyRecordGroundMaterialGroundProbe {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 unk_94[0x44];
    /* 0xD8 */ u16 ground_material;
};

/* Used by enemy_zone_targets_add. */
struct EnemyZoneTargetsAddEntry {
    /* 0x00 */ u8 unk_00[0x5];
    /* 0x05 */ u8 team;
    /* 0x06 */ u16 unk_06;
};

/* Used by megabot_fire_gun and megabot_gun_volley_tick. */
struct MegabotFireGunVars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x21b];
    /* 0x260 */ void *moby;
    /* 0x264 */ u8 unk_264[0xf8];
    /* 0x35C */ s32 timer;
    /* 0x360 */ u8 unk_360[0x1c];
    /* 0x37C */ s32 texture;
    /* 0x380 */ s32 unk_380;
};

/* Used by moby_bangle_sphere. */
struct MobyBangleSphereEntry {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ s16 joint;
    /* 0x08 */ long unk_08;
};

/* Used by moby_carry_delta, moby_carry_pose and 2 more. */
struct MobyCarryPoseCollision {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x1c];
    /* 0x3C */ s32 unk_3C;
};

/* Used by moby_pin_apply. */
struct MobyPinApplyCollision {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x1c];
    /* 0x3C */ s32 unk_3C;
};

/* Used by moby_random_points_in_shapes. */
struct MobyRandomPointsInShapesData {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 center;
};

/* Used by moby_sound_update. */
struct MobySoundSlot {
    /* 0x00 */ u8 unk_00[0xca];
    /* 0xCA */ s16 unk_CA;
    /* 0xCC */ u8 unk_CC[0x10];
    /* 0xDC */ s32 unk_DC;
};

/* Used by morphed_player_spawn. */
struct MorphedPlayerSpawnBody {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xd0];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by func_L01_00336500 and func_L01_00336560. */
struct OrderStartChaseMobyVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 class_id;
    /* 0x44 */ u8 unk_44[0xc];
    /* 0x50 */ s32 unk_50;
};

/* Used by tfrag_data_prepare. */
struct TfragDataPrepareHeader2 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by controller_line_done and wrench_sparks. */
struct ControllerLineDoneVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74[0x4];
    /* 0x78 */ s16 unk_78;
};

/* Used by enemy_record_ground_material, enemy_take_hit and 1 more. */
struct EnemyRecordGroundMaterialVars2 {
    /* 0x00 */ void *health;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 unk_14[0x8];
    /* 0x1C */ void *ground_probe;
    /* 0x20 */ void *callback;
};

/* Used by megabot_set_path_distance, path_circle_crossings and 3 more. */
struct MegabotSetPathDistanceVars {
    /* 0x000 */ u8 unk_00[0x340];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ u8 unk_344[0x8];
    /* 0x34C */ f32 distance;
    /* 0x350 */ u8 unk_350[0x8];
    /* 0x358 */ void *path;
};

/* Used by moby_emit_glare_burst. */
struct MobyEmitGlareBurstRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
};

/* Used by moby_fade_effect_update. */
struct MobyFadeEffectRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by moby_guber_give_away and moby_guber_take_ownership. */
struct MobyGuberGiveAwayEntry {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0xb];
    /* 0x3C */ s32 time;
    /* 0x40 */ s32 unk_40;
};

/* Used by func_L13_003AF9E0 and moby_l13_group_alert. */
struct MobyL13GroupAlertVars {
    /* 0x000 */ u8 unk_00[0x2e8];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 unk_2EC[0xc];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0xdc];
    /* 0x3D8 */ s32 unk_3D8;
    /* 0x3DC */ u8 unk_3DC[0x8];
    /* 0x3E4 */ s32 unk_3E4;
};

/* Used by moby_play_sound. */
struct MobyPlaySoundClassData {
    /* 0x00 */ u8 unk_00[0xd];
    /* 0x0D */ u8 class_data;
    /* 0x0E */ u8 unk_0E[0x1a];
    /* 0x28 */ s32 sound_table;
};

/* Used by mp_node_rebuilt_three_times and mp_node_send_event_1. */
struct MpNodeRebuiltThreeTimesVars2 {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x98];
    /* 0xB8 */ s32 unk_B8;
};

/* Used by path_destination_clamp. */
struct PathDestinationClampRecord {
    /* 0x000 */ u8 unk_00[0x304];
    /* 0x304 */ f32 max_side;
    /* 0x308 */ u8 unk_308[0x50];
    /* 0x358 */ void *path;
};

/* Used by tyhrranoid_one_eyed_warp_in. */
struct TyhrranoidOneEyedWarpInRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

#endif
