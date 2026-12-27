#ifndef PVARS_SHARED_WEAPONS_H
#define PVARS_SHARED_WEAPONS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared weapons code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by ammo_pad_draw. */
struct AmmoPadVars {
    /* 0x00 */ f32 unk_00;
};

/* Used by annihilator_fire and annihilator_update. */
struct AnnihilatorVars {
    /* 0x00 */ f32 timer;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ f32 spin;
    /* 0x10 */ void *target;
    /* 0x14 */ s32 lose_wait;
    /* 0x18 */ f32 radius;
    /* 0x1C */ s16 light;
    /* 0x1E */ s16 flash;
    /* 0x20 */ void *last;
    /* 0x24 */ s32 lock_wait;
    /* 0x28 */ s32 aiming;
    /* 0x2C */ s32 rumble;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by arcing_shot_draw. */
struct ArcingShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 scroll;
    /* 0x18 */ f32 distance;
};

/* Used by arcing_shot_update. */
struct ArcingShot2Vars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ s32 unk_1C;
};

/* Used by area_switch_update, switch_group_apply and switch_target_apply. */
struct SwitchVars {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s8 unk_78;
    /* 0x79 */ s8 unk_79;
    /* 0x7A */ s8 unk_7A;
    /* 0x7B */ s8 unk_7B;
    /* 0x7C */ s8 unk_7C;
};

/* Used by auto_turret_spawn. */
struct AutoTurretVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ u8 unk_30[0x1C];
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ u8 unk_4E[0x2];
    /* 0x50 */ s32 search_arg;
    /* 0x54 */ f32 search_range;
    /* 0x58 */ s32 attack_arg;
    /* 0x5C */ f32 attack_range;
    /* 0x60 */ u8 unk_60[4];
    /* 0x64 */ f32 rotation_z;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 shot_value;
};

/* Used by battledrone_has_clear_shot. */
struct BattledroneHasClearShotVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ vu0_v4 target_pos;
    /* 0x230 */ s32 unk_230;
};

/* Used by beam_effect_draw. */
struct BeamEffectVars {
    /* 0x00 */ s32 colour0;
    /* 0x04 */ s32 colour1;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 width0;
    /* 0x14 */ f32 width1;
    /* 0x18 */ f32 overlap;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ u8 alpha0;
    /* 0x29 */ u8 alpha1;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
};

/* Used by beam_l01_effect_draw, beam_l30_effect_update and jittery_beam_update. */
struct BeamEffect2Vars {
    /* 0x00 */ s32 ticks;
    /* 0x04 */ f32 rate;
    /* 0x08 */ f32 scroll;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 scale_10;
    /* 0x14 */ f32 scale_14;
    /* 0x18 */ f32 scale_18;
    /* 0x1C */ f32 scale_1C;
    /* 0x20 */ void *colors_20;
    /* 0x24 */ u32 colors_24;
    /* 0x28 */ u32 colors_28;
    /* 0x2C */ s32 colors_2C;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ u32 endcolor;
};

/* Used by beam_ribbon_draw. */
struct BeamRibbonVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x14];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0x40];
    /* 0x80 */ s32 texture_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 unk_88[0x14];
    /* 0x9C */ s32 texture_9C;
    /* 0xA0 */ u8 unk_A0[0xc];
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 unk_B4[0x18];
    /* 0xCC */ f32 unk_CC;
    /* 0xD0 */ f32 unk_D0;
};

/* Used by blade_disc_spawn. */
struct BladeDiscVars {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 flat_velocity[8];
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ u8 unk_1C[0x154];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ void *owner;
    /* 0x178 */ f32 damage;
    /* 0x17C */ s32 damage_flags;
    /* 0x180 */ f32 angle;
    /* 0x184 */ s32 target;
    /* 0x188 */ s16 unk_188;
    /* 0x18A */ s16 split_count;
    /* 0x18C */ u8 unk_18C[0x114];
    /* 0x2A0 */ f32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ f32 unk_2AC;
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ u8 unk_2C0[4];
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 unk_2C8[8];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 level;
    /* 0x2D8 */ s32 curve;
    /* 0x2DC */ s32 skip_moby;
};

/* Used by bomb_arc_preview_draw_mp. */
struct BombArcPreviewVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 normal[0x24];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ void *ratchet;
};

/* Used by bomb_spawn_mp. */
struct Bomb2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 spin_x;
    /* 0x14 */ f32 spin_y;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x24];
    /* 0x40 */ s32 launcher;
    /* 0x44 */ s32 gravity;
    /* 0x48 */ s32 shot_id;
    /* 0x4C */ s32 thrower_moby;
    /* 0x50 */ s32 ratchet;
};

/* Used by bouncer_canister_burst, bouncer_canister_spawn and bouncer_canister_update. */
struct BouncerCanisterVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 counter;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 heavy;
    /* 0x30 */ s32 curve;
};

/* Used by bouncer_update. */
struct BouncerVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 out_direction[0x10];
    /* 0x20 */ f32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by breakable_parts_update. */
struct BreakablePartsVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ struct HitReaction reaction;
};

/* Used by corkscrew_shot_update_mp. */
struct CorkscrewShot2Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ void *owner;
    /* 0x34 */ s32 timer;
    /* 0x38 */ f32 length;
    /* 0x3C */ s32 target_3C;
    /* 0x40 */ s32 target_40;
    /* 0x44 */ f32 dist;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 puff_count;
    /* 0x60 */ s32 unk_60;
};

/* Used by dread_blast_ball_draw, dread_blast_column_draw and 3 more. */
struct DreadBlastVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 slot;
};

/* Used by dread_flame_particles_update. */
struct DreadFlameParticlesVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
};

/* Used by drone_shot_spawn. */
struct DroneShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 target;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 owner;
    /* 0x2C */ s32 kind;
};

/* Used by ember_shot_trail_emit. */
struct EmberShotTrailEmitVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[1];
};

/* Used by energy_shot_draw. */
struct EnergyShotVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 angle;
};

/* Used by eruptor_blast_spawn and eruptor_blast_update. */
struct EruptorBlastVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 timer;
    /* 0x28 */ f32 scale;
    /* 0x2C */ s32 damage_timer;
    /* 0x30 */ s32 alpha;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 rumble;
    /* 0x3C */ s32 intro_timer;
};

/* Used by eruptor_draw_gather and eruptor_draw_grow. */
struct EruptorVars {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ f32 scale;
    /* 0x2C */ s32 damage_timer;
};

/* Used by eruptor_ring_narrow and eruptor_ring_wide. */
struct EruptorRingVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
};

/* Used by fireball_projectile_update. */
struct FireballProjectileVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 sound;
};

/* Used by flux_scope_update. */
struct FluxScopeVars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 timer_2;
    /* 0x04 */ f32 timer_4;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 timer_14;
    /* 0x18 */ s32 slot;
    /* 0x1C */ s32 rumble;
    /* 0x20 */ void *cursor;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ u16 lock_frames;
    /* 0x2C */ void *target;
    /* 0x30 */ s32 unk_30;
};

/* Used by flux_shot_hit, flux_shot_landing and 2 more. */
struct FluxShot2Vars {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ s16 trail;
    /* 0x1A */ s16 slot;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s16 points;
    /* 0x22 */ u8 unk_22[6];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by flux_trail_step. */
struct FluxTrailStepVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s16 trail;
    /* 0x1A */ s16 slot;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s16 count;
    /* 0x22 */ u8 unk_22[1];
};

/* Used by func_L01_003619C8, suck_cannon_reel_in and suck_cannon_update. */
struct SuckCannonReelVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 sound_slot;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ vu0_v4 muzzle;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[0x10];
    /* 0x34 */ s32 fire_cooldown;
    /* 0x38 */ u8 phase[8];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ s32 slot;
    /* 0x54 */ s32 model_data;
    /* 0x58 */ f32 reticle_angle;
};

/* Used by galactic_ranger_shot_draw, galactic_ranger_shot_draw_beam and
   galactic_ranger_shot_update. */
struct GalacticRangerShotVars {
    /* 0x00 */ vu0_v4 pvar;
    /* 0x10 */ vu0_v4 previous_head;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 damage;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 color;
    /* 0x50 */ s32 rgb;
    /* 0x54 */ f32 width;
};

/* Used by galactic_ranger_shot_spawn. */
struct GalacticRangerShot2Vars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 damage;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 outer_color;
    /* 0x48 */ s32 inner_color;
    /* 0x4C */ s32 explosion_color;
    /* 0x50 */ s32 particle_color;
    /* 0x54 */ f32 width;
};

/* Used by gatling_turret_take_hit. */
struct GatlingTurretTakeHitVars {
    /* 0x000 */ u8 unk_00[0x70];
    /* 0x070 */ struct ColourPulse pulse;
    /* 0x080 */ u8 unk_80[0x1b0];
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ u8 unk_234[0x48];
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ u8 unk_280[0x20];
    /* 0x2A0 */ s32 unk_2A0;
};

/* Used by held_10a5_update_mp and projectile_path_trace. */
struct ProjectilePathTraceVars {
    /* 0x00 */ vu0_v4 normal;
    /* 0x10 */ vu0_v4 ignore_moby;
    /* 0x20 */ u8 velocity2[0x10];
    /* 0x30 */ vu0_v4 velocity;
    /* 0x40 */ s32 timer;
    /* 0x44 */ s32 found;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ void *player;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 unk_58;
};

/* Used by holo_pulse_update. */
struct HoloPulseVars {
    /* 0x00 */ vu0_v4 previous_pos_0;
    /* 0x10 */ vu0_v4 previous_pos_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 damage;
};

/* Used by homing_l39_projectile_spawn. */
struct HomingProjectile2Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ s32 owner;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 speed;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 damage;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
};

/* Used by homing_rocket_explode, homing_rocket_explosion_update and 4 more. */
struct HomingRocketVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 goal;
    /* 0x20 */ f32 damage;
    /* 0x24 */ s32 timer_24;
    /* 0x28 */ s32 target;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 timer_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s32 sound;
};

/* Used by homing_rocket_flash_draw. */
struct HomingRocketFlashVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 size;
};

/* Used by infector_v5_marker_draw. */
struct InfectorV5MarkerVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 direction[0x14];
    /* 0x24 */ s32 unk_24;
};

/* Used by jagged_beam_build_strips, jagged_beam_reset_points and jagged_beam_update. */
struct JaggedBeamVars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 light;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
};

/* Used by laser_bolt_draw, laser_bolt_spawn and laser_bolt_update. */
struct LaserBoltVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 hit_point;
    /* 0x20 */ f32 len;
    /* 0x24 */ s32 frames_left;
    /* 0x28 */ f32 alpha_per_frame;
    /* 0x2C */ f32 scroll;
    /* 0x30 */ s32 has_hit;
    /* 0x34 */ f32 damage;
    /* 0x38 */ s32 color_count;
    /* 0x3C */ s32 colors;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 damage_flags;
};

/* Used by laser_emitter_beam, laser_emitter_draw and 5 more. */
struct LaserEmitterVars {
    /* 0x000 */ s32 pvars_ptr;
    /* 0x004 */ s32 relay;
    /* 0x008 */ s32 receiver_8;
    /* 0x00C */ f32 progress;
    /* 0x010 */ u8 unk_10[4];
    /* 0x014 */ s32 timer;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ s32 timer2;
    /* 0x020 */ s32 cuboid_index;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 cuboid_index2;
    /* 0x02C */ u8 unk_2C[4];
    /* 0x030 */ void *receiver_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ u8 unk_38[8];
    /* 0x040 */ vu0_v4 handle;
    /* 0x050 */ vu0_v4 items;
    /* 0x060 */ vu0_v4 position;
    /* 0x070 */ u8 unk_70[0x10];
    /* 0x080 */ u8 unk_80[0x20];
    /* 0x0A0 */ s32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xc];
    /* 0x0B0 */ u8 unk_B0[0x30];
    /* 0x0E0 */ u8 unk_E0[0x30];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ u8 unk_114[0xc];
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ u8 unk_124[0x2c];
    /* 0x150 */ vu0_v4 side;
};

/* Used by laser_receiver_body_spawn, laser_receiver_body_update and 6 more. */
struct LaserReceiver2Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 mount_a;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ u8 joint_mod[1];
};

/* Used by laser_receiver_mount_init_strut, laser_receiver_mount_spawn and 2 more. */
struct LaserReceiver3Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 angle[4];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 joint_mod[0x40];
    /* 0x50 */ struct JointLayer layer;
    /* 0x90 */ vu0_v4 unk_90;
    /* 0xA0 */ s32 unk_A0;
};

/* Used by laser_receiver_mount_stretch_strut, laser_receiver_mount_update and 2 more. */
struct LaserReceiverVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 angle[4];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 joint_mod[0x60];
    /* 0x70 */ vu0_v4 unk_70;
    /* 0x80 */ u8 unk_80[8];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ vu0_v4 position;
    /* 0xA0 */ s32 unk_A0;
};

/* Used by machine_gun_enemy_die, machine_gun_enemy_init and 4 more. */
struct MachineGunEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ f32 unk_84;
    /* 0x088 */ f32 unk_88;
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ u8 unk_90[0xc];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x64];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[4];
    /* 0x124 */ f32 goal_124;
    /* 0x128 */ u8 unk_128[0x38];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 goal_220;
    /* 0x230 */ u8 unk_230[4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ u8 unk_240[0x20];
    /* 0x260 */ u8 unk_260[0x80];
    /* 0x2E0 */ s32 zone_2E0;
    /* 0x2E4 */ f32 position_2E4;
    /* 0x2E8 */ s32 zone_2E8;
    /* 0x2EC */ f32 position_2EC;
    /* 0x2F0 */ s32 timer_2F0;
    /* 0x2F4 */ u8 unk_2F4[2];
    /* 0x2F6 */ s16 timer_2F6;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ struct SpringJointLayer layer_300;
    /* 0x380 */ struct SpringJointLayer layer_380;
    /* 0x400 */ u8 unk_400[4];
    /* 0x404 */ f32 unk_404;
    /* 0x408 */ s32 unk_408;
    /* 0x40C */ f32 param_b;
    /* 0x410 */ vu0_v4 goal_410;
    /* 0x420 */ s32 sound_slot;
    /* 0x424 */ s32 unk_424;
    /* 0x428 */ s16 holds_position;
    /* 0x42A */ s16 unk_42A;
    /* 0x42C */ f32 unk_42C;
};

/* Used by machine_gun_enemy_fire. */
struct MachineGunEnemyFireVars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 param_a;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ f32 unk_44;
};

/* Used by machine_gun_turret_aim. */
struct MachineGunTurretAimVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 target_pos;
    /* 0x140 */ void *unk_140;
    /* 0x144 */ u8 unk_144[8];
    /* 0x14C */ s16 unk_14C;
    /* 0x14E */ u8 unk_14E[0x52];
    /* 0x1A0 */ struct SpringJointLayer layer;
};

/* Used by megabot_turret_aim and megabot_turret_center. */
struct MegabotTurretVars {
    /* 0x000 */ u8 unk_00[0x260];
    /* 0x260 */ void *moby;
    /* 0x264 */ u8 unk_264[0xf8];
    /* 0x35C */ s32 ticks_left;
    /* 0x360 */ u8 unk_360[0x10];
    /* 0x370 */ f32 unk_370;
    /* 0x374 */ f32 goal;
    /* 0x378 */ u8 unk_378[0x14];
    /* 0x38C */ s32 unk_38C;
    /* 0x390 */ u8 unk_390[0x10];
    /* 0x3A0 */ struct SpringJointLayer layer_3A0;
    /* 0x420 */ struct SpringJointLayer layer_420;
};

/* Used by megaturret_muzzle_draw. */
struct MegaturretMuzzleVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by mine_aim_marker_draw. */
struct MineAimMarkerVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 pos[0x10];
    /* 0x20 */ u8 normal[0x16];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ u8 unk_38[0x44];
    /* 0x7C */ u16 player_index;
};

/* Used by mine_event_apply and start. */
struct MineEventApplyVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 state;
    /* 0x4C */ u8 unk_4C[6];
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ void *target;
    /* 0x58 */ s32 timer;
    /* 0x5C */ s32 unk_5C;
};

/* Used by mine_find_surface. */
struct MineFindSurfaceVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 gravity;
};

/* Used by mine_fire_message_fill. */
struct MineFireMessageFillVars {
    /* 0x00 */ u8 unk_00[0x5c];
    /* 0x5C */ s32 oldest_tick;
    /* 0x60 */ u8 unk_60[0x1c];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ s16 unk_7E;
};

/* Used by mine_fire_message_fill. */
struct MineFireMessageFill2Vars {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ void *player;
};

/* Used by mine_flatten_velocity and mine_offset_up. */
struct Mine2Vars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[6];
    /* 0x36 */ s16 unk_36;
};

/* Used by mine_height_of_point. */
struct MineHeightOfPointVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by mine_launcher_update_mp. */
struct MineLauncherVars {
    /* 0x00 */ vu0_v4 origin;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ struct Moby *unk_20;
    /* 0x24 */ s16 timer;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ void *player;
};

/* Used by mine_spawn_held and mine_spawn_lobbed. */
struct MineVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 normal[0x26];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x11];
    /* 0x51 */ u8 unk_51;
    /* 0x52 */ u8 unk_52[0xa];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 start_tick;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ u16 player_index;
};

/* Used by mine_throw. */
struct MineThrowVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ u8 unk_38[0x44];
    /* 0x7C */ u16 mp_player_object_index;
};

/* Used by miniturret_marker_draw. */
struct MiniturretMarkerVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 landing_found;
    /* 0x28 */ s32 can_place;
    /* 0x2C */ s32 surface;
};

/* Used by miniturret_turret_fire. */
struct MiniturretTurretFireVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[8];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 unk_60[4];
    /* 0x64 */ u16 timer;
    /* 0x66 */ u16 counter;
    /* 0x68 */ struct Moby *unk_68;
};

/* Used by miniturret_target_aim. */
struct MiniturretTargetAimVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xaa];
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by miniturret_update. */
struct Miniturret2Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
};

/* Used by mp_blast_dome_inner_draw and mp_blast_dome_outer_draw. */
struct MpBlastDomeVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ s32 unk_24;
};

/* Used by mp_blast_draw. */
struct MpBlastVars {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 slot;
};

/* Used by mp_blast_effects. */
struct MpBlastEffectsVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ void *owner;
};

/* Used by mp_dome_blast_effects, mp_dome_blast_spawn and mp_dome_blast_update. */
struct MpDomeBlastVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 timer;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 timer2;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 slot;
    /* 0x2C */ s32 damage_value;
    /* 0x30 */ void *owner;
};

/* Used by mp_laser_bolt_update. */
struct MpLaserBoltVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 origin;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 timer;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 damage;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ s32 player;
    /* 0x44 */ s32 skip_source;
};

/* Used by mp_trail_projectile_update. */
struct MpTrailProjectileVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ void *owner;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[0x40];
    /* 0x60 */ s32 unk_60;
};

/* Used by mp_twin_barrel_gun_update and mp_twin_gun_muzzle_flash. */
struct MpTwinVars {
    /* 0x00 */ vu0_v4 origin_0;
    /* 0x10 */ vu0_v4 origin_10;
    /* 0x20 */ vu0_v4 direction;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ vu0_v4 target_pos;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ s32 sound;
    /* 0x58 */ void *player;
    /* 0x5C */ u32 target_id;
    /* 0x60 */ u8 unk_60[4];
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ s16 unk_66;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s32 counter;
    /* 0x70 */ void *target;
};

/* Used by nitro_blast_spawn. */
struct NitroBlastVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 frames_left;
    /* 0x18 */ f32 push;
    /* 0x1C */ s32 blast_frames;
    /* 0x20 */ s32 dome_alpha;
    /* 0x24 */ f32 radius;
    /* 0x28 */ void *owner;
    /* 0x2C */ u8 unk_2C[8];
    /* 0x34 */ s32 implosion_progress;
    /* 0x38 */ s32 unk_38;
};

/* Used by nitro_charge_update. */
struct NitroChargeVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ vu0_v4 surface_normal;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 curve_slot;
    /* 0x48 */ s32 timer;
    /* 0x4C */ s32 fuse;
    /* 0x50 */ s32 eruptor;
    /* 0x54 */ s32 owner;
    /* 0x58 */ s32 unk_58;
};

/* Used by player_shot_find. */
struct PlayerShotFindVars {
    /* 0x00 */ u8 unk_00[0x7e];
    /* 0x7E */ s16 unk_7E;
};

/* Used by projectile_1c33_collide, projectile_1c33_spawn and projectile_1c33_update. */
struct Projectile1c33Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 damage;
    /* 0x30 */ struct Moby *owner;
    /* 0x34 */ void *target;
};

/* Used by projectile_1c33_draw. */
struct Projectile1c332Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x14];
    /* 0x24 */ f32 scroll;
    /* 0x28 */ f32 unk_28;
};

/* Used by projectile_ember_trail. */
struct ProjectileEmberTrailVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ void *player;
};

/* Used by projectile_glow_draw and projectile_streak_draw. */
struct ProjectileVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 angle;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
};

/* Used by projectile_spark_trail. */
struct ProjectileSparkTrailVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ void *player;
};

/* Used by projectile_spawn_trail_impact. */
struct ProjectileSpawnTrailImpactVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x28];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ void *parent;
    /* 0x40 */ f32 damage;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 child;
};

/* Used by projectile_update_trail_impact. */
struct ProjectileUpdateTrailImpactVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ u8 unk_10[0x28];
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ void *owner;
    /* 0x40 */ f32 damage;
};

/* Used by radius, rocket_launcher_fire_fx_mp and 2 more. */
struct RocketLauncherVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 timer_10;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s32 timer_24;
    /* 0x28 */ f32 scale;
    /* 0x2C */ s16 slot;
    /* 0x2E */ s16 timer_2E;
    /* 0x30 */ void *target;
    /* 0x34 */ s32 timer_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ void *ratchet;
    /* 0x44 */ f32 lock_strength;
    /* 0x48 */ s32 unk_48;
};

/* Used by rift_update. */
struct Rift2Vars {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ s32 unk_12C;
};

/* Used by shock_blaster_ray_ribbon. */
struct ShockBlasterRayRibbonVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by shock_blaster_ray_update. */
struct ShockBlasterRayVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 velocity;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ u8 unk_38[0x18];
    /* 0x50 */ vu0_v4 pos;
    /* 0x60 */ f32 unk_60;
};

/* Used by shock_blaster_shot_draw. */
struct ShockBlasterShotVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s16 count;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 angle0_c;
    /* 0x10 */ vu0_v4 muzzle_pos;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 angle;
    /* 0x2C */ f32 angle2;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[0xc];
    /* 0x54 */ s32 unk_54;
};

/* Used by shock_cannon_flash_draw. */
struct ShockCannonFlashVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by shock_cannon_ray_draw. */
struct ShockCannonRay2Vars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by shock_cannon_ray_update. */
struct ShockCannonRayVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 velocity;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ u8 unk_38[0x18];
    /* 0x50 */ vu0_v4 pos;
    /* 0x60 */ f32 unk_60;
};

/* Used by small_missile_glow_draw. */
struct SmallMissileGlowVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x54];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 unk_68[0x19];
    /* 0x81 */ u8 unk_81;
};

/* Used by small_missile_spawn. */
struct SmallMissileVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x40];
    /* 0x50 */ void *target;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 wander_a;
    /* 0x5C */ f32 wander_b;
    /* 0x60 */ f32 speed;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ f32 max_speed;
    /* 0x6C */ u8 unk_6C[2];
    /* 0x6E */ s16 light;
    /* 0x70 */ f32 acceleration;
    /* 0x74 */ f32 damage;
    /* 0x78 */ u8 rgba_78;
    /* 0x79 */ u8 rgba_79;
    /* 0x7A */ u8 rgba_7A;
    /* 0x7B */ u8 rgba_7B;
    /* 0x7C */ u8 search;
    /* 0x7D */ u8 unk_7D[1];
    /* 0x7E */ u16 flags;
    /* 0x80 */ u8 weave;
    /* 0x81 */ u8 hit_as_owner;
    /* 0x82 */ u8 unk_82[2];
    /* 0x84 */ f32 weave_phase;
    /* 0x88 */ f32 weave_rate;
};

/* Used by sniper_beam_draw_mp and sniper_beam_init_mp. */
struct SniperBeamVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x2a];
    /* 0x3A */ u8 unk_3A;
};

/* Used by sniper_beam_update_mp, sniper_shot_collide_mp and 5 more. */
struct SniperVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ s16 count;
    /* 0x32 */ u8 unk_32[6];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 slot;
    /* 0x3B */ u8 unk_3B;
    /* 0x3C */ void *ratchet;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ u8 unk_42[6];
    /* 0x48 */ f32 scroll;
    /* 0x4C */ void *target;
    /* 0x50 */ f32 unk_50;
};

/* Used by sniper_trail_draw_mp. */
struct SniperTrailVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[2];
    /* 0x3A */ u8 unk_3A;
    /* 0x3B */ u8 unk_3B;
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ u8 unk_40[0x8];
    /* 0x48 */ f32 unk_48;
};

/* Used by spawn_lobbed_projectile. */
struct SpawnLobbedProjectileVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 damage;
};

/* Used by suck_cannon_reel_in. */
struct SuckCannonReel2Vars {
    /* 0x000 */ u8 unk_00[0xd0];
    /* 0x0D0 */ struct Moby *unk_D0;
    /* 0x0D4 */ u8 unk_D4[0x58];
    /* 0x12C */ s32 unk_12C;
};

/* Used by switch_target_apply. */
struct SwitchTargetApplyVars {
    /* 0x000 */ u8 unk_00[0x3ec];
    /* 0x3EC */ struct Moby *target;
};

/* Used by thrower_projectile_trail_draw. */
struct ThrowerProjectileTrailVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by tracer_shot_draw. */
struct TracerShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 scroll;
    /* 0x30 */ s32 unk_30;
};

/* Used by triple_beam_update. */
struct TripleBeamVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ void *unk_230;
    /* 0x234 */ u8 unk_234[0xac];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ u8 unk_2E4[0x4c];
    /* 0x330 */ vu0_v4 start_offset;
    /* 0x340 */ u8 unk_340[0x9c];
    /* 0x3DC */ u32 hit_moby;
};

/* Used by turret_copy_search_settings. */
struct TurretCopySearchSettingsVars {
    /* 0x000 */ u8 unk_00[0x260];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ f32 first_radius;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ f32 second_radius;
};

/* Used by turret_l12_delete. */
struct TurretDeleteVars {
    /* 0x000 */ u8 unk_00[0x150];
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ u8 unk_154[0xc];
    /* 0x160 */ u8 layer[0x80];
    /* 0x1E0 */ u8 layer2[1];
};

/* Used by turret_remove. */
struct Turret2Vars {
    /* 0x000 */ u8 unk_00[0x150];
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ u8 unk_154[0x34];
    /* 0x188 */ s32 group;
    /* 0x18C */ void *moby;
    /* 0x190 */ u8 unk_190[0x10];
    /* 0x1A0 */ u8 layer[0x80];
    /* 0x220 */ u8 layer2[1];
};

/* Used by weapon_muzzle_beam_draw_mp. */
struct WeaponMuzzleBeamVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s16 count;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 angle;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ f32 alpha;
    /* 0x24 */ f32 fade_step;
    /* 0x28 */ f32 angle2;
    /* 0x2C */ f32 angle22;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ s32 glow;
    /* 0x44 */ f32 glow_step;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ void *ratchet;
};

/* Used by weapon_upgrade_fx_draw. */
struct WeaponUpgradeFx2Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 frames_left;
};

/* Used by whip_shock_wave_update. */
struct WhipShockWaveVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[0x24];
    /* 0x34 */ s32 old_frames;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0xc];
    /* 0x4C */ s32 unk_4C;
};

#endif
