#ifndef PVARS_SHARED_EFFECTS_H
#define PVARS_SHARED_EFFECTS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared effects code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by UpdateTimedChildEffects and materialize_mobys_update. */
struct UpdateTimedChildEffectsVars {
    /* 0x00 */ s32 colour;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 scale;
    /* 0x10 */ struct Moby *moby;
    /* 0x14 */ u8 unk_14[0x1c];
    /* 0x30 */ s32 color;
};

/* Used by actor_script_setup, actor_script_update and 15 more. */
struct OrderVars {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ void *unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xa];
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F[1];
    /* 0x40 */ s32 class_id;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ s32 handler_index;
    /* 0x50 */ s32 actor_index;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ u8 unk_5D;
    /* 0x5E */ u8 unk_5E;
    /* 0x5F */ u8 unk_5F;
    /* 0x60 */ s32 timer_60;
    /* 0x64 */ s32 timer_64;
    /* 0x68 */ s32 timer_68;
    /* 0x6C */ s32 timer_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 rate[4];
    /* 0x78 */ u8 unk_78;
    /* 0x79 */ u8 unk_79[1];
    /* 0x7A */ u16 mode_flags;
    /* 0x7C */ s32 timer_7C;
    /* 0x80 */ vu0_v4 position;
};

/* Used by annihilator_missile_draw_callback. */
struct AnnihilatorMissileDrawCallbackVars {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 unk_2C;
};

/* Used by big_blast_draw and big_blast_spawn. */
struct BigBlastVars {
    /* 0x00 */ f32 angle_0;
    /* 0x04 */ f32 angle_4;
    /* 0x08 */ f32 angle_8;
    /* 0x0C */ f32 angle_C;
    /* 0x10 */ f32 angle_10;
    /* 0x14 */ f32 angle_14;
    /* 0x18 */ f32 ground_height;
    /* 0x1C */ s16 core_frames;
    /* 0x1E */ s16 life_frames;
    /* 0x20 */ f32 core_per_frame;
    /* 0x24 */ f32 life_per_frame;
    /* 0x28 */ s16 core_fade_frames;
    /* 0x2A */ s16 glow_fade_frames;
    /* 0x2C */ f32 core_fade_per_frame;
    /* 0x30 */ f32 glow_fade_per_frame;
    /* 0x34 */ s16 flash_frames;
    /* 0x36 */ s16 ray_frames;
    /* 0x38 */ f32 ray_per_frame;
    /* 0x3C */ f32 flash_per_frame;
    /* 0x40 */ s32 warp_frames;
    /* 0x44 */ f32 warp_per_frame;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ s32 detail_level;
};

/* Used by big_blast_update, blast_fog_flash_start and blast_fog_flash_update. */
struct BlastFogFlashVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[2];
    /* 0x1E */ s16 timer_1E;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ f32 camera_distance;
    /* 0x4C */ s32 timer_4C;
    /* 0x50 */ s32 state;
};

/* Used by burst_jet_emitter_spray and burst_jet_emitter_update. */
struct BurstJetEmitterSprayVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 timer2;
};

/* Used by cutscene_trigger_first_scene. */
struct CutsceneTriggerFirstSceneVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 level_list_index;
};

/* Used by debris_add_contact, debris_ball_step and 9 more. */
struct DebrisVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 plane;
    /* 0x20 */ vu0_v4 offset;
    /* 0x30 */ void *points;
    /* 0x34 */ s16 life;
    /* 0x36 */ s16 bangle;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 gravity;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ void *parent;
    /* 0x58 */ u8 vertex_count;
    /* 0x59 */ u8 indices_59;
    /* 0x5A */ u8 indices_5A;
    /* 0x5B */ u8 indices_5B;
    /* 0x5C */ u8 count;
    /* 0x5D */ u8 state;
    /* 0x5E */ u8 sound;
};

/* Used by debris_ball_fly_step. */
struct DebrisBallFlyStepVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x18];
    /* 0x48 */ f32 distance;
};

/* Used by debris_l19_piece_update and func_L19_00345188. */
struct DebrisPiece2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by debris_spawn. */
struct Debris3Vars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 spin_x;
    /* 0x14 */ f32 spin_y;
    /* 0x18 */ s16 life;
    /* 0x1A */ s16 life_start;
    /* 0x1C */ s16 scale;
    /* 0x1E */ s16 gravity;
    /* 0x20 */ u32 smoke_colours_20;
    /* 0x24 */ u32 smoke_colours_24;
    /* 0x28 */ u32 smoke_colours_28;
    /* 0x2C */ u32 smoke_colours_2C;
    /* 0x30 */ s32 smoke_kind;
    /* 0x34 */ s32 bounce;
    /* 0x38 */ s32 additive;
    /* 0x3C */ s16 puff_size;
    /* 0x3E */ s16 puff_growth;
};

/* Used by debris_update. */
struct Debris2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 pitch;
    /* 0x14 */ f32 yaw;
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 duration;
    /* 0x1C */ s16 scale;
    /* 0x1E */ s16 alpha;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ s32 kind;
    /* 0x34 */ s32 collide;
    /* 0x38 */ s32 texture;
    /* 0x3C */ s16 base_size;
    /* 0x3E */ s16 size_growth;
};

/* Used by deployable_10a9_trail_mp and deployable_10a9_update_mp. */
struct Deployable10a9Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 counter;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 sound_slot;
    /* 0x24 */ s32 slot;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ void *ratchet;
    /* 0x30 */ s32 timer;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ vu0_v4 strength;
    /* 0x70 */ u8 velocity;
};

/* Used by explosion_burst_spawn and func_L01_00330C80. */
struct ExplosionBurstVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 scale;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ u8 unk_1E[2];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x14];
    /* 0x40 */ s32 color_40;
    /* 0x44 */ s32 color_44;
    /* 0x48 */ s32 color_48;
    /* 0x4C */ s32 color_4C;
    /* 0x50 */ s32 color_50;
    /* 0x54 */ s32 color_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ s32 color_5C;
    /* 0x60 */ u8 unk_60[0xc];
    /* 0x6C */ f32 damage;
};

/* Used by explosion_effect_update_mp. */
struct ExplosionEffectVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 timer;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ u8 unk_14[2];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[0x14];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[2];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s32 platform;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 unk_3E[0x1a];
    /* 0x58 */ s32 grow_max;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ s32 color;
};

/* Used by explosion_emit_particles. */
struct ExplosionEmitParticlesVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 scale;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
};

/* Used by explosion_flash_draw. */
struct ExplosionFlash2Vars {
    /* 0x00 */ f32 inner;
    /* 0x04 */ f32 outer;
    /* 0x08 */ f32 brightness;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s16 frame;
    /* 0x12 */ s16 duration;
    /* 0x14 */ s16 alpha;
    /* 0x16 */ u8 unk_16[2];
    /* 0x18 */ s16 ring;
    /* 0x1A */ s16 flash;
    /* 0x1C */ u8 unk_1C[2];
    /* 0x1E */ s16 beam;
};

/* Used by explosion_l01_dome_spawn. */
struct ExplosionDomeVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 owner;
    /* 0x14 */ s32 frames;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u16 frames2;
    /* 0x1E */ s16 alpha;
};

/* Used by explosion_l39_flash_draw. */
struct ExplosionFlashVars {
    /* 0x00 */ f32 ang_0;
    /* 0x04 */ f32 ang_4;
    /* 0x08 */ f32 ang_8;
    /* 0x0C */ f32 ang_C;
    /* 0x10 */ f32 ang_10;
    /* 0x14 */ f32 ang_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 timer;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
};

/* Used by explosion_update. */
struct Explosion2Vars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 timer;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ u8 unk_14[2];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[0x14];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[2];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s32 platform;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 unk_3E[0x1a];
    /* 0x58 */ s32 grow_max;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ s32 color;
};

/* Used by flux_shot_spawn and flux_trail_tube_add. */
struct FluxShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 life;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 slot;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by flux_trail_ribbon_draw and flux_trail_tube_update. */
struct FluxTrailVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ s16 trail_index;
    /* 0x1A */ s16 slot;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ f32 unk_24;
};

/* Used by func_L13_0033A4A8. */
struct ClassL13_0033a4a8Vars {
    /* 0x00 */ f32 last_points;
    /* 0x04 */ s16 flash_frames;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ s32 color;
    /* 0x0C */ s32 sound_slot;
    /* 0x10 */ f32 zap_cooldown;
    /* 0x14 */ s32 bolt_cooldown;
};

/* Used by fx_ring_spawn and fx_ring_update. */
struct FxRingVars {
    /* 0x00 */ f32 grow;
    /* 0x04 */ u8 fade;
};

/* Used by glow_draw. */
struct Glow2Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ f32 angle;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x23];
    /* 0x43 */ u8 unk_43;
};

/* Used by glow_shot_draw, glow_shot_explode and 2 more. */
struct GlowShotVars {
    /* 0x00 */ vu0_v4 velocity_copy;
    /* 0x10 */ f32 angle;
    /* 0x14 */ s32 age;
    /* 0x18 */ s32 light_slot;
    /* 0x1C */ s32 owner;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ f32 damage;
    /* 0x28 */ s32 damage_flags;
    /* 0x2C */ s32 lifetime;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 gravity;
    /* 0x38 */ s32 coll_mask;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ vu0_v4 hist;
};

/* Used by glow_sparkle_set, glow_update and 3 more. */
struct OrbTrailVars {
    /* 0x00 */ f32 pulse_offset;
    /* 0x04 */ f32 pulse_phase;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 slot[0x10];
    /* 0x40 */ s16 timer;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ void *target;
};

/* Used by glow_strand_update and glow_strands_init. */
struct GlowVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by glow_strands_draw. */
struct GlowStrandsVars {
    /* 0x00 */ s32 index;
    /* 0x04 */ f32 scale;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 stamp;
};

/* Used by infecto_bomb_update. */
struct InfectoBombVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ s32 parent;
    /* 0x34 */ s32 unk_34;
};

/* Used by infecto_burst_spawn_us. */
struct InfectoBurst2Vars {
    /* 0x00 */ vu0_v4 copied;
    /* 0x10 */ s32 duration;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by infecto_burst_start_fx and infecto_burst_update. */
struct InfectoBurstVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 timer;
};

/* Used by infecto_small_blob_spawn and infecto_small_blob_update. */
struct InfectoSmallBlobVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ void *owner;
    /* 0x34 */ s32 curve;
};

/* Used by jagged_curve_draw. */
struct JaggedCurveVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by lightning_arc_draw. */
struct LightningArcVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ s32 target_moby;
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ f32 progress;
};

/* Used by lightning_bolt_bent_update and lightning_bolt_strands_update. */
struct LightningBoltVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by materialize_effect_spawn. */
struct MaterializeEffectVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ void *mobys;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 colors;
};

/* Used by materialize_fx_emit_sparkles. */
struct MaterializeFxEmitSparklesVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ void *unk_1C;
};

/* Used by mounted_turret_update, turret_damage_update and 2 more. */
struct TurretVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 health;
    /* 0x036 */ u8 unk_36[0xA];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 velocity;
    /* 0x045 */ u8 unk_45[0x2B];
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ u8 unk_74[0xA];
    /* 0x07E */ u8 unk_7E;
    /* 0x07F */ u8 unk_7F;
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81;
    /* 0x082 */ u8 unk_82;
    /* 0x083 */ u8 unk_83[1];
    /* 0x084 */ u8 unk_84[4];
    /* 0x088 */ f32 angle;
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ u8 unk_90[4];
    /* 0x094 */ s32 unk_94;
    /* 0x098 */ s32 timer_98;
    /* 0x09C */ u8 unk_9C[4];
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[8];
    /* 0x0AC */ s32 timer_AC;
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ u8 unk_B4[4];
    /* 0x0B8 */ f32 position_z;
    /* 0x0BC */ s32 turn_sound;
    /* 0x0C0 */ f32 rate_C0;
    /* 0x0C4 */ f32 rate_C4;
    /* 0x0C8 */ s32 unk_C8;
    /* 0x0CC */ s32 count;
    /* 0x0D0 */ s32 moby_index;
    /* 0x0D4 */ struct Moby *gunner;
    /* 0x0D8 */ f32 slew_D8;
    /* 0x0DC */ f32 slew_DC;
    /* 0x0E0 */ s32 timer_E0;
    /* 0x0E4 */ u8 unk_E4[0xc];
    /* 0x0F0 */ struct SpringJointLayer layer_F0;
    /* 0x170 */ struct SpringJointLayer layer_170;
    /* 0x1F0 */ struct HitReaction reaction;
};

/* Used by muzzle_l39_flash_draw and muzzle_l39_flash_fire_data_reply. */
struct MuzzleFlashVars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u8 unk_50[0xc];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[4];
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ u8 unk_66[0xa];
    /* 0x70 */ void *linked_moby;
};

/* Used by n90_muzzle_flames_spawn and n90_update. */
struct N90Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 muzzle_right;
    /* 0x30 */ vu0_v4 aim;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s16 unk_58;
    /* 0x5A */ s16 unk_5A;
    /* 0x5C */ f32 angle;
};

/* Used by nanotech_heal_glow_draw, nanotech_orbit_spin and 3 more. */
struct Nanotech2Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 in_flight;
    /* 0x0C */ void *hit;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *unk_34;
    /* 0x38 */ void *unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 flag;
    /* 0x48 */ u8 unk_48[0x18];
    /* 0x60 */ u8 pin_position[8];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ u8 unk_70[1];
};

/* Used by nanotech_l01_orb_position. */
struct NanotechOrbPositionVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by quantum_whip_wave_update. */
struct QuantumWhipWaveVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 time;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 attachment;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ s32 sound;
};

/* Used by rail_group_init and rail_group_move_members. */
struct RailGroupVars {
    /* 0x00 */ s32 map_path_index;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 zone[4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 speed;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ void *spline;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s16 loop;
    /* 0x82 */ s16 unk_82;
    /* 0x84 */ u8 unk_84[2];
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ f32 scale;
    /* 0x8C */ f32 bob_amplitude;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x10];
    /* 0xAC */ s16 timer;
    /* 0xAE */ s16 unk_AE;
    /* 0xB0 */ vu0_v4 unk_B0;
};

/* Used by rail_group_member_glows. */
struct RailGroupMemberGlowsVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 offset_30;
    /* 0x40 */ vu0_v4 offset_40;
    /* 0x50 */ vu0_v4 offset_50;
    /* 0x60 */ vu0_v4 offset_60;
    /* 0x70 */ u8 unk_70[0x14];
    /* 0x84 */ s16 timer;
    /* 0x86 */ u8 unk_86[2];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[0x10];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 camera_pull_A0;
    /* 0xA4 */ s32 camera_pull_A4;
};

/* Used by rift_flight_trail and rift_update. */
struct RiftVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 timer;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[8];
    /* 0x44 */ f32 cross_scale;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ f32 rotation;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ void *target;
    /* 0x58 */ u8 unk_58[0xc];
    /* 0x64 */ s32 sound;
    /* 0x68 */ f32 scale;
    /* 0x6C */ s32 entry;
    /* 0x70 */ u8 unk_70[0x10];
    /* 0x80 */ f32 intensity;
    /* 0x84 */ u8 unk_84[8];
    /* 0x8C */ void *effect;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ s32 unk_94;
};

/* Used by shield_charger_fire. */
struct ShieldChargerFireVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by shield_draw, shield_shell_draw and 2 more. */
struct ShieldVars {
    /* 0x00 */ f32 last_points;
    /* 0x04 */ s16 flash_frames;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ s32 color;
    /* 0x0C */ s32 sound_slot;
    /* 0x10 */ f32 zap_cooldown;
    /* 0x14 */ s32 bolt_cooldown;
    /* 0x18 */ u8 unk_18[0x18];
    /* 0x30 */ vu0_v4 center;
    /* 0x40 */ f32 scroll;
};

/* Used by tracer_impact_debris and tracer_shot_update. */
struct TracerVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ f32 length;
    /* 0x24 */ s32 timer;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 damage;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ void *unk_3C;
};

/* Used by trail_effect_spawn. */
struct TrailEffectVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ void *parent_moby_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ void *parent_moby_48;
    /* 0x4C */ u8 unk_4C[8];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 unk_5C;
};

/* Used by turret_chain_node_apply_settings. */
struct TurretChainNodeApplySettingsVars {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 unk_94[4];
    /* 0x98 */ s32 unk_98;
};

/* Used by turret_chain_node_destroy. */
struct TurretChainNodeDestroyVars {
    /* 0x00 */ u8 unk_00[0x9c];
    /* 0x9C */ s32 moby;
    /* 0xA0 */ s32 moby2;
    /* 0xA4 */ s32 sound_slot;
};

/* Used by weapon_upgrade_fx_glow_spawn, weapon_upgrade_fx_glows_update and 3 more. */
struct WeaponUpgradeFxVars {
    /* 0x00 */ s32 timer2;
    /* 0x04 */ s32 timer;
    /* 0x08 */ void *moby;
    /* 0x0C */ void *moby2;
    /* 0x10 */ s32 slot;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ void *moby3;
};

/* Used by zapper_glow_draw. */
struct ZapperGlowVars {
    /* 0x000 */ u8 unk_00[0x328];
    /* 0x328 */ s32 color;
    /* 0x32C */ u8 phase[1];
};

#endif
