#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00301B10 */
extern vu0_v4 camera_position;
extern vu0_v4 hero_gravity_down;
extern f32 nanotech_spark_speed_min;
__asm__(".extern D_L01_001DC4F8, 4");
extern f32 nanotech_spark_speed_max;
__asm__(".extern D_L01_001DC4FC, 4");
extern s32 nanotech_spark_life;
__asm__(".extern D_L01_001DC500, 4");
extern s32 nanotech_spark_color;
__asm__(".extern D_L01_001DC504, 4");
extern s32 nanotech_spark_core_color;
__asm__(".extern D_L01_001DC508, 4");
extern s32 nanotech_spark_alt_color;
__asm__(".extern D_L01_001DC50C, 4");
extern f32 nanotech_spark_size;
__asm__(".extern D_L01_001DC510, 4");
extern f32 nanotech_spark_core_size;
__asm__(".extern D_L01_001DC514, 4");
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_below(s32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);

/* Throws two drifting particles from the moby, in a random direction around the line to the
   camera, colored by the holder's variant. */
void nanotech_sparkle_spawn(struct Moby *moby) {
    vu0_v4 to_camera;
    vu0_v4 drift;
    vu0_v4 velocity;
    struct NanotechVars *pvars;
    s32 color;

    vec_sub_ab(&to_camera, &camera_position, &moby->position);
    pvars = moby->pvar;
    vec_scale(&drift, &hero_gravity_down, rand_range(nanotech_spark_speed_min * 0.020000001f, nanotech_spark_speed_max * 0.020000001f));
    vec_rotate_axis(&velocity, &drift, &to_camera, rand_angle());
    if (pvars->variant != 0) {
        color = nanotech_spark_alt_color;
    } else {
        color = nanotech_spark_color;
    }
    particle_spawn_drift(&moby->position, &velocity, color, nanotech_spark_size, nanotech_spark_life, rand_below(0xFF) & 0xFF, 1, 0x40, 0);
    particle_spawn_drift(&moby->position, &velocity, nanotech_spark_core_color, nanotech_spark_core_size, nanotech_spark_life, rand_below(0xFF) & 0xFF, 1, 0x40, 0);
}
/* localdecomp:end func_L01_00301B10 */

/* localdecomp:start func_L01_00301C38 */
#include "vu0.h"
extern u8 *particle_type_textures[];
extern f32 nanotech_holder_glow_spin_steps[2];
__asm__(".extern D_L01_001DC530, 4");
extern f32 nanotech_glow_sizes[2];
__asm__(".extern D_L01_001DC540, 4");
extern f32 nanotech_glow_heights[2];
__asm__(".extern D_L01_001DC550, 4");
extern s32 nanotech_glow_color_start;
__asm__(".extern D_L01_001DC518, 4");
extern s32 nanotech_glow_color_end;
__asm__(".extern D_L01_001DC51C, 4");
extern s32 nanotech_glow_alt_color_start;
__asm__(".extern D_L01_001DC520, 4");
extern s32 nanotech_glow_alt_color_end;
__asm__(".extern D_L01_001DC524, 4");
extern s32 nanotech_glow_core_blend_flag;
__asm__(".extern D_L01_001DC528, 4");
extern s32 nanotech_glow_texture_entry;
__asm__(".extern D_L01_001DC52C, 4");
extern s32 nanotech_glow_frames;
__asm__(".extern D_L01_001DC4CC, 4");

extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern s32 colour_lerp(s32, s32, f32);
extern struct Particle *particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);

typedef struct {
    u8 pad[0x57];
    u8 variant;
    s16 h[4];
    f32 spins[4];
} St;

/* Draws up to four glows stacked from just behind the moby, each growing and fading as its timer
   in the pvars runs down. Returns 1 while any of them still has 41 or more frames left. */
s32 nanotech_collect_glows(struct Moby *moby) {
    vu0_v4 glow_position;
    vu0_v4 step;
    s32 still_young;
    St *pvars;
    s32 i;
    s32 x;
    s32 color;
    s32 alpha;
    s32 alpha_bits;
    f32 spin;
    f32 base_z;
    f32 age;
    f32 remaining;
    f32 blend;
    struct Particle *particle;

    pvars = moby->pvar;
    vec_sub_ab(&glow_position, &camera_position, &moby->position);
    vec_set_length(&glow_position, &glow_position, -0.3f);
    still_young = 0;
    vec_set_length(&step, &glow_position, 0.1f);
    vec_add_ba(&glow_position, &glow_position, &moby->position);
    base_z = glow_position.z;
    for (i = 0; i < 4; i++) {
        if (timer_tick_short(&pvars->h[i]) != 0) {
            continue;
        }
        spin = pvars->spins[i] + nanotech_holder_glow_spin_steps[i];
        if (pvars->h[i] >= 0x29) {
            still_young = 1;
        }
        pvars->spins[i] = spin;
        if (255.0f <= spin) {
            pvars->spins[i] = spin - 255.0f;
        } else if (spin <= 0.0f) {
            pvars->spins[i] = spin + 255.0f;
        }
        blend = fabs_asm(0.5f - (f32)(0xD4 - pvars->h[i]) / 212.0f);
        if (pvars->variant != 0) {
            color = colour_lerp(nanotech_glow_alt_color_start, nanotech_glow_alt_color_end, blend);
        } else {
            color = colour_lerp(nanotech_glow_color_start, nanotech_glow_color_end, blend);
        }
        x = nanotech_glow_texture_entry;
        age = 1.0f - (f32)pvars->h[i] / (f32)((nanotech_glow_frames * 5 + 2) / 6);
        alpha = color >> 24;
        glow_position.z = base_z + nanotech_glow_heights[i];
        remaining = 1.0f - age;
        alpha = (s32)((f32)alpha * remaining);
        alpha_bits = alpha << 24;
        particle = particle_spawn_still(&glow_position, alpha_bits | (color & 0xFFFFFF),
                              (u8)(s32)pvars->spins[i], x, 0, 2, 1, 0,
                              nanotech_glow_sizes[i] * age);
        if (particle != 0) {
            particle->texture = *particle_type_textures[0xF8 / 4];
        }
        particle = particle_spawn_still(&glow_position, alpha_bits | 0xFFFFFF,
                              (u8)(s32)pvars->spins[i], nanotech_glow_texture_entry, nanotech_glow_core_blend_flag, 2, 1, 0,
                              nanotech_glow_sizes[i] * (age * 0.7f));
        if (particle != 0) {
            particle->texture = *particle_type_textures[0xF8 / 4];
        }
        vec_add_ab(&glow_position, &glow_position, &step);
    }
    return still_young;
}
/* localdecomp:end func_L01_00301C38 */
