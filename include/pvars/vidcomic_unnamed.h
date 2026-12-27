#ifndef PVARS_VIDCOMIC_UNNAMED_H
#define PVARS_VIDCOMIC_UNNAMED_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the vidcomic unnamed code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by func_L30_00321070. */
struct ClassL30_00321070Vars {
    /* 0x00 */ u8 unk_00[0xf4];
    /* 0xF4 */ f32 unk_F4;
};

/* Used by platform_rider_update_vidcomic_unnamed. */
struct PlatformRiderUpdateVidcomicUnnamedVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x3c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x80];
    /* 0xF0 */ s32 unk_F0;
};

/* Used by vidcomic_beam_spawn. */
struct VidcomicBeamVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ s32 unk_2C;
};

/* Used by vidcomic_beam_walker_damage_point, vidcomic_beam_walker_init and 4 more. */
struct VidcomicBeamWalkerVars {
    /* 0x000 */ u8 unk_00[0x38];
    /* 0x038 */ u8 unk_38;
    /* 0x039 */ u8 unk_39[0xb];
    /* 0x044 */ u8 second;
    /* 0x045 */ u8 unk_45[0x2b];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ f32 unk_84;
    /* 0x088 */ f32 unk_88;
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ f32 unk_94;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ u8 unk_9C[4];
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x84];
    /* 0x130 */ s16 unk_130;
    /* 0x132 */ u8 unk_132[0x2e];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x14];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ vu0_v4 position;
    /* 0x250 */ struct JointLayer layer;
    /* 0x290 */ s32 range;
    /* 0x294 */ u8 unk_294[4];
    /* 0x298 */ s32 facing_positive;
    /* 0x29C */ f32 angle;
    /* 0x2A0 */ void *moby;
    /* 0x2A4 */ u8 unk_2A4[0xc];
    /* 0x2B0 */ vu0_v4 unk_2B0;
    /* 0x2C0 */ vu0_v4 unk_2C0;
};

/* Used by vidcomic_bomber_fall, vidcomic_bomber_snap_to_ground and 2 more. */
struct VidcomicBomberVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0xe];
    /* 0x14 */ u8 damage;
    /* 0x15 */ u8 unk_15[0x2b];
    /* 0x40 */ struct ColourPulse pulse;
    /* 0x50 */ vu0_v4 position;
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 flags;
};

/* Used by vidcomic_bomber_spawn. */
struct VidcomicBomberL30Vars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ u8 unk_70[0xc];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 unk_80[4];
    /* 0x84 */ s32 unk_84;
};

/* Used by vidcomic_crusher_cycle. */
struct VidcomicCrusherCycleVars {
    /* 0x00 */ f32 progress;
    /* 0x04 */ s32 lower_frames;
    /* 0x08 */ s32 raise_frames;
    /* 0x0C */ s32 down_frames;
    /* 0x10 */ s32 up_frames;
    /* 0x14 */ s32 phase_offset;
};

/* Used by vidcomic_crusher_run_state. */
struct VidcomicCrusherRunVars {
    /* 0x00 */ f32 progress;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ f32 travel;
    /* 0x1C */ f32 top_z;
    /* 0x20 */ s32 sound_slot;
};

/* Used by vidcomic_leaping_boss_contact_damage, vidcomic_leaping_boss_fire and 2 more. */
struct VidcomicLeapingBossVars {
    /* 0x00 */ s32 barrier_a;
    /* 0x04 */ s32 barrier_b;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ s32 arena_cuboid;
    /* 0x14 */ f32 near_x;
    /* 0x18 */ f32 far_x;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 invulnerable;
    /* 0x28 */ s32 shot_frames;
    /* 0x2C */ f32 ground_z;
    /* 0x30 */ s32 turning;
    /* 0x34 */ s32 timer;
};

/* Used by vidcomic_leaping_boss_set_camera. */
struct VidcomicLeapingBossSetCameraVars {
    /* 0x00 */ u8 unk_00[0xec];
    /* 0xEC */ f32 unk_EC;
};

/* Used by vidcomic_shooter_face_side, vidcomic_shooter_fire and 3 more. */
struct VidcomicShooterVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 center_x;
    /* 0x034 */ u8 unk_34[0x10];
    /* 0x044 */ s16 unk_44;
    /* 0x046 */ u8 unk_46[0xa];
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ u8 unk_54[0xc];
    /* 0x060 */ f32 center_height;
    /* 0x064 */ u8 unk_64[0x40];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ f32 unk_A8;
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0xd0];
    /* 0x180 */ struct ColourPulse pulse;
    /* 0x190 */ s32 timer;
    /* 0x194 */ s32 stance;
    /* 0x198 */ f32 stance_chance;
};

/* Used by vidcomic_turret_aim_joint, vidcomic_turret_fire and 3 more. */
struct VidcomicTurretVars {
    /* 0x000 */ u8 unk_00[0x50];
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ s16 unk_54;
    /* 0x056 */ u8 unk_56[0xe];
    /* 0x064 */ u8 damage;
    /* 0x065 */ u8 unk_65[0x11b];
    /* 0x180 */ struct ColourPulse pulse;
    /* 0x190 */ u8 unk_190[0x60];
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ u8 unk_1F4[4];
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ u8 unk_1FC[0x14];
    /* 0x210 */ f32 aim_angle;
    /* 0x214 */ s32 state;
    /* 0x218 */ s32 period;
    /* 0x21C */ s32 phase;
    /* 0x220 */ f32 aim_angle2;
    /* 0x224 */ f32 ccw;
    /* 0x228 */ s32 last_shot;
};

/* Used by vidcomic_turret_boss_aim_at, vidcomic_turret_boss_attack_busy and 13 more. */
struct VidcomicTurretBossVars {
    /* 0x000 */ u8 unk_00[0x64];
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ f32 unk_68;
    /* 0x06C */ u8 unk_6C[0x14];
    /* 0x080 */ struct ColourPulse pulse;
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ u8 unk_94[4];
    /* 0x098 */ s32 cuboid_index;
    /* 0x09C */ void *attacks;
    /* 0x0A0 */ u8 unk_A0[8];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ s32 timer_AC;
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ s32 unk_B4;
    /* 0x0B8 */ s32 unk_B8;
    /* 0x0BC */ s32 watched_attack;
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ s32 unk_C4;
    /* 0x0C8 */ s32 unk_C8;
    /* 0x0CC */ s32 state;
    /* 0x0D0 */ s32 timer_D0;
    /* 0x0D4 */ u8 unk_D4[0x10];
    /* 0x0E4 */ s32 unk_E4;
    /* 0x0E8 */ s32 counter;
    /* 0x0EC */ s32 unk_EC;
    /* 0x0F0 */ s32 duration_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 counter2;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 duration_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ s32 duration_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ s32 duration_120;
};

/* Used by vidcomic_turret_boss_aim_direction. */
struct VidcomicTurretBossAimDirectionVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
};

#endif
