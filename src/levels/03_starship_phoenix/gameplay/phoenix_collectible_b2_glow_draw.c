#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "vu0.h"

typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[4]; f32 f2C; } GlowDrawMoby;

typedef struct { f32 x, y, z, w; } SparkleBurstVector;

/* localdecomp:start func_L03_003C1280 */
extern u8 camera_position_starship_phoenix[];
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);

/* Throws count pairs of yellow sparkles from a point, each pair flying within 60 degrees of the
   horizontal direction towards the camera with some upward speed, the two spinning opposite
   ways. Each round also moves the caller's point randomly by up to 0.15 on every axis. */
void phoenix_collectible_b1_sparkle_burst(f32 *center, s32 count) {
    f32 velocity[4], origin[4];
    SparkleBurstVector to_camera;
    SparkleBurstVector up_axis;
    f32 camera_offset[4];
    f32 size, zero, angle, speed_scale;
    s32 spin;
    s32 i;
    u8 *particle;
    vec_sub_ab(&to_camera, camera_position_starship_phoenix, center);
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
/* localdecomp:end func_L03_003C1280 */

/* localdecomp:start func_L03_003C1528 */
extern s32 level_frame_count;
extern u8 camera_position_starship_phoenix[];
extern f32 phoenix_collectible_b2_spark_speed_min;
__asm__(".extern D_L03_001DEC74, 4");
extern f32 phoenix_collectible_b2_spark_speed_max;
__asm__(".extern D_L03_001DEC78, 4");
extern f32 phoenix_collectible_b2_trail_jitter_min;
__asm__(".extern D_L03_001DEC7C, 4");
extern f32 phoenix_collectible_b2_trail_jitter_max;
__asm__(".extern D_L03_001DEC80, 4");
extern s32 phoenix_collectible_b2_spark_life;
__asm__(".extern D_L03_001DEC84, 4");
extern s32 phoenix_collectible_b2_spark_color;
__asm__(".extern D_L03_001DEC88, 4");
extern s32 phoenix_collectible_b2_trail_color;
__asm__(".extern D_L03_001DEC8C, 4");
extern f32 phoenix_collectible_b2_spark_size;
__asm__(".extern D_L03_001DEC90, 4");
extern f32 phoenix_collectible_b2_trail_size;
__asm__(".extern D_L03_001DEC94, 4");
extern s32 phoenix_collectible_b2_ring_color_a;
__asm__(".extern D_L03_001DEC98, 4");
extern s32 phoenix_collectible_b2_ring_color_b;
__asm__(".extern D_L03_001DEC9C, 4");
extern f32 phoenix_collectible_b2_ring_size_base;
__asm__(".extern D_L03_001DECA0, 4");
extern f32 phoenix_collectible_b2_ring_size_step;
__asm__(".extern D_L03_001DECA4, 4");
extern s32 phoenix_collectible_b2_ring_blend_flag;
__asm__(".extern D_L03_001DECA8, 4");
extern s32 phoenix_collectible_b2_ring_texture;
__asm__(".extern D_L03_001DECAC, 4");
extern s32 phoenix_collectible_b2_glow_offset;
__asm__(".extern D_L03_001DECB0, 4");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_below(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);


/* Ring sprites of the PAL build: the ring brightness runs on (t * 5 + 2) / 6, the 50 Hz time
   of the NTSC-U (0xFF - t) / 255. The helpers are the original's: inline and macro scopes put the
   ring loop over haifa's 100-insn region limit (notes count), so sched1 keeps every block on its
   own (no interblock motion) and loop.c leaves 255 in the loop (the alpha flip stays a branch). */
static inline s32 pal_time(s32 t) { return (t * 5 + 2) / 6; }
/* Returns ring j's color blend weight (0 to 0.5): a triangle wave over an 8-bit phase of the
   frame counter, offset by 20 per ring and scaled to 50 Hz time. */
static inline f32 pulse(s32 ring) {
    s32 phase = (level_frame_count + ring * 20) & 0xFF;
    {
        s32 remaining = 212 - pal_time(phase);
        {
            f32 wave = 0.5f - (f32)remaining / 212.0f;
            return fabs_asm(wave);
        }
    }
}
/* Returns ring j's sprite size: a base plus a step per ring, scaled by the moby's scale over its
   class's scale. */
static inline f32 ring_scale(GlowDrawMoby *moby, s32 ring) {
    f32 base = phoenix_collectible_b2_ring_size_base + (f32)ring * phoenix_collectible_b2_ring_size_step;
    {
        f32 scale_ratio = moby->f2C / *(f32 *)(moby->p24 + 0x24);
        return base * scale_ratio;
    }
}
#define LERPCOL(a, b, t) ({ s32 _a = (a), _b = (b); f32 _t = (t); func_0038DBD8(_a, _b, _t); })
#define SPRITE(p, c, al, x, y, s) ({ s32 _c = (c), _al = (al); f32 _s = (s); func_L01_0046C2E8(p, _c, _al, x, y, 2, 0, 0, _s); })
/* Adds the vector b to a in place. */
static inline void vstep(vu0_v4 *position, vu0_v4 *step) { vec_add_ab(position, position, step); }
/* Returns ring j's alpha from the low byte of the frame counter: rings 2 and 3 cycle twice as
   fast and odd rings run backwards. */
static inline s32 ring_alpha(s32 ring) {
    s32 alpha = (u8)level_frame_count;
    if (ring & 2) alpha = alpha << 1;
    if (ring & 1) alpha = 255 - alpha;
    return alpha & 0xFF;
}

/* Draws the collectible's glow: now and then a burst of four drifting sparkles at a point fixed
   in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as
   seen from the camera, scaled with the moby. */
void phoenix_collectible_b2_glow_draw(GlowDrawMoby *moby) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 velocity_jitter;
    vu0_v4 ring_position;
    vu0_v4 ring_step;
    s32 i;
    s32 j;

    vec_rotate_by_matrix(&pos, &phoenix_collectible_b2_glow_offset, (u8 *)moby + 0xC0);
    vec_add_ab(&pos, &pos, (u8 *)moby + 0x10);
    if (rand_below(4) == 0) {
        vec_random_direction_length(&vel, phoenix_collectible_b2_spark_speed_min * 0.020000001f, phoenix_collectible_b2_spark_speed_max * 0.020000001f);
        particle_spawn_drift(&pos, &vel, phoenix_collectible_b2_spark_color, phoenix_collectible_b2_spark_size, phoenix_collectible_b2_spark_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            vec_random_direction_length(&velocity_jitter, phoenix_collectible_b2_trail_jitter_min * 0.020000001f, phoenix_collectible_b2_trail_jitter_max * 0.020000001f);
            vec_add_ab(&vel, &vel, &velocity_jitter);
            particle_spawn_drift(&pos, &vel, phoenix_collectible_b2_trail_color, phoenix_collectible_b2_trail_size, phoenix_collectible_b2_spark_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&ring_position, camera_position_starship_phoenix, &pos);
    vec_set_length(&ring_position, &ring_position, -0.300000012f);
    vec_set_length(&ring_step, &ring_position, 0.100000001f);
    vec_add_ab(&ring_position, &ring_position, &pos);
    for (j = 0; j < 4; j++) {
        s32 color = LERPCOL(phoenix_collectible_b2_ring_color_a, phoenix_collectible_b2_ring_color_b, pulse(j));
        SPRITE(&ring_position, color, ring_alpha(j), phoenix_collectible_b2_ring_texture, phoenix_collectible_b2_ring_blend_flag, ring_scale(moby, j));
        vstep(&ring_position, &ring_step);
    }
}
/* localdecomp:end func_L03_003C1528 */

/* localdecomp:start func_L03_003C17F8 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 hero[];
extern u8 mirror_mode_enabled;
extern s32 phoenix_collectible_pickup_active;
#include "structs/phoenix_class.h"
extern void moby_update_bounds(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_restore_character(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);
/* Starts picking up the collectible: moves the hero 2.5 units in front of its resting spot,
   facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the
   hero and switches it to state 2 with a 50-tick timer. If no message is up it probably also
   starts a speech line. */
void phoenix_collectible_b2_pickup_start(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 ratchet_position[4];
    f32 hero_angles[4];
    f32 camera_position[4];
    f32 camera_angles[4];
    u8 *ratchet;
    *(s32 *)(moby + 0x98) = 0;
    moby_update_bounds(moby);
    ratchet_position[0] = fast_cos(*(f32 *)(pvars + 0x2C)) * 2.5f;
    ratchet_position[1] = fast_sin(*(f32 *)(pvars + 0x2C)) * 2.5f;
    ratchet_position[2] = 0.0f;
    vec_add_ab(ratchet_position, ratchet_position, pvars + 0x20);
    qzero(hero_angles);
    hero_angles[2] = angle_add(*(f32 *)(pvars + 0x2C), 3.1415927f);
    fade_to_black(8);
    ratchet = hero;
    if (ratchet[0x25E4] == 3) {
        hero_restore_character(0);
    }
    hero_teleport(ratchet_position, hero_angles, 0x74, 0);
    moby_play_sound(0, 0, moby);
    camera_position[0] = fast_cos(*(f32 *)(pvars + 0x2C)) * 1.25f;
    camera_position[1] = fast_sin(*(f32 *)(pvars + 0x2C)) * 1.25f;
    camera_position[2] = 0.0f;
    camera_position[0] = camera_position[0] + fast_cos(angle_add(*(f32 *)(pvars + 0x2C), 1.5707964f)) * 4.0f;
    camera_position[1] = camera_position[1] + fast_sin(angle_add(*(f32 *)(pvars + 0x2C), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_position, camera_position, pvars + 0x20);
    camera_position[2] = camera_position[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(*(f32 *)(pvars + 0x2C), 1.5707964f);
    camera_scripted_set(0, camera_position, camera_angles, 1, 0, 0);
    camera_scripted_set_position(0, camera_position);
    camera_scripted_set_angles(0, camera_angles);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(ratchet + 0x80);
    *(u128_t *)(moby + 0xF0) = *(u128_t *)(ratchet + 0x90);
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    ratchet[0x25F0] = 1;
    phoenix_collectible_pickup_active = 1;
    moby[0x20] = 2;
    *(s32 *)(pvars + 0x7C) = 0x32;
    if (sound_stream_state.i6C == 0) {
        if (sound_stream_state.i24 == -1 && sound_stream_state.i94 == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
        stream_voice_play_preloaded();
    }
}
/* localdecomp:end func_L03_003C17F8 */

/* localdecomp:start func_L03_003C1AF0 */
typedef struct { s32 pad[0x14 / 4]; s32 start_cuboid; s32 end_cuboid; } PhoenixCollectibleB2CameraPvars;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; PhoenixCollectibleB2CameraPvars *p68; } PhoenixCollectibleB2CameraMoby;
typedef struct { u8 pad[0x70]; u128_t v70; } PhoenixCollectibleB2Cuboid;
extern u8 hero[];
extern PhoenixCollectibleB2Cuboid *cuboids;
extern f32 moby_anim_frame_number(void *);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
/* Moves the scripted camera during the pickup, driven by the moby's animation frame out of 170
   (the end position when it is not playing sequence 1). With two cuboids named at pvars+0x14 and
   +0x18 it blends position and angles from one to the other; without them it swings 40 degrees
   around the hero at 5 units, 1 unit up. */
void phoenix_collectible_b2_camera_move(PhoenixCollectibleB2CameraMoby *moby) {
    PhoenixCollectibleB2CameraPvars *pvars = moby->p68;
    f32 camera_position[4];
    f32 camera_angles[4];
    f32 start_angles[4];
    f32 end_angles[4];
    f32 progress;
    f32 frame;
    if (moby->f42 == 1) {
        frame = moby_anim_frame_number(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    if (pvars->start_cuboid == -1 || pvars->end_cuboid == -1) {
        u8 *ratchet = hero;
        f32 orbit_yaw = angle_add(progress * 0.6981317f - 0.34906584f, *(f32 *)(ratchet + 0x98));
        camera_position[0] = fast_cos(orbit_yaw) * 5.0f;
        camera_position[1] = fast_sin(orbit_yaw) * 5.0f;
        camera_position[2] = 0.0f;
        vec_add_ba(camera_position, camera_position, ratchet + 0x80);
        camera_position[2] = camera_position[2] + 1.0f;
        qzero(camera_angles);
        camera_angles[2] = angle_add(orbit_yaw, 3.14159f);
        camera_angles[1] = progress * -0.17f;
    } else {
        vec3_lerp(camera_position, (f32 *)((u8 *)cuboids + (pvars->start_cuboid << 7) + 0x30), (f32 *)((u8 *)cuboids + (pvars->end_cuboid << 7) + 0x30), progress);
        *(u128_t *)start_angles = cuboids[pvars->start_cuboid].v70;
        *(u128_t *)end_angles = cuboids[pvars->end_cuboid].v70;
        camera_angles[2] = angle_add(angle_sub(end_angles[2], start_angles[2]) * progress, start_angles[2]);
        camera_angles[1] = angle_add(angle_sub(end_angles[1], start_angles[1]) * progress, start_angles[1]);
        camera_angles[0] = angle_add(angle_sub(end_angles[0], start_angles[0]) * progress, start_angles[0]);
    }
    camera_scripted_set_position(0, camera_position);
    camera_scripted_set_angles(0, camera_angles);
}
/* localdecomp:end func_L03_003C1AF0 */
