#ifndef STRUCTS_GLOBALS_EFFECTS_H
#define STRUCTS_GLOBALS_EFFECTS_H

/*
 * Globals of effects. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

struct Moby;

/* `camera_shake_record`. */
struct CameraShakeRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 scale;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ s32 duration;
    /* 0x2C */ s32 timer;
};

/* `explosion_particles`, the data at 0x7C. */
struct ExplosionParticlesOwner {
    /* 0x00 */ vu0_v4 axis;
    /* 0x10 */ vu0_v4 dir;
    /* 0x20 */ vu0_v4 pos;
    /* 0x30 */ s8 unk_30[8];
    /* 0x38 */ s32 active;
    /* 0x3C */ f32 size;
    /* 0x40 */ s32 stream_count;
    /* 0x44 */ s32 quad_count;
    /* 0x48 */ u8 unk_48[0x8];
};

/* `explosion_particles`. */
struct ExplosionParticles {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 dir;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 spin_start;
    /* 0x2C */ f32 spin;
    /* 0x30 */ f32 spin_end;
    /* 0x34 */ f32 roll;
    /* 0x38 */ f32 rise_start;
    /* 0x3C */ f32 rise;
    /* 0x40 */ f32 rise_end;
    /* 0x44 */ f32 size_start;
    /* 0x48 */ f32 size;
    /* 0x4C */ f32 size_end;
    /* 0x50 */ u8 unk_50[0x4];
    /* 0x54 */ s32 frames_left;
    /* 0x58 */ s32 frames_total;
    /* 0x5C */ s32 alpha_start;
    /* 0x60 */ s32 alpha;
    /* 0x64 */ s32 color64;
    /* 0x68 */ s32 color;
    /* 0x6C */ s32 color6c;
    /* 0x70 */ s32 blend_mode;
    /* 0x74 */ s32 phase;
    /* 0x78 */ s32 type;
    /* 0x7C */ struct ExplosionParticlesOwner *owner;
};

/* `fireball_burst_light_template`. */
struct FireballBurstLightTemplate {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0x20];
};

/* `particle_array`, the data at 0x20. */
struct ParticleArrayVelocity {
    /* 0x00 */ struct Moby *velocity;
    /* 0x04 */ void *y;
    /* 0x08 */ f32 z;
    /* 0x0C */ struct Moby *target;
    /* 0x10 */ void *spin_phase;
    /* 0x14 */ struct Moby *state;
    /* 0x18 */ struct Moby *flags;
    /* 0x1C */ struct Moby *moby;
};

/* `particle_array`, the data at 0x30. */
struct ParticleArrayLink {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ f32 point;
    /* 0x08 */ f32 moby_class;
    /* 0x0C */ f32 width;
};

/* `ship_distance_fade_on`. */
struct ShipDistanceFadeOn {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ f32 scale;
};

/* `shock_mod_slots`. */
struct ShockModSlots {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
};

/* `shock_mod_stats`. */
struct ShockModStats {
    /* 0x00 */ f32 damage;
    /* 0x04 */ f32 arc_damage;
    /* 0x08 */ s32 seconds;
    /* 0x0C */ f32 interval;
};

#endif
