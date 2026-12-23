#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001e2440.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } SparkleBurstVector;

/* localdecomp:start func_L03_003C4EE8 */
extern u8 camera_position[];
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);

/* Throws count pairs of yellow sparkles from a point, each pair flying within 60 degrees of the
   horizontal direction towards the camera with some upward speed, the two spinning opposite
   ways. Each round also moves the caller's point randomly by up to 0.15 on every axis. */
void phoenix_collectible_b5_sparkle_burst(f32 *center, s32 count) {
    f32 velocity[4], origin[4];
    SparkleBurstVector to_camera;
    SparkleBurstVector up_axis;
    f32 camera_offset[4];
    f32 size, zero, angle, speed_scale;
    s32 spin;
    s32 i;
    u8 *particle;
    vec_sub_ab(&to_camera, camera_position, center);
    vec_set_length(camera_offset, &to_camera, 0.3f);
    to_camera.z = 0;
    up_axis.x = 0;
    up_axis.y = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    speed_scale = 0.020000001f;
    zero = to_camera.z;
    for (; i < count; i++) {
        size = rand_range(0.5f, 2.0f);
        spin = rand_below(2);
        if (!spin) spin--;
        angle = rand_range(-1.0471976f, 1.0471976f);
        vec_rotate_axis(velocity, &to_camera, &up_axis, angle);
        vec_set_length(velocity, velocity, rand_range(0.05f, 3.0f) * speed_scale);
        velocity[2] = rand_range(1.0f, 5.0f) * speed_scale;
        vec_add_ab(origin, center, camera_offset);
        center[0] += rand_range_signed(zero, 0.15f);
        center[1] += rand_range_signed(zero, 0.15f);
        center[2] += rand_range_signed(zero, 0.15f);
        particle = particle_spawn_sparkle(origin, size * 0.1f, 0x32, size, 0.0028800003f, 0xDD10FFFF, 0, spin, velocity, 0);
        if (particle) particle[9] = 0x74;
        particle = particle_spawn_sparkle(origin, size * 0.07f, 0x32, size * 0.7f, 0.0028800003f, 0xDD10FFFF, 1, -spin, velocity, 0);
        if (particle) particle[9] = 0x74;
    }
    }
}
/* localdecomp:end func_L03_003C4EE8 */

/* localdecomp:start func_L03_003C5190 */
typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[4]; f32 f2C; } PhoenixCollectibleGlowMoby;
extern s32 level_frame_count;
extern f32 phoenix_collectible_b6_spark_speed_min;
__asm__(".extern D_L03_001DEDB4, 4");
extern f32 phoenix_collectible_b6_spark_speed_max;
__asm__(".extern D_L03_001DEDB8, 4");
extern f32 phoenix_collectible_b6_trail_jitter_min;
__asm__(".extern D_L03_001DEDBC, 4");
extern f32 phoenix_collectible_b6_trail_jitter_max;
__asm__(".extern D_L03_001DEDC0, 4");
extern s32 phoenix_collectible_b6_spark_life;
__asm__(".extern D_L03_001DEDC4, 4");
extern s32 phoenix_collectible_b6_spark_color;
__asm__(".extern D_L03_001DEDC8, 4");
extern s32 phoenix_collectible_b6_trail_color;
__asm__(".extern D_L03_001DEDCC, 4");
extern f32 phoenix_collectible_b6_spark_size;
__asm__(".extern D_L03_001DEDD0, 4");
extern f32 phoenix_collectible_b6_trail_size;
__asm__(".extern D_L03_001DEDD4, 4");
extern s32 phoenix_collectible_b6_ring_color_a;
__asm__(".extern D_L03_001DEDD8, 4");
extern s32 phoenix_collectible_b6_ring_color_b;
__asm__(".extern D_L03_001DEDDC, 4");
extern f32 phoenix_collectible_b6_ring_size_base;
__asm__(".extern D_L03_001DEDE0, 4");
extern f32 phoenix_collectible_b6_ring_size_step;
__asm__(".extern D_L03_001DEDE4, 4");
extern s32 phoenix_collectible_b6_ring_blend_flag;
__asm__(".extern D_L03_001DEDE8, 4");
extern s32 phoenix_collectible_b6_ring_texture;
__asm__(".extern D_L03_001DEDEC, 4");
extern s32 phoenix_collectible_b6_glow_offset;
__asm__(".extern D_L03_001DEDF0, 4");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 colour_lerp(s32, s32, f32);

/* Converts a time in 60 Hz frames to 50 Hz frames, rounding. */
static inline s32 pal_time_003C5190(s32 frames) { return (frames * 5 + 2) / 6; }
/* Returns ring j's color blend weight (0 to 0.5): a triangle wave over an 8-bit phase of the
   frame counter, offset by 20 per ring and scaled to 50 Hz time. */
static inline f32 pulse_003C5190(s32 ring) {
    s32 phase = (level_frame_count + ring * 20) & 0xFF;
    {
        s32 remaining = 212 - pal_time_003C5190(phase);
        {
            f32 wave = 0.5f - (f32)remaining / 212.0f;
            return fabs_asm(wave);
        }
    }
}
/* Returns ring j's sprite size: a base plus a step per ring, scaled by the moby's scale over its
   class's scale. */
static inline f32 ring_scale_003C5190(PhoenixCollectibleGlowMoby *moby, s32 ring) {
    f32 base = phoenix_collectible_b6_ring_size_base + (f32)ring * phoenix_collectible_b6_ring_size_step;
    {
        f32 scale_ratio = moby->f2C / *(f32 *)(moby->p24 + 0x24);
        return base * scale_ratio;
    }
}
#define LERPCOL_003C5190(a, b, t) ({ s32 _a = (a), _b = (b); f32 _t = (t); func_0038DBD8(_a, _b, _t); })
#define SPRITE_003C5190(p, c, al, x, y, s) ({ s32 _c = (c), _al = (al); f32 _s = (s); func_L01_0046C2E8(p, _c, _al, x, y, 2, 0, 0, _s); })
/* Adds the step vector to the position in place. */
static inline void vstep_003C5190(vu0_v4 *position, vu0_v4 *step) { vec_add_ab(position, position, step); }
/* Returns ring j's alpha from the low byte of the frame counter: rings 2 and 3 cycle twice as
   fast and odd rings run backwards. */
static inline s32 ring_alpha_003C5190(s32 ring) {
    s32 alpha = (u8)level_frame_count;
    if (ring & 2) alpha = alpha << 1;
    if (ring & 1) alpha = 255 - alpha;
    return alpha & 0xFF;
}

/* Draws the collectible's glow: now and then a burst of four drifting sparkles at a point fixed
   in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as
   seen from the camera, scaled with the moby. */
void phoenix_collectible_b6_glow_draw(PhoenixCollectibleGlowMoby *moby) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 velocity_jitter;
    vu0_v4 ring_position;
    vu0_v4 ring_step;
    s32 i;
    s32 j;

    vec_rotate_by_matrix(&pos, &phoenix_collectible_b6_glow_offset, (u8 *)moby + 0xC0);
    vec_add_ab(&pos, &pos, (u8 *)moby + 0x10);
    if (rand_below(4) == 0) {
        vec_random_direction_length(&vel, phoenix_collectible_b6_spark_speed_min * 0.020000001f, phoenix_collectible_b6_spark_speed_max * 0.020000001f);
        particle_spawn_drift(&pos, &vel, phoenix_collectible_b6_spark_color, phoenix_collectible_b6_spark_size, phoenix_collectible_b6_spark_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            vec_random_direction_length(&velocity_jitter, phoenix_collectible_b6_trail_jitter_min * 0.020000001f, phoenix_collectible_b6_trail_jitter_max * 0.020000001f);
            vec_add_ab(&vel, &vel, &velocity_jitter);
            particle_spawn_drift(&pos, &vel, phoenix_collectible_b6_trail_color, phoenix_collectible_b6_trail_size, phoenix_collectible_b6_spark_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&ring_position, camera_position, &pos);
    vec_set_length(&ring_position, &ring_position, -0.300000012f);
    vec_set_length(&ring_step, &ring_position, 0.100000001f);
    vec_add_ab(&ring_position, &ring_position, &pos);
    for (j = 0; j < 4; j++) {
        s32 color = LERPCOL_003C5190(phoenix_collectible_b6_ring_color_a, phoenix_collectible_b6_ring_color_b, pulse_003C5190(j));
        SPRITE_003C5190(&ring_position, color, ring_alpha_003C5190(j), phoenix_collectible_b6_ring_texture, phoenix_collectible_b6_ring_blend_flag, ring_scale_003C5190(moby, j));
        vstep_003C5190(&ring_position, &ring_step);
    }
}
/* localdecomp:end func_L03_003C5190 */
