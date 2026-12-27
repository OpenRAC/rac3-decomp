#ifndef PVARS_VIDCOMIC_3_H
#define PVARS_VIDCOMIC_3_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the vidcomic 3 code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by drop_once_object_update_vidcomic_3. */
struct DropOnceObjectVars {
    /* 0x00 */ f32 floor_z;
    /* 0x04 */ f32 fall_speed;
    /* 0x08 */ s32 cuboid;
};

/* Used by func_L34_003B0F90 and vidcomic_gunship_spawner_update. */
struct VidcomicGunshipSpawnerVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 supply;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ s32 spline_index;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 cuboid;
    /* 0x74 */ s32 spawn_timer;
    /* 0x78 */ s32 drop_timer;
};

/* Used by func_L34_003B0F90 and vidcomic_gunship_strafe_init. */
struct VidcomicGunshipStrafeVars {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ u8 unk_148[4];
    /* 0x14C */ f32 angle;
    /* 0x150 */ u8 unk_150[4];
    /* 0x154 */ f32 position_z;
    /* 0x158 */ u8 unk_158[0x14];
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ u8 unk_170[8];
    /* 0x178 */ f32 speed;
};

/* Used by vidcomic_bolt_spawn and vidcomic_launcher_update. */
struct VidcomicBoltVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ f32 speed;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by vidcomic_flame_jet_emit and vidcomic_flame_jet_spawn_particles. */
struct VidcomicFlameJetSpawnParticlesVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_flame_jet_update. */
struct VidcomicFlameJetVars {
    /* 0x00 */ s32 period;
    /* 0x04 */ f32 on_start;
    /* 0x08 */ f32 on_end;
    /* 0x0C */ s32 frames_on;
    /* 0x10 */ s32 strength_frames;
    /* 0x14 */ s32 reach_frames;
    /* 0x18 */ s32 sound;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by vidcomic_flying_bomber_entry_arc, vidcomic_flying_bomber_fly_straight and 3 more. */
struct VidcomicFlyingBomberVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x10];
    /* 0x14 */ u8 damage;
    /* 0x15 */ u8 unk_15[0x2b];
    /* 0x40 */ struct ColourPulse pulse;
    /* 0x50 */ vu0_v4 position;
    /* 0x60 */ s32 flags;
    /* 0x64 */ s32 cuboid_index;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 counter;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 progress;
    /* 0x80 */ s32 shot_interval;
    /* 0x84 */ s32 timer;
    /* 0x88 */ s32 unk_88;
};

/* Used by vidcomic_flying_bomber_weave. */
struct VidcomicFlyingBomberWeaveVars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 unk_5C[0xc];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 unk_6C[0xc];
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 progress;
};

/* Used by vidcomic_gunner_fire, vidcomic_gunner_init and 3 more. */
struct VidcomicGunnerVars {
    /* 0x000 */ u8 unk_00[0x50];
    /* 0x050 */ f32 health;
    /* 0x054 */ u8 unk_54[0xc];
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ u8 unk_64[0x2c];
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ f32 unk_94;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x18];
    /* 0x0BC */ f32 unk_BC;
    /* 0x0C0 */ f32 unk_C0;
    /* 0x0C4 */ u8 unk_C4[0xc3];
    /* 0x187 */ u8 unk_187;
    /* 0x188 */ u8 unk_188[8];
    /* 0x190 */ struct HitReaction reaction;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 unk_258[4];
    /* 0x25C */ s32 timer;
    /* 0x260 */ s32 spline_index;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ s32 starts_hidden;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ u8 unk_274[4];
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ f32 walk_speed;
};

/* Used by vidcomic_gunship_spawner_update, vidcomic_gunship_spin_joints and 3 more. */
struct VidcomicGunshipVars {
    /* 0x000 */ struct SpringJointLayer layer_0;
    /* 0x080 */ struct JointLayer layer_80;
    /* 0x0C0 */ struct JointLayer layer_C0;
    /* 0x100 */ struct JointLayer layer_100;
    /* 0x140 */ s32 level_spline_index;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ f32 pos_x;
    /* 0x14C */ s32 phase;
    /* 0x150 */ u8 offset[4];
    /* 0x154 */ f32 position_z;
    /* 0x158 */ u8 unk_158[4];
    /* 0x15C */ f32 angle;
    /* 0x160 */ f32 angle2;
    /* 0x164 */ u8 vel[4];
    /* 0x168 */ f32 rate;
    /* 0x16C */ f32 target;
    /* 0x170 */ u8 vel2[4];
    /* 0x174 */ u8 vel3[4];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ s32 timer;
    /* 0x184 */ s32 timer_184;
    /* 0x188 */ s32 timer_188;
    /* 0x18C */ s32 sound_slot;
};

/* Used by vidcomic_launcher_update. */
struct VidcomicLauncherVars {
    /* 0x00 */ s32 shots_left2;
    /* 0x04 */ u8 unk_04[0x70];
    /* 0x74 */ s32 timer;
    /* 0x78 */ s32 shots_left;
    /* 0x7C */ s32 burst_index;
    /* 0x80 */ f32 shot_speed;
    /* 0x84 */ s32 unk_84;
};

#endif
