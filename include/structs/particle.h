#ifndef STRUCTS_PARTICLE_H
#define STRUCTS_PARTICLE_H

/*
 * A particle: one 0x40-byte record of a pool of 0x800. Its type picks its update function from
 * particle_update_table (particle_types_init; the multiplayer programs replace some entries in
 * particle_update_table_init_mp, so a few types mean something else there). The first 0x20
 * bytes are the same for every type. The rest is the type's own data: a member of union
 * ParticleData, named after what the particle does.
 *
 * Every named field is read or written by the matched C under src/levels/shared/particles; a
 * field nothing there uses is unk_XX, with its offset in the data. "(assumed)" marks a meaning
 * the code does not prove.
 *
 * The meaning of the first 0x20 bytes was first described by open-rac-engine
 * (GPL-3.0-or-later; THIRD_PARTY_NOTICES.md) at c9306a5: docs/research/effects.md.
 */

#include "common.h"
#include "vu0.h"

struct Moby;
struct Particle;

/* Type 0x00: a falling streak, drawn from the position to `tail`. */
typedef struct FallingStreakData {
    /* 0x00 */ vu0_v4 tail;
    /* 0x10 */ vu0_v4 velocity; /* w is the floor height */
} FallingStreakData;

/* Type 0x01: a fading texture animation. */
typedef struct FadingAnimData {
    /* 0x00 */ s32 start_alpha;
} FadingAnimData;

/* Type 0x02: fades in, blends to a second velocity, color and size, then fades out. */
typedef struct ThreePhaseData {
    /* 0x00 */ u8 start_velocity[4]; /* packed, see vec_unpack_biased_bytes */
    /* 0x04 */ u8 end_velocity[4];
    /* 0x08 */ s32 start_color;
    /* 0x0C */ s32 end_color;
    /* 0x10 */ s16 fade_in_frames; /* each count is set to 0 when its phase ends */
    /* 0x12 */ s16 blend_frames;
    /* 0x14 */ s16 fade_out_frames;
    /* 0x16 */ s16 start_size; /* in thousands */
    /* 0x18 */ s16 end_size;
} ThreePhaseData;

/* Type 0x04: a smoke puff. */
typedef struct SmokePuffData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 start_color;
    /* 0x14 */ s32 end_color;
    /* 0x18 */ s16 size_growth; /* in thousands, over its life */
    /* 0x1A */ s16 base_size; /* in thousands */
    /* 0x1C */ s32 total_life;
} SmokePuffData;

/* Types 0x05 and 0x07: grows, then fades over its last 5 frames. */
typedef struct GrowFadeData {
    /* 0x00 */ s32 frames_left;
    /* 0x04 */ f32 size_step;
} GrowFadeData;

/* The settings that particles of type 0x06 share. */
typedef struct ParticleMotionConfig {
    /* 0x00 */ f32 force[4];
    /* 0x10 */ f32 minimum[4]; /* it is freed outside this box */
    /* 0x20 */ f32 maximum[4];
    /* 0x30 */ f32 size_step;
    /* 0x34 */ f32 spin_step;
    /* 0x38 */ f32 alpha_step;
    /* 0x3C */ f32 bounce;
    /* 0x40 */ f32 max_speed;
    /* 0x44 */ f32 min_alpha;
    /* 0x48 */ f32 max_alpha;
    /* 0x4C */ f32 color_step[3];
    /* 0x58 */ f32 min_color[3];
    /* 0x64 */ f32 max_color[3];
    /* 0x70 */ s32 flags;
    /* 0x74 */ f32 min_size;
    /* 0x78 */ f32 max_size;
    /* 0x7C */ struct Moby *owner;
} ParticleMotionConfig;

/* Type 0x06: moved, bounced and recolored as its settings say. */
typedef struct ConfiguredData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ ParticleMotionConfig *config;
    /* 0x10 */ f32 alpha;
    /* 0x14 */ f32 spin; /* 1 is a full turn */
    /* 0x18 */ u8 color_fraction[3]; /* the low byte of each 16-bit color channel */
    /* 0x1B */ u8 directions; /* bits 0x10 to 0x80: red, green, blue, alpha go down */
} ConfiguredData;

/* Type 0x08: an animated puff. */
typedef struct AnimatedPuffData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 start_color;
    /* 0x14 */ s32 end_color;
    /* 0x18 */ s32 total_life;
    /* 0x1C */ f32 size_step;
} AnimatedPuffData;

/* Type 0x09: a gray sprite that turns, fades in and fades out. */
typedef struct GrayFadeData {
    /* 0x00 */ s32 frames_left;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 spin_speed; /* radians a frame */
    /* 0x0C */ f32 spin_phase;
    /* 0x10 */ s32 max_alpha;
} GrayFadeData;

/* Type 0x0A: slows, grows and turns blue. */
typedef struct BlueShiftData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 unk_10[2];
    /* 0x18 */ f32 blue; /* 0 to 1 */
    /* 0x1C */ f32 alpha;
} BlueShiftData;

/* Type 0x0B: a fireball, which splits off children and becomes smoke. */
typedef struct FireballData {
    /* 0x00 */ vu0_v4 velocity; /* w scales the random kick its children get */
    /* 0x10 */ s32 start_color;
    /* 0x14 */ s32 end_color;
    /* 0x18 */ u8 spin; /* counted down each frame */
    /* 0x19 */ u8 flags; /* 1: smoke, 2: slows more and flares again, 4: rises, 8: long smoke */
    /* 0x1A */ u8 generation;
    /* 0x1B */ u8 total_life;
    /* 0x1C */ f32 size; /* s: its life takes it from (8 - 3s) / 11, at least 0, to 8(s + 1) / 11 */
} FireballData;

/* Type 0x0C: a puff that takes its sizes and colors from one of two tuning sets. */
typedef struct TunedPuffData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 slowing; /* eased toward 0 as it slows; below 0.01 its life runs twice as fast */
    /* 0x14 */ s32 start_color;
    /* 0x18 */ s32 end_color;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 total_life;
    /* 0x1E */ u8 spin;
    /* 0x1F */ u8 flags; /* 1: the additive set, 4: half the life */
} TunedPuffData;

/* Type 0x0D: dust. */
typedef struct DustData {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 fading_out;
    /* 0x08 */ s32 spin;
    /* 0x0C */ f32 growth; /* the size is multiplied by it each frame */
    /* 0x10 */ f32 rise_speed;
    /* 0x14 */ s32 rgb;
} DustData;

/* Type 0x0E: a glow just in front of a moby. */
typedef struct MobyFrontGlowData {
    /* 0x00 */ u8 spin;
    /* 0x04 */ s32 fading_out;
    /* 0x08 */ struct Moby *moby;
} MobyFrontGlowData;

/* Types 0x0F (fire puff), 0x15 (trailing spark) and 0x5B (glow). */
typedef struct FirePuffData {
    /* 0x00 */ vu0_v4 velocity; /* w is the gravity */
    /* 0x10 */ s32 start_color;
    /* 0x14 */ s32 end_color;
    /* 0x18 */ s16 total_life;
    /* 0x1A */ s16 sheds; /* sheds a child on odd frames; else it slows down */
    /* 0x1C */ f32 start_size;
} FirePuffData;

/* Type 0x10: a falling drop. */
typedef struct FallingDropData {
    /* 0x00 */ vu0_v4 velocity; /* w is the floor height */
    /* 0x10 */ s32 start_color;
    /* 0x14 */ s32 end_color;
    /* 0x18 */ s16 total_life;
    /* 0x1A */ s16 kind;
    /* 0x1C */ f32 start_size;
} FallingDropData;

/* Type 0x12: a flicker that sinks. */
typedef struct SinkingFlickerData {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 alpha;
    /* 0x08 */ f32 spin_phase;
    /* 0x0C */ f32 alpha_step;
} SinkingFlickerData;

/* Type 0x13: a streak of fire, drawn from the position to `tail`. */
typedef struct FireStreakData {
    /* 0x00 */ vu0_v4 tail; /* w is the width there */
    /* 0x10 */ vu0_v4 velocity; /* w is the alpha lost in a frame */
} FireStreakData;

/* Type 0x14: a flicker that circles in on a moby. */
typedef struct HomingFlickerData {
    /* 0x00 */ vu0_v4 *axes; /* the plane it circles in */
    /* 0x04 */ f32 alpha;
    /* 0x08 */ f32 spin_phase;
    /* 0x0C */ f32 alpha_step;
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 angle;
    /* 0x18 */ struct Moby *moby;
    /* 0x1C */ f32 speed;
} HomingFlickerData;

/* Type 0x16: a puff that grows. */
typedef struct GrowingPuffData {
    /* 0x00 */ vu0_v4 velocity; /* w is the gravity */
    /* 0x10 */ s32 start_color;
    /* 0x14 */ s32 end_color;
    /* 0x18 */ s16 total_life;
    /* 0x1C */ f32 size_step;
} GrowingPuffData;

/* Type 0x17: smoke. */
typedef struct SmokeData {
    /* 0x00 */ s32 color;
    /* 0x04 */ s32 state;
    /* 0x08 */ s16 spin;
    /* 0x0A */ u8 alpha;
    /* 0x0B */ u8 fade_frames;
    /* 0x0C */ f32 growth;
    /* 0x10 */ vu0_v4 drift; /* w counts the frames it holds */
} SmokeData;

/* Type 0x18: stays on another particle. */
typedef struct FollowParentData {
    /* 0x00 */ struct Particle *parent;
    /* 0x04 */ f32 size_scale;
    /* 0x08 */ f32 size_add;
    /* 0x0C */ f32 alpha_add;
    /* 0x10 */ f32 alpha_scale;
    /* 0x14 */ f32 alpha_add_step;
} FollowParentData;

/* Type 0x19: a spark that cools as it falls. */
typedef struct CoolingDropData {
    /* 0x00 */ vu0_v4 velocity; /* w is the gravity */
    /* 0x10 */ f32 red; /* negative channels: green fades slowly and red quickly */
    /* 0x14 */ f32 green;
    /* 0x18 */ f32 blue;
    /* 0x1C */ f32 alpha;
} CoolingDropData;

/* Type 0x1A: a glow on a joint of a moby. */
typedef struct JointGlowData {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 joint; /* -1: none */
    /* 0x08 */ s32 total_life;
    /* 0x0C */ s32 max_alpha;
} JointGlowData;

/* Type 0x1B: moves and fades at an even rate. */
typedef struct LinearFadeData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 frames_left;
    /* 0x14 */ s32 total_life;
    /* 0x18 */ s32 start_alpha;
} LinearFadeData;

/* Type 0x1C: a warm spark. */
typedef struct WarmSparkData {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 alpha;
    /* 0x08 */ f32 spin_phase;
    /* 0x0C */ f32 alpha_step;
    /* 0x10 */ vu0_v4 velocity;
} WarmSparkData;

/* Types 0x1D and 0x3D: a glow on a joint or point of a moby while one of its frames plays. */
typedef struct PointGlowData {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ f32 alpha;
    /* 0x08 */ f32 spin_phase;
    /* 0x0C */ s16 frame;
    /* 0x0E */ s16 point;
    /* 0x10 */ f32 alpha_step;
    /* 0x14 */ f32 camera_pull; /* how far it is moved toward the camera */
} PointGlowData;

/* Type 0x1E: a link of a chain. */
typedef struct ChainLinkData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ struct Particle *anchor;
    /* 0x14 */ struct Particle *next;
    /* 0x18 */ s16 unk_18[2];
    /* 0x1C */ s16 collision;
    /* 0x1E */ s16 flags;
} ChainLinkData;

/* Type 0x1F: a streak drawn into a moby. */
typedef struct AbsorbedStreakData {
    /* 0x00 */ vu0_v4 tail;
    /* 0x10 */ struct Moby *moby;
} AbsorbedStreakData;

/* Type 0x20: a glow on a moby that fades. */
typedef struct MobyFadingGlowData {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ f32 alpha;
    /* 0x08 */ f32 alpha_step;
    /* 0x0C */ f32 spin_phase;
    /* 0x10 */ f32 red;
    /* 0x14 */ f32 green;
    /* 0x18 */ f32 blue;
} MobyFadingGlowData;

/* Type 0x22: a bubble. */
typedef struct BubbleData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 wobble_size;
    /* 0x10 */ f32 surface_z; /* the water surface; it ends there */
    /* 0x14 */ f32 wobble_phase;
    /* 0x18 */ f32 wobble_speed;
    /* 0x1C */ f32 wobble_amplitude;
} BubbleData;

/* Type 0x23: falls until it hits something. */
typedef struct FallingData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 frames_left;
    /* 0x18 */ f32 floor_z;
    /* 0x1C */ f32 gravity;
} FallingData;

/* Type 0x24: a glow that pulses while a flag is set. */
typedef struct PulsingGlowData {
    /* 0x00 */ s32 *active;
    /* 0x04 */ f32 phase;
    /* 0x08 */ f32 threshold;
    /* 0x0C */ s32 color;
    /* 0x10 */ vu0_v4 anchor; /* w is the phase step */
} PulsingGlowData;

/* Type 0x25: a glow that fades in, then out. */
typedef struct FadeInOutData {
    /* 0x00 */ vu0_v4 anchor;
    /* 0x10 */ s32 color;
    /* 0x14 */ s32 half_life;
} FadeInOutData;

/* Type 0x26: a puff that fades. */
typedef struct FadingSmokeData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 size_step;
    /* 0x14 */ f32 alpha;
} FadingSmokeData;

/* Type 0x27: a glow on a moby while one of its frames plays. */
typedef struct MobyAnimGlowData {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ struct Moby *moby;
    /* 0x08 */ s32 frame;
} MobyAnimGlowData;

/* Types 0x28, 0x2A and 0x52: smoke that stops at walls and splits. */
typedef struct SplitSmokeData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 spin_phase;
    /* 0x14 */ s16 age;
    /* 0x16 */ s16 settled_frames;
    /* 0x18 */ u8 flags;
    /* 0x19 */ u8 scale; /* type 0x28 only, 32 is full size */
    /* 0x1C */ s32 skip_moby; /* the moby its collision test leaves out */
} SplitSmokeData;

/* Type 0x29: a sprite that belongs to a moby. */
typedef struct IconData {
    /* 0x00 */ struct Moby *owner;
} IconData;

/* Type 0x2B: rises and fades. */
typedef struct RisingFadeData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 rgba[4];
    /* 0x18 */ s16 total_life;
} RisingFadeData;

/* Type 0x2C: an ember. */
typedef struct EmberData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 gravity; /* positive pulls it down */
    /* 0x10 */ u8 spin;
    /* 0x11 */ u8 rgb[3];
    /* 0x14 */ f32 size_step;
    /* 0x18 */ f32 drag;
    /* 0x1C */ s16 total_life;
    /* 0x1E */ s16 start_alpha;
} EmberData;

/* Type 0x2D: a flat ripple. */
typedef struct RippleData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 growth;
    /* 0x14 */ f32 *surface_height;
} RippleData;

/* Type 0x2E: a puff that turns on a water surface. */
typedef struct SpinningPuffData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 spin_phase;
    /* 0x14 */ f32 spin_speed;
    /* 0x18 */ f32 *surface_height;
} SpinningPuffData;

/* Types 0x2F and 0x32: a velocity, a spin and, for 0x32 only, a floor and a gravity. */
typedef struct DelayedGravityData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 floor_z;
    /* 0x14 */ u8 spin;
    /* 0x18 */ f32 gravity; /* starts when the timer has run out */
} DelayedGravityData;

typedef struct FadingPuffData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 spin;
} FadingPuffData;

/* Type 0x30: blends to a second color and back. */
typedef struct ColorPulseData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 blend_rate;
    /* 0x14 */ s32 start_color;
    /* 0x18 */ s32 middle_color;
    /* 0x1C */ s16 spin;
} ColorPulseData;

/* Type 0x31: a streak that stops at walls. */
typedef struct TwoPointStreakMotion {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ s32 skip_moby;
} TwoPointStreakMotion;

typedef struct TwoPointStreakData {
    /* 0x00 */ vu0_v4 tail;
    /* 0x10 */ TwoPointStreakMotion motion;
} TwoPointStreakData;

/* Types 0x33, 0x38, 0x49 and 0x4D: only a velocity. */
typedef struct VelocityData {
    /* 0x00 */ vu0_v4 velocity; /* w: the floor height for 0x49, the total life for 0x4D */
} VelocityData;

/* Types 0x34 (gas cloud) and 0x7D (fading sprite) keep their sizes and colors in another order. */
typedef struct GasCloudData {
    /* 0x00 */ f32 start_size;
    /* 0x04 */ f32 end_size;
    /* 0x08 */ s32 start_color;
    /* 0x0C */ s32 end_color;
    /* 0x10 */ f32 inverse_life;
} GasCloudData;

typedef struct FadingSpriteData {
    /* 0x00 */ f32 size_step;
    /* 0x04 */ s32 start_color;
    /* 0x08 */ s32 end_color;
    /* 0x0C */ f32 inverse_life;
} FadingSpriteData;

/* Types 0x35 (sparkle), 0x4E (homing spark) and 0x5C (burst): the size and alpha move to half
 * way in the first frames, then to the end. */
typedef struct SparkleData {
    /* 0x00 */ f32 end_size;
    /* 0x04 */ f32 start_size;
    /* 0x08 */ s16 total_life;
    /* 0x0A */ u8 spin;
    /* 0x0B */ u8 start_alpha;
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ f32 gravity;
} SparkleData;

typedef struct HomingSparkData {
    /* 0x00 */ f32 end_size;
    /* 0x04 */ f32 start_size;
    /* 0x08 */ s16 total_life;
    /* 0x0A */ u8 spin;
    /* 0x0B */ u8 start_alpha;
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ struct Moby *target;
    /* 0x1C */ f32 position_x;
} HomingSparkData;

typedef struct BurstData {
    /* 0x00 */ f32 end_size;
    /* 0x04 */ f32 start_size;
    /* 0x08 */ s16 total_life;
    /* 0x0A */ u8 spin;
    /* 0x0B */ u8 start_alpha;
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ s32 delay; /* frames before it starts */
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 grow_frames;
} BurstData;

/* Type 0x36: a blast that damages what it reaches. */
typedef struct DamageBlastData {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 attacker;
} DamageBlastData;

/* Type 0x37: a strip from a moby's point to its center. */
typedef struct MobyStripLink {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ s32 point;
    /* 0x08 */ s32 moby_class; /* it is freed when the moby's class changes */
    /* 0x0C */ f32 width;
} MobyStripLink;

typedef struct MobyStripData {
    /* 0x00 */ vu0_v4 tail;
    /* 0x10 */ MobyStripLink link;
} MobyStripData;

/* Type 0x39: turns and fades. */
typedef struct SpinningFadeData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 spin_phase;
    /* 0x14 */ f32 spin_speed;
} SpinningFadeData;

/* Type 0x3A: a vent that warms up, then throws damaging sparks. */
typedef struct FireVentData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 kind;
    /* 0x11 */ u8 warmup_frames;
    /* 0x12 */ u8 emit_frames;
    /* 0x13 */ u8 sparks_per_frame;
    /* 0x14 */ u8 state;
    /* 0x15 */ u8 spark_life;
    /* 0x16 */ u8 alpha;
    /* 0x18 */ s32 attacker;
    /* 0x1C */ f32 damage;
} FireVentData;

/* Type 0x51: as the fire vent, without the warm-up. */
typedef struct FlameEmitterData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s16 emit_frames;
    /* 0x12 */ u8 kind;
    /* 0x13 */ u8 sparks_per_frame;
    /* 0x14 */ u8 state;
    /* 0x15 */ u8 spark_life;
    /* 0x16 */ u8 alpha;
    /* 0x17 */ u8 phase;
    /* 0x18 */ s32 attacker;
    /* 0x1C */ f32 damage;
} FlameEmitterData;

/* Type 0x3B: stands still, or stays at an offset from a moby. */
typedef struct StillData {
    /* 0x00 */ vu0_v4 offset;
    /* 0x10 */ s32 mode; /* 1: stays with the anchor */
    /* 0x14 */ struct Moby *anchor;
} StillData;

/* Type 0x3C: drifts, alone or with a moby. */
typedef struct DriftData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ struct Moby *target; /* multiplayer only */
    /* 0x10 */ f32 offset[3];
    /* 0x1C */ s32 mode; /* 1: stays with the target, or with the hero in single player */
} DriftData;

/* Type 0x3E: a sparkle, sometimes on another particle. */
typedef struct FollowSparkleData {
    /* 0x00 */ s16 fade_step;
    /* 0x02 */ u8 kind;
    /* 0x03 */ u8 carry;
    /* 0x04 */ struct Particle *target;
    /* 0x08 */ s32 unk_08[2];
    /* 0x10 */ f32 offset[3];
} FollowSparkleData;

/* Type 0x40: an ember that bursts on the floor. */
typedef struct BurstingEmberData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 floor_z;
    /* 0x14 */ f32 gravity;
    /* 0x18 */ s32 end_color;
} BurstingEmberData;

/* Type 0x41: a spark that cools. */
typedef struct CoolingSparkData {
    /* 0x00 */ vu0_v4 velocity; /* w is the gravity */
    /* 0x10 */ f32 red;
    /* 0x14 */ f32 green;
    /* 0x18 */ f32 blue;
    /* 0x1C */ f32 alpha;
} CoolingSparkData;

/* Type 0x42: a puff that drifts. */
typedef struct DriftingPuffData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 growth;
} DriftingPuffData;

/* Type 0x43: circles a moby and leaves a trail. */
typedef struct OrbitTrailData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ struct Moby *target;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 wobble_angle;
    /* 0x18 */ s16 distance; /* scales the velocity into an offset from the target */
    /* 0x1A */ s16 fade_step;
    /* 0x1C */ s16 mode; /* 0: a piece of the trail, 1: the circling head */
} OrbitTrailData;

/* Type 0x44: a strip on a moby's joint. */
typedef struct JointStripLink {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ u8 joint;
    /* 0x05 */ u8 length_range; /* in hundredths */
    /* 0x06 */ s16 moby_class;
    /* 0x08 */ f32 width_scale;
    /* 0x0C */ f32 length;
} JointStripLink;

typedef struct JointStripData {
    /* 0x00 */ vu0_v4 tail;
    /* 0x10 */ JointStripLink link;
} JointStripData;

/* Type 0x45: stays on a point that `kind` picks from a moby or its variables. */
typedef struct MobyFollowData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 inverse_life;
    /* 0x14 */ s16 start_alpha;
    /* 0x16 */ s16 kind;
    /* 0x18 */ s32 rgb;
    /* 0x1C */ struct Moby *moby;
} MobyFollowData;

/* Type 0x47: as type 0x02, but drawn to a target. */
typedef struct ThreePhaseTargetData {
    /* 0x00 */ u8 start_velocity[4];
    /* 0x04 */ u8 end_velocity[4];
    /* 0x08 */ s32 far_color;
    /* 0x0C */ s32 near_color;
    /* 0x10 */ s16 fade_in_frames;
    /* 0x12 */ s16 blend_frames;
    /* 0x14 */ s16 fade_out_frames;
    /* 0x18 */ vu0_v4 *target;
} ThreePhaseTargetData;

/* Type 0x48: only turns. */
typedef struct RollData {
    /* 0x00 */ s32 unk_00[6];
    /* 0x18 */ u8 spin;
} RollData;

/* The settings of a jet's puffs. */
typedef struct JetPuffConfig {
    /* 0x00 */ s32 start_color;
    /* 0x04 */ s32 end_color;
    /* 0x08 */ s16 start_size; /* in thousands */
    /* 0x0A */ s16 end_size;
    /* 0x0C */ s32 total_life;
} JetPuffConfig;

/* Type 0x4A: a puff of a jet, which moves with its owner. */
typedef struct JetPuffData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ struct Moby *owner;
    /* 0x10 */ f32 local_position[3]; /* in the owner's axes */
    /* 0x1C */ JetPuffConfig *config;
} JetPuffData;

/* Type 0x4B: falls and slows. */
typedef struct GravityDragData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 spin;
    /* 0x14 */ f32 half_growth;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 fade_step;
} GravityDragData;

/* Type 0x4F: stays at an offset from a moby and fades. */
typedef struct MobyRelativeData {
    /* 0x00 */ f32 offset[3];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ struct Moby *moby;
} MobyRelativeData;

/* Type 0x50: shrinks and fades. */
typedef struct ShrinkFadeData {
    /* 0x00 */ s32 with_platforms; /* moves with moving platforms */
} ShrinkFadeData;

/* Type 0x53: a drop of a water spray. */
typedef struct WaterSprayData {
    /* 0x00 */ vu0_v4 velocity; /* w is the gravity */
    /* 0x10 */ f32 growth_time;
    /* 0x14 */ f32 growth_rate;
    /* 0x18 */ s16 age;
    /* 0x1A */ u8 spin;
    /* 0x1C */ f32 water_height;
} WaterSprayData;

/* Type 0x54: its alpha follows one sine wave. */
typedef struct AlphaSineData {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 frames_left;
    /* 0x06 */ s16 total_life;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 max_alpha;
} AlphaSineData;

/* Types 0x55 and 0x5D run the update function they carry; 0x58 is the flame itself. */
typedef struct FlameData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 gravity;
    /* 0x10 */ f32 size_step;
    /* 0x14 */ u8 alpha_step;
    /* 0x15 */ u8 spin;
    /* 0x16 */ s16 alpha_rate;
    /* 0x18 */ f32 alpha;
    /* 0x1C */ void *update;
} FlameData;

/* Type 0x56's settings: colors and sizes at a list of frames. */
typedef struct ParticleKeyframes {
    /* 0x00 */ s32 *colors;
    /* 0x04 */ s16 *sizes; /* in thousands */
    /* 0x08 */ s16 *frames;
    /* 0x0C */ s32 last_key;
    /* 0x10 */ s32 total_life;
    /* 0x14 */ f32 drag;
} ParticleKeyframes;

typedef struct KeyframeData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ ParticleKeyframes *keyframes;
    /* 0x14 */ s16 key;
    /* 0x18 */ s32 spin;
} KeyframeData;

/* Type 0x57: a glow on a moby, lit while the moby is drawn. */
typedef struct MobyGlowData {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 point; /* -1: the moby's position */
    /* 0x08 */ u8 unk_08[3];
    /* 0x0B */ s8 max_alpha;
} MobyGlowData;

/* Type 0x59: a sprite at an offset from a moby or a joint. */
typedef struct OnMobyData {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ s32 joint; /* negative: none */
    /* 0x08 */ f32 camera_pull;
    /* 0x0C */ u8 face_mode; /* the axis that fades it when it turns away; 0: none */
    /* 0x0D */ u8 spin;
    /* 0x0E */ u8 view_roll; /* its roll follows the camera */
    /* 0x0F */ u8 scale_alpha;
    /* 0x10 */ vu0_v4 offset; /* w is the size factor for a frame */
} OnMobyData;

/* Types 0x5A (glare) and 0x5F: a white streak that falls. */
typedef struct GlareData {
    /* 0x00 */ vu0_v4 tail;
    /* 0x10 */ vu0_v4 velocity; /* w is the gravity */
} GlareData;

/* Type 0x5E: a drop that grows. */
typedef struct GrowingDropData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 growth_time;
    /* 0x14 */ f32 growth_rate;
    /* 0x18 */ u8 spin;
} GrowingDropData;

/* Type 0x60: slows and falls. */
typedef struct DampedFallData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 fade_frames;
    /* 0x14 */ u8 spin;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 gravity;
} DampedFallData;

/* Types 0x61, 0x62 and 0x69: a sprite whose size and alpha change at an even rate. */
typedef struct SpriteData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 gravity;
    /* 0x10 */ f32 size_step;
    /* 0x14 */ u8 alpha_step;
    /* 0x15 */ u8 spin;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void (*update)(); /* set by the spawner, read by nothing here */
} SpriteData;

/* Types 0x63 (smoke) and 0x79 (scrap): sways as it falls. */
typedef struct SwayingData {
    /* 0x00 */ vu0_v4 velocity; /* w is the gravity */
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 fade_frames;
    /* 0x16 */ s16 spin;
    /* 0x18 */ f32 double_size; /* set by the spawners, read by nothing here */
    /* 0x1C */ f32 sway_phase;
} SwayingData;

/* Type 0x64: falls after its timer, down to a floor. */
typedef struct FloorFallData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 floor_z;
    /* 0x14 */ u8 spin;
    /* 0x18 */ f32 gravity;
    /* 0x1C */ vu0_v4 *extra_velocity; /* 0: none */
} FloorFallData;

/* The circle that type 0x65 follows. */
typedef struct ParticleOrbit {
    /* 0x00 */ vu0_v4 center;
    /* 0x10 */ f32 end_angle;
} ParticleOrbit;

/* Type 0x65: circles in the x-z plane. */
typedef struct OrbitData {
    /* 0x00 */ ParticleOrbit *orbit;
    /* 0x04 */ f32 radius;
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 size_step;
    /* 0x14 */ u8 spin;
} OrbitData;

/* Type 0x66: ash that sways down to the ground. */
typedef struct AshFlakeData {
    /* 0x00 */ vu0_v4 velocity; /* w is the gravity */
    /* 0x10 */ f32 ground_height;
    /* 0x14 */ s16 fade_frames;
    /* 0x16 */ s16 spin;
    /* 0x18 */ f32 double_size;
    /* 0x1C */ f32 sway_phase;
} AshFlakeData;

/* Type 0x68: a particle of the air around the camera. */
typedef struct AmbientData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 max_alpha;
    /* 0x14 */ s32 timed;
} AmbientData;

/* Type 0x6A: smoke of an ember. */
typedef struct EmberSmokeData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ s32 end_color;
    /* 0x10 */ u8 spin;
    /* 0x11 */ u8 total_life;
    /* 0x12 */ u8 alpha;
    /* 0x13 */ u8 fading_out;
    /* 0x14 */ f32 start_size;
    /* 0x18 */ f32 end_size;
    /* 0x1C */ f32 speed_scale;
} EmberSmokeData;

/* Type 0x6B: as 0x6A, but it stops after a distance. */
typedef struct RangedEmberData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ s32 end_color;
    /* 0x10 */ u8 spin;
    /* 0x11 */ u8 total_life;
    /* 0x12 */ u8 alpha;
    /* 0x13 */ u8 flags; /* 1: fading out, 2: stopped */
    /* 0x14 */ u8 max_distance; /* this and the next three are in units of 1/128 */
    /* 0x15 */ u8 start_speed;
    /* 0x16 */ u8 end_speed;
    /* 0x17 */ u8 travelled;
    /* 0x18 */ f32 start_size;
    /* 0x1C */ f32 end_size;
} RangedEmberData;

/* Type 0x6C: smoke of a fire, with its settings packed into bytes. */
typedef struct FireSmokeData {
    /* 0x00 */ f32 drift[3];
    /* 0x0C */ u8 gray_and_alpha; /* two 4-bit fields */
    /* 0x0D */ u8 state_and_spin; /* the state in the low 4 bits, the spin above */
    /* 0x0E */ u8 total_life;
    /* 0x0F */ u8 drift_scale; /* this and the last four are in units of 1/128 */
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ u8 start_speed;
    /* 0x1D */ u8 end_speed;
    /* 0x1E */ u8 start_size;
    /* 0x1F */ u8 end_size;
} FireSmokeData;

/* Type 0x6D: smoke that darkens. */
typedef struct DarkeningSmokeData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 alpha;
} DarkeningSmokeData;

/* Type 0x6E: smoke that rises. */
typedef struct RisingSmokeData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 alpha;
    /* 0x14 */ s32 gray;
    /* 0x18 */ s32 total_life;
} RisingSmokeData;

/* Type 0x6F: a ray that slows. */
typedef struct RayData {
    /* 0x00 */ f32 tail[3];
    /* 0x0C */ f32 drag;
    /* 0x10 */ vu0_v4 velocity;
} RayData;

/* Type 0x70: drifts down to water and leaves a ripple. */
typedef struct RipplingDriftData {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 gravity;
    /* 0x10 */ f32 growth;
    /* 0x14 */ u8 alpha;
    /* 0x15 */ u8 spin;
} RipplingDriftData;

/* Type 0x72: a spark that reacts to landing. */
typedef struct LandingSparkData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 start_color;
    /* 0x14 */ s32 end_color;
    /* 0x18 */ s16 total_life;
    /* 0x1A */ u8 landing_mode;
} LandingSparkData;

/* Types 0x74, 0x76 and 0x77: a moving ray. */
typedef struct MovingRayMotion {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ s16 fade_frames;
} MovingRayMotion;

typedef struct MovingRayData {
    /* 0x00 */ vu0_v4 tail; /* w is the width there */
    /* 0x10 */ MovingRayMotion motion;
} MovingRayData;

/* Types 0x75 and 0x78 run a routine of their own. */
typedef struct CustomRoutine {
    /* 0x00 */ s32 unk_00[5];
    /* 0x14 */ void (*update)(struct Particle *, void *); /* gets the particle and its data */
} CustomRoutine;

typedef struct CustomData {
    /* 0x00 */ void *context;
    /* 0x04 */ CustomRoutine *routine;
    /* 0x08 */ s16 total_life;
    /* 0x0A */ s16 flags; /* 1: its first frame */
    /* 0x0C */ s16 seeds[2];
    /* 0x10 */ s32 variables[4];
} CustomData;

typedef struct CustomStreakState {
    /* 0x00 */ void *context;
    /* 0x04 */ CustomRoutine *routine;
    /* 0x08 */ u8 total_life; /* in steps of 4 frames */
    /* 0x09 */ u8 flags; /* 1: its first frame */
    /* 0x0A */ s16 seed;
    /* 0x0C */ s32 unk_0C;
} CustomStreakState;

typedef struct CustomStreakData {
    /* 0x00 */ vu0_v4 tail;
    /* 0x10 */ CustomStreakState state;
} CustomStreakData;

/* Type 0x7A: stays on a moby's joint. */
typedef struct AttachedData {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ f32 start_size;
    /* 0x08 */ f32 end_size;
    /* 0x0C */ s16 fade_frames;
    /* 0x0E */ s16 total_life;
    /* 0x10 */ f32 offset;
    /* 0x14 */ u8 joint;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 alpha;
    /* 0x17 */ u8 axis;
} AttachedData;

/* Type 0x7B: turns through three phases. */
typedef struct PhasedSpinData {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s16 timer;
    /* 0x12 */ s16 phase_frames;
    /* 0x14 */ u8 phase;
    /* 0x15 */ u8 spins[3];
    /* 0x18 */ f32 scale;
} PhasedSpinData;

/* Type 0x7C: a flame that damages. */
typedef struct DamagingFlameData {
    /* 0x00 */ vu0_v4 velocity; /* w is the floor height, 0 for none */
    /* 0x10 */ s32 owner;
    /* 0x14 */ f32 start_size;
    /* 0x18 */ f32 end_size;
    /* 0x1C */ u8 alpha;
    /* 0x1D */ u8 damages;
    /* 0x1E */ u8 child_chance; /* it sheds one frame in this many; 0: never */
} DamagingFlameData;

/* Types 0x7E and 0x80: debris that lands. */
typedef struct DebrisData {
    /* 0x00 */ vu0_v4 velocity; /* w is the gravity */
    /* 0x10 */ f32 inverse_life;
    /* 0x14 */ f32 floor_z;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 state;
    /* 0x1D */ u8 landing_puff;
} DebrisData;

/* Type 0x7F: a sprite that turns and blends its color. */
typedef struct SpinningSpriteData {
    /* 0x00 */ vu0_v4 velocity; /* w is 1 over the total life */
    /* 0x10 */ f32 size_step;
    /* 0x14 */ u8 spin;
    /* 0x16 */ s16 gravity; /* in units of 1/128 */
    /* 0x18 */ s32 start_color;
    /* 0x1C */ s32 end_color;
} SpinningSpriteData;

typedef union ParticleData {
    FallingStreakData falling_streak;
    FadingAnimData fading_anim;
    ThreePhaseData three_phase;
    SmokePuffData smoke_puff;
    GrowFadeData grow_fade;
    ConfiguredData configured;
    AnimatedPuffData animated_puff;
    GrayFadeData gray_fade;
    BlueShiftData blue_shift;
    FireballData fireball;
    TunedPuffData tuned_puff;
    DustData dust;
    MobyFrontGlowData moby_front_glow;
    FirePuffData fire_puff;
    FallingDropData falling_drop;
    SinkingFlickerData sinking_flicker;
    FireStreakData fire_streak;
    HomingFlickerData homing_flicker;
    GrowingPuffData growing_puff;
    SmokeData smoke;
    FollowParentData follow_parent;
    CoolingDropData cooling_drop;
    JointGlowData joint_glow;
    LinearFadeData linear_fade;
    WarmSparkData warm_spark;
    PointGlowData point_glow;
    ChainLinkData chain_link;
    AbsorbedStreakData absorbed_streak;
    MobyFadingGlowData moby_fading_glow;
    BubbleData bubble;
    FallingData falling;
    PulsingGlowData pulsing_glow;
    FadeInOutData fade_in_out;
    FadingSmokeData fading_smoke;
    MobyAnimGlowData moby_anim_glow;
    SplitSmokeData split_smoke;
    IconData icon;
    RisingFadeData rising_fade;
    EmberData ember;
    RippleData ripple;
    SpinningPuffData spinning_puff;
    DelayedGravityData delayed_gravity;
    FadingPuffData fading_puff;
    ColorPulseData color_pulse;
    TwoPointStreakData two_point_streak;
    VelocityData velocity_only;
    GasCloudData gas_cloud;
    FadingSpriteData fading_sprite;
    SparkleData sparkle;
    HomingSparkData homing_spark;
    BurstData burst;
    DamageBlastData damage_blast;
    MobyStripData moby_strip;
    SpinningFadeData spinning_fade;
    FireVentData fire_vent;
    FlameEmitterData flame_emitter;
    StillData still;
    DriftData drift;
    FollowSparkleData follow_sparkle;
    BurstingEmberData bursting_ember;
    CoolingSparkData cooling_spark;
    DriftingPuffData drifting_puff;
    OrbitTrailData orbit_trail;
    JointStripData joint_strip;
    MobyFollowData moby_follow;
    ThreePhaseTargetData three_phase_target;
    RollData roll;
    JetPuffData jet_puff;
    GravityDragData gravity_drag;
    MobyRelativeData moby_relative;
    ShrinkFadeData shrink_fade;
    WaterSprayData water_spray;
    AlphaSineData alpha_sine;
    FlameData flame;
    KeyframeData keyframe;
    MobyGlowData moby_glow;
    OnMobyData on_moby;
    GlareData glare;
    GrowingDropData growing_drop;
    DampedFallData damped_fall;
    SpriteData sprite;
    SwayingData swaying;
    FloorFallData floor_fall;
    OrbitData orbit;
    AshFlakeData ash_flake;
    AmbientData ambient;
    EmberSmokeData ember_smoke;
    RangedEmberData ranged_ember;
    FireSmokeData fire_smoke;
    DarkeningSmokeData darkening_smoke;
    RisingSmokeData rising_smoke;
    RayData ray;
    RipplingDriftData rippling_drift;
    LandingSparkData landing_spark;
    MovingRayData moving_ray;
    CustomData custom;
    CustomStreakData custom_streak;
    AttachedData attached;
    PhasedSpinData phased_spin;
    DamagingFlameData damaging_flame;
    DebrisData debris;
    SpinningSpriteData spinning_sprite;
} ParticleData;

typedef struct Particle {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 shape; /* 0: faces the camera, 1: flat, 3: a streak to the tail; 0x80: freed */
    /* 0x02 */ u8 texture;
    /* 0x03 */ u8 blend; /* 0x44: mixes with what is behind it, 0x48: adds to it */
    union {
        /* 0x04 */ s32 color; /* red in the low byte, alpha in the high byte */
        /* 0x04 */ u8 rgba[4];
    };
    /* 0x08 */ u8 spin; /* 256 is a full turn; a glare keeps its fade frames here */
    /* 0x09 */ u8 draw_range; /* depth to draw at: from the low 4 bits / 4, to the high 4 bits * 32 (15: no limit) */
    /* 0x0A */ s16 timer; /* frames left */
    union {
        /* 0x0C */ f32 size; /* 210000 is one world unit */
        /* 0x0C */ s32 tail_color; /* for a streak */
    };
    /* 0x10 */ vu0_v4 position; /* what w means depends on the type */
    /* 0x20 */ ParticleData data;
} Particle;

#endif /* STRUCTS_PARTICLE_H */
