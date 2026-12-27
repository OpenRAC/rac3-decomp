#ifndef STRUCTS_SHARED_WEAPONS_RECORDS_H
#define STRUCTS_SHARED_WEAPONS_RECORDS_H

/* Records that the shared weapons code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by agent_comet_spawn and agent_comet_update_us. */
struct AgentCometRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ long unk_30;
    /* 0x38 */ u8 unk_38[0x18];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 angle;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 slot;
    /* 0x64 */ s32 oclass;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 variant;
    /* 0x74 */ s32 target;
    /* 0x78 */ u8 unk_78[0x32];
    /* 0xAA */ s16 unk_AA;
};

/* Used by agent_comet_update. */
struct AgentCometParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
};

/* Used by annihilator_muzzle_smoke. */
struct AnnihilatorMuzzleSmokeRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 life;
};

/* Used by annihilator_muzzle_smoke. */
struct AnnihilatorMuzzleSmokeSmokeData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 life;
};

/* Used by annihilator_update. */
struct AnnihilatorTarget {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[9];
    /* 0x31 */ u8 unk_31;
};

/* Used by arcing_shot_impact_burst. */
struct ArcingShotImpactParticle {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by arcing_shot_impact_burst. */
struct ArcingShotImpactRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by auto_turret_aim. */
struct AutoTurretAimVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ void *moby;
    /* 0x44 */ u8 unk_44[0x20];
    /* 0x64 */ f32 angle;
    /* 0x68 */ f32 angle2;
};

/* Used by auto_turret_joints_update. */
struct AutoTurretJointsVars {
    /* 0x000 */ u8 unk_00[0x64];
    /* 0x064 */ f32 angle;
    /* 0x068 */ f32 unk_68;
    /* 0x06C */ u8 unk_6C[4];
    /* 0x070 */ u8 layer[0x68];
    /* 0x0D8 */ f32 yaw_offset;
    /* 0x0DC */ u8 unk_DC[0x14];
    /* 0x0F0 */ u8 layer2[0x60];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ u8 unk_154[0x1c];
    /* 0x170 */ u8 layer3[0x60];
    /* 0x1D0 */ f32 unk_1D0;
};

/* Used by billboard_packet_init. */
struct BillboardPacketRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by blade_disc_update. */
struct BladeDiscTgt {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ long unk_30;
};

/* Used by bouncer_canister_update. */
struct BouncerCanisterRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
};

/* Used by bouncer_muzzle. */
struct BouncerMuzzleSmokeVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
};

/* Used by breakable_parts_update and small_blast_spawn. */
struct SmallBlastPos {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ void *moby;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 hit_damage;
};

/* Used by disc_blade_smoke_trail. */
struct DiscBladeSmokeParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by disc_blade_update_us. */
struct DiscBladeTarget {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 unk_31;
};

/* Used by dread_flame_emitter_start, dread_flame_emitter_update and 2 more. */
struct DreadFlameRecord {
    /* 0x00 */ vu0_v4 emitter_ptr;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ void *owner;
    /* 0x34 */ s32 duration;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 radius;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* Used by energy_shot_trail. */
struct EnergyShotTrailParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by flame_quad_packet_init. */
struct FlameQuadPacketRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by flux_rifle_fire_mp. */
struct FluxRifleFireVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x24];
    /* 0x3C */ void *ratchet;
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by flux_rifle_shot. */
struct FluxRifleShotVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 light;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x10];
    /* 0x2C */ void *target;
};

/* Used by func_L01_0036C828. */
struct ClassL01_0036c828DamageRecord {
    /* 0x00 */ vu0_v4 info;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ f32 angle_then_damage;
};

/* Used by func_L01_0036D168 and func_L01_0036E120. */
struct ClassL01_0036d168Streak {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 color_4;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 color_C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 muzzle_pos;
};

/* Used by func_U_L01_00395480. */
struct ClassU_l01_00395480Record {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x40];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 angle;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 oclass;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
};

/* Used by glow_strand_update. */
struct GlowStrandParticle {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 position;
};

/* Used by homing_rocket_blast_particles. */
struct HomingRocketBlastRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by homing_rocket_explosion_update. */
struct HomingRocketExplosionRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by homing_rocket_flash_draw. */
struct HomingRocketFlashRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
};

/* Used by laser_beam_switch_off and laser_emitter_trace. */
struct LaserHit {
    /* 0x00 */ s32 hit;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by laser_emitter_model_update_us. */
struct LaserEmitterModelRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xd];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x2b];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x48];
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ u8 unk_BC[4];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by laser_emitter_second_model_update_us. */
struct LaserEmitterSecondRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xd];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x74];
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ u8 unk_BC[4];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by laser_receiver_body_spawn. */
struct LaserReceiverBodyParent {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ long light;
};

/* Used by laser_receiver_mount_update. */
struct LaserReceiverMountRecord {
    /* 0x00 */ u8 unk_00[0xf0];
    /* 0xF0 */ f32 rotation_x;
    /* 0xF4 */ f32 rotation_y;
    /* 0xF8 */ f32 rotation_z;
};

/* Used by laser_redirect_point and laser_redirect_ready. */
struct LaserRedirectVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08[0x48];
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ u8 unk_70[0x20];
    /* 0x90 */ vu0_v4 unk_90;
    /* 0xA0 */ s32 unk_A0;
};

/* Used by laser_relay_init and laser_relay_spawn. */
struct LaserRelayRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[2];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[1];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[0x14];
    /* 0x48 */ f32 unk_48;
};

/* Used by lava_gun_glow_draw. */
struct LavaGunGlowPlayer {
    /* 0x0000 */ u8 unk_00[0x23a0];
    /* 0x23A0 */ vu0_v4 unk_23A0;
};

/* Used by lure_follower_update. */
struct LureFollowerRecord {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ f32 unk_80;
    /* 0x0084 */ f32 unk_84;
    /* 0x0088 */ u8 unk_88[0x2538];
    /* 0x25C0 */ void *body_moby;
};

/* Used by lure_follower_upkeep. */
struct LureFollowerUpkeepPvarBytes {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x28a];
    /* 0x2C0 */ f32 unk_2C0;
};

/* Used by megabot_cannon_aim_us and megabot_turret_aim_us. */
struct MegabotRecord2 {
    /* 0x000 */ u8 unk_00[0x260];
    /* 0x260 */ void *unk_260;
    /* 0x264 */ u8 unk_264[0xf8];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x10];
    /* 0x370 */ f32 unk_370;
    /* 0x374 */ u8 unk_374[0x18];
    /* 0x38C */ s32 unk_38C;
    /* 0x390 */ u8 unk_390[0x10];
    /* 0x3A0 */ u8 unk_3A0[0x60];
    /* 0x400 */ vu0_v4 unk_400;
    /* 0x410 */ u8 unk_410[0x10];
    /* 0x420 */ u8 unk_420[0x60];
    /* 0x480 */ vu0_v4 unk_480;
};

/* Used by megabot_cannon_clamp_angles. */
struct MegabotCannonClampRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 angle2;
};

/* Used by megabot_cannon_muzzle. */
struct MegabotCannonMuzzleJointMatrix {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by mine_aim_predict. */
struct MineAimPredictRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x16];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ u8 unk_38[0x44];
    /* 0x7C */ u16 mp_player_object_index;
};

/* Used by mine_fire_message_fill. */
struct MineFireMessageRecord {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
};

/* Used by mine_spawn_held. */
struct MineSpawnHeldOther {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x50];
    /* 0xBC */ u8 unk_BC;
};

/* Used by mine_spawn_held. */
struct MineSpawnHeldRecord {
    /* 0x0000 */ s32 unk_00;
    /* 0x0004 */ u8 unk_04[0x130c];
    /* 0x1310 */ s32 unk_1310;
    /* 0x1314 */ u8 unk_1314[0x6f4];
    /* 0x1A08 */ long unk_1A08;
    /* 0x1A10 */ u8 unk_1A10[4];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xa73];
    /* 0x2488 */ s16 unk_2488;
    /* 0x248A */ u8 unk_248A[0xba];
    /* 0x2544 */ u16 unk_2544;
    /* 0x2546 */ u8 unk_2546[2];
    /* 0x2548 */ s32 team;
};

/* Used by mine_throw. */
struct MineThrowRecord {
    /* 0x0000 */ u8 unk_00[0x140];
    /* 0x0140 */ vu0_v4 level_velocity;
    /* 0x0150 */ u8 unk_150[0x17c];
    /* 0x02CC */ s32 unk_2CC;
    /* 0x02D0 */ u8 water_surface_normal[8];
    /* 0x02D8 */ s16 unk_2D8;
    /* 0x02DA */ u8 unk_2DA[0x224a];
    /* 0x2524 */ void *unk_2524;
};

/* Used by miniturret_turret_update. */
struct MiniturretTurretHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ u8 unk_20;
};

/* Used by moby_class_copy_anims. */
struct MobyClassCopyRecord {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B[1];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E[0xa];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ s32 unk_28;
};

/* Used by mp_trail_projectile_update. */
struct MpTrailProjectileParticle {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 trail_pos;
};

/* Used by nitro_blast_smoke. */
struct NitroBlastSmokeRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
};

/* Used by projectile_spark_trail. */
struct ProjectileSparkTrailRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by projectile_trail_free. */
struct ProjectileTrailFreePuffData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
};

/* Used by rift_fire_flame_draw. */
struct RiftFireFlameRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *pvars;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by rift_update. */
struct RiftRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x2a];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 unk_2F[5];
    /* 0x34 */ u8 unk_34;
};

/* Used by rift_update_us. */
struct RiftRecord2 {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x20];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x38];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x3c];
    /* 0xA8 */ u8 unk_A8;
    /* 0xA9 */ u8 unk_A9[0x47];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by rocket_launcher_fire_fx_mp. */
struct RocketLauncherFireParticle {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 colour_4;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 colour_C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 muzzle_pos;
};

/* Used by rocket_launcher_smoke_fx_mp. */
struct RocketLauncherSmokeParticle {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 life;
};

/* Used by rocket_launcher_smoke_fx_mp. */
struct RocketLauncherSmokeParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 life;
};

/* Used by rocket_spawn_mp. */
struct RocketRecord {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[7];
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x12];
    /* 0x1E */ u16 unk_1E;
};

/* Used by shock_blaster_muzzle. */
struct ShockBlasterMuzzleSmoke {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by shock_blaster_muzzle. */
struct ShockBlasterMuzzleSmokeData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by shock_cannon_muzzle_burst. */
struct ShockCannonMuzzleParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by shock_cannon_muzzle_burst. */
struct ShockCannonMuzzleRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by shot_event_add. */
struct ShotEventAddRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s16 type;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 tick;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ u32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 net;
};

/* Used by shot_event_replay. */
struct ShotEventReplayShooter {
    /* 0x0000 */ s32 ratchet;
    /* 0x0004 */ u8 unk_04[0x1c];
    /* 0x0020 */ vu0_v4 unk_20;
    /* 0x0030 */ u8 unk_30[0x420];
    /* 0x0450 */ void *sound_source;
    /* 0x0454 */ u8 unk_454[0x20d0];
    /* 0x2524 */ s32 thrower_moby;
    /* 0x2528 */ void *unk_2528;
    /* 0x252C */ u8 unk_252C[0x1c];
    /* 0x2548 */ s32 style;
};

/* Used by shot_event_replay. */
struct ShotEventReplayRecord {
    /* 0x000 */ u8 unk_00[0xf4];
    /* 0x0F4 */ f32 unk_F4;
    /* 0x0F8 */ f32 yaw;
    /* 0x0FC */ u8 unk_FC[0x1d4];
    /* 0x2D0 */ void *moby;
    /* 0x2D4 */ u8 unk_2D4[0x4];
    /* 0x2D8 */ void *unk_2D8;
    /* 0x2DC */ void *unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x1e];
    /* 0x2FE */ u8 unk_2FE;
    /* 0x2FF */ u8 unk_2FF;
    /* 0x300 */ u8 unk_300[0x10];
    /* 0x310 */ f32 unk_310;
};

/* Used by shot_event_replay. */
struct ShotEventReplayRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 velocity;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ u8 unk_2C[8];
    /* 0x34 */ u16 state;
    /* 0x36 */ u8 unk_36[0x16];
    /* 0x4C */ void *shooter;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ s32 unk_58;
};

/* Used by sniper_beam_update_mp. */
struct SniperBeamRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 position2;
    /* 0x30 */ u8 unk_30[0x20];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ u8 unk_52[2];
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
};

/* Used by sniper_shot_send_hit_mp. */
struct SniperShotSendRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x28];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39[2];
    /* 0x3B */ u8 unk_3B;
    /* 0x3C */ void *unk_3C;
};

/* Used by switch_group_apply and switch_target_apply. */
struct SwitchSettings {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s8 unk_78;
    /* 0x79 */ s8 unk_79;
    /* 0x7A */ u8 unk_7A[1];
    /* 0x7B */ s8 unk_7B;
    /* 0x7C */ s8 unk_7C;
};

/* Used by thrower_projectile_trail_draw. */
struct ThrowerProjectileTrailOwnerVars {
    /* 0x000 */ u8 unk_00[0x310];
    /* 0x310 */ u8 unk_310[0x200];
    /* 0x510 */ u8 unk_510[0x200];
    /* 0x710 */ vu0_v4 vertices;
    /* 0x720 */ vu0_v4 unk_720;
    /* 0x730 */ u8 unk_730[0x1e0];
    /* 0x910 */ f32 tex;
    /* 0x914 */ s32 unk_914;
    /* 0x918 */ s32 steps;
};

/* Used by turret_chain_node_init. */
struct TurretChainNodeControlVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x1c];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 unk_80[0x10];
    /* 0x90 */ s32 unk_90;
};

/* In camera_transform_rilgar. Used by turret_explode. */
struct CameraTransformRilgar {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by turret_l12_aim_joints_us. */
struct TurretAimJointsRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x3d];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x88];
    /* 0xF8 */ f32 angle;
};

/* Used by turret_l12_find_target. */
struct TurretFindTargetVars {
    /* 0x000 */ u8 unk_00[0x14c];
    /* 0x14C */ s16 unk_14C;
    /* 0x14E */ u8 unk_14E[0x112];
    /* 0x260 */ s32 zone_260;
    /* 0x264 */ f32 scale_264;
    /* 0x268 */ s32 zone_268;
    /* 0x26C */ f32 scale_26C;
};

/* Used by weapon_muzzle_blast_fx_mp. */
struct WeaponMuzzleBlastSmoke {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by weapon_muzzle_blast_fx_mp. */
struct WeaponMuzzleBlastRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by agent_comet_update. */
struct AgentCometParticle {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by agent_comet_update. */
struct AgentCometRecord3 {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by blast_pieces_spawn. */
struct BlastPiecesSpawnRecord {
    /* 0x000 */ u8 unk_00[0xdc];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x38];
    /* 0x118 */ s32 unk_118;
};

/* Used by ember_shot_trail_emit. */
struct EmberShotTrailEmitParticleTable {
    /* 0x000 */ u8 unk_00[0x16c];
    /* 0x16C */ void *unk_16C;
    /* 0x170 */ u8 unk_170[0x14];
    /* 0x184 */ void *unk_184;
};

/* Used by flux_rifle_update. */
struct FluxRifleTargetGuber {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x10];
    /* 0x14 */ void *unk_14;
};

/* Used by flux_trail_step. */
struct FluxTrailStepPoint {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 angle;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ f32 angle2;
};

/* Used by gadget_events_init. */
struct GadgetEventsQueue {
    /* 0x000 */ u8 unk_00[0x368];
    /* 0x368 */ s32 ratchet;
    /* 0x36C */ s16 unk_36C;
};

/* Used by homing_rocket_explosion_update. */
struct HomingRocketExplosionRecord2 {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by homing_rocket_home. */
struct HomingRocketHomeTgt {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 goal;
    /* 0x20 */ u8 unk_20;
};

/* Used by laser_emitter_trace. */
struct LaserEmitterTraceOther2 {
    /* 0x000 */ u8 unk_00[0x24];
    /* 0x024 */ void *unk_24;
    /* 0x028 */ u8 unk_28[0x4];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ u8 unk_30[0x10c];
    /* 0x13C */ s32 unk_13C;
};

/* Used by laser_emitter_trace and laser_register_gadget_hits. */
struct LaserRegisterGadgetHitsVars {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ void *relay;
    /* 0x008 */ void *receiver;
    /* 0x00C */ u8 unk_0C[0x10];
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ u8 unk_24[0xc];
    /* 0x030 */ void *receiver2;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ u8 unk_38[0x14];
    /* 0x04C */ s32 unk_4C;
    /* 0x050 */ vu0_v4 beam;
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ u8 unk_70[0x20];
    /* 0x090 */ vu0_v4 unk_90;
    /* 0x0A0 */ s32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xc];
    /* 0x0B0 */ vu0_v4 beam2;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x20];
    /* 0x0F0 */ vu0_v4 unk_F0;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ u8 unk_114[0xc];
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ u8 unk_124[0x2c];
    /* 0x150 */ vu0_v4 aim_dir;
};

/* Used by megaturret_quad_init. */
struct MegaturretQuad {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[0x8];
    /* 0x80 */ long unk_80;
};

/* Used by mine_spawn_held. */
struct MineSpawnHeldVictim {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x37];
    /* 0x68 */ void *unk_68;
};

/* Used by projectile_trail_free. */
struct ProjectileTrailFreePuff {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x6];
    /* 0x0A */ s16 unk_0A;
};

/* Used by projectile_trail_free. */
struct ProjectileTrailFreeRecord {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x6];
    /* 0x0A */ s16 unk_0A;
};

/* Used by rocket_launcher_shot_message. */
struct RocketLauncherShotMessageMsg {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ u32 unk_08;
};

/* Used by sniper_trail_add_point. */
struct SniperTrailAddPointVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s16 counter;
    /* 0x32 */ u8 unk_32[0x8];
    /* 0x3A */ u8 unk_3A;
};

/* Used by sniper_trail_update. */
struct SniperTrailRec {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 angle;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ f32 angle2;
};

/* Used by triple_beam_update. */
struct TripleBeamRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by turret_wreck_smoke. */
struct TurretWreckSmokeRecord {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 unk_94[0x8];
    /* 0x9C */ f32 angle;
};

/* Used by arcing_shot_impact_burst. */
struct ArcingShotImpactBurstPosition {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

/* Used by enemy_group_alert_same_class and machine_gun_enemy_alert_group_l04. */
struct EnemyGroupAlertSameClassVars {
    /* 0x000 */ u8 unk_00[0x2d8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x1c];
    /* 0x2F8 */ s32 unk_2F8;
};

/* Used by eruptor_blast_update. */
struct EruptorBlastList {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ s16 unk_AA;
};

/* Used by flux_scope_update. */
struct FluxScopeSlotOffsets {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* Used by flux_scope_update. */
struct FluxScopeTempS4 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* Used by megabot_should_wake. */
struct MegabotShouldWakeVars {
    /* 0x000 */ u8 unk_00[0x264];
    /* 0x264 */ s32 cuboid_index;
    /* 0x268 */ f32 unk_268;
};

/* Used by mine_fire_message_fill and mine_launcher_update. */
struct MineFireMessageFillVars2 {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ void *player;
    /* 0x30 */ u8 unk_30[0x2c];
    /* 0x5C */ s32 unk_5C;
};

/* Used by miniturret_target_aim. */
struct MiniturretTargetAimItem {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
};

/* Used by mp_dome_blast_update. */
struct MpDomeBlastOwner {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ void *unk_2524;
    /* 0x2528 */ u8 unk_2528[0x1c];
    /* 0x2544 */ s32 unk_2544;
};

/* Used by rift_update. */
struct RiftTbl {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0xc0];
    /* 0xF0 */ f32 angle;
    /* 0xF4 */ f32 angle2;
    /* 0xF8 */ f32 angle3;
};

/* Used by shot_event_replay. */
struct ShotEventReplayRecord3 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* Used by shot_event_replay. */
struct ShotEventReplayRecord4 {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ void *moby;
    /* 0x2D4 */ u8 unk_2D4[0x2a];
    /* 0x2FE */ u8 unk_2FE;
    /* 0x2FF */ u8 unk_2FF;
    /* 0x300 */ u8 unk_300[0x10];
    /* 0x310 */ f32 unk_310;
};

/* Used by shot_event_replay. */
struct ShotEventReplayVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* Used by suck_cannon_reel_in. */
struct SuckCannonReelInChildren {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0xc0];
    /* 0xF0 */ f32 angle;
    /* 0xF4 */ f32 angle2;
    /* 0xF8 */ f32 angle3;
};

/* Used by suck_cannon_reel_in. */
struct SuckCannonReelInDL01 {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x7c];
    /* 0xB2 */ s16 uid;
    /* 0xB4 */ u8 unk_B4[0x2];
    /* 0xB6 */ u16 unk_B6;
    /* 0xB8 */ u8 unk_B8[0x38];
    /* 0xF0 */ f32 angle;
    /* 0xF4 */ f32 angle2;
    /* 0xF8 */ f32 angle3;
};

/* Used by suck_cannon_reel_in. */
struct SuckCannonReelInSlot {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u16 unk_34;
};

/* Used by triple_beam_update. */
struct TripleBeamRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by turret_chain_node_init. */
struct TurretChainNodeRecord2 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x16];
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u8 unk_34[0x34];
    /* 0x68 */ void *control_pvars;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_v4 unk_F0;
};

#endif
