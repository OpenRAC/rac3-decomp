#include "common.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern s32 rand_int(s32, s32);
extern u8 vidcomic_zero_vector[8];
extern f32 rand_range(f32, f32);

/* localdecomp:start func_L35_003A4EA8 */
#include "vu0.h"

typedef struct VidcomicRocketTrailVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) VidcomicRocketTrailVector;

extern u8 *particle_type_127_textures_vidcomic_l35[];
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Emits the rocket's fire trail: one orange or pale yellow puff behind it each call and, one
   time in eight, a second larger one. */
void vidcomic_rocket_fire_trail(s32 moby_addr) {
    u8 *moby = (u8 *)moby_addr;
    VidcomicRocketTrailVector pos;
    VidcomicRocketTrailVector vel;
    s32 color;
    s32 texture_index;
    f32 size;
    u8 *particle;

    color = 0xFFE361;
    rand_direction(&pos, 0.0f, 0.25f);
    vec_add_ba(&pos, &pos, moby + 0x10);
    rand_direction(&vel, 0.0f, 0.010000001f);
    if (rand_below(3)) {
        color = 0xFFF2B3;
    }
    size = rand_range(0.5f, 0.7f);
    particle = particle_spawn_spinning_sprite(&pos, &vel, 100, rand_int(-2, 2), color | 0x7F000000, color & 0xFFFFFF, size * 210000.0f,
                          42000.0f, rand_range(0.25f, 3.0f), 0);
    texture_index = rand_int(1, 3);
    if (particle != 0) {
        particle[2] = particle_type_127_textures_vidcomic_l35[0][texture_index];
        particle[3] = rand_below(2) ? 0x44 : 0x48;
    }
    if (rand_below(8) == 0) {
        color = 0xFFE361;
        if (rand_below(3)) {
            color = 0xFFF2B3;
        }
        size = size + size;
        particle = particle_spawn_spinning_sprite(&pos, &vel, 0x96, rand_int(0, 1), color | 0x20000000, color & 0xFFFFFF, size * 210000.0f,
                              (size - 0.1f) * 210000.0f, 0.0f, 0);
        if (particle != 0) {
            particle[2] = particle_type_127_textures_vidcomic_l35[0][texture_index];
            particle[3] = rand_below(2) ? 0x44 : 0x48;
        }
    }
}
/* localdecomp:end func_L35_003A4EA8 */

/* localdecomp:start func_L35_003A5100 */
#include "vu0.h"
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *particle_type_91_textures_vidcomic_l35[];

/* Emits one spark particle of the rocket's trail, yellow or cyan at random. */
void vidcomic_rocket_sparks(s32 moby_addr) {
    u8 *moby = (u8 *)moby_addr;
    vu0_v4 pos;
    vu0_v4 vel;
    s32 color;
    f32 size_scale;
    u8 *particle;

    rand_direction(&pos, 0.0f, 0.25f);
    vec_add_ba(&pos, &pos, moby + 0x10);
    rand_direction(&vel, 0.0f, 0.010000001f);
    color = rand_below(3) ? 0xFFED74 : 0x59F9FF;
    size_scale = rand_range(0.8f, 1.2f);
    particle = particle_spawn_spinning_sprite(&pos, &vel, 0x46, rand_int(-2, 2), color | 0x50000000, color,
                          size_scale * 210000.0f, 105000.0f, -1.0f, 0);
    if (particle != 0) {
        particle[2] = particle_type_91_textures_vidcomic_l35[0][2];
        particle[3] = rand_below(2) ? 0x44 : 0x48;
    }
}
/* localdecomp:end func_L35_003A5100 */

/* localdecomp:start func_L35_003A5238 */
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *particle_type_53_textures_vidcomic_l35[];

/* Emits the rocket's glow: a small drifting particle and a large still one at the rocket's
   position. */
void vidcomic_rocket_glow(u8 *moby) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    u8 *particle;
    s32 color;

    rand_direction(pos, 0.0f, 0.25f);
    color = 0x00FFE69B;
    vec_add_ab(pos, pos, moby + 0x10);
    rand_direction(vel, 0.0f, 0.0050000004f);
    if (rand_below(3) != 0) {
        color = 0x00FFCD36;
    }
    particle = particle_spawn_spinning_sprite(pos, vel, 0x19, rand_int(-2, 2), color | 0x7F000000, color, 210000.0f, 105000.0f, 0.0f, 0);
    if (particle != 0) {
        particle[2] = particle_type_91_textures_vidcomic_l35[0][1];
        particle[3] = (rand_below(2) != 0) ? 0x44 : 0x48;
    }
    particle = particle_spawn_spinning_sprite(moby + 0x10, vidcomic_zero_vector, 2, 1, 0x7FFFCD36, 0x7FFFCD36, 630000.0f, 630000.0f, 0.0f, 0);
    if (particle != 0) {
        particle[2] = particle_type_53_textures_vidcomic_l35[0][0];
        particle[3] = (rand_below(2) != 0) ? 0x44 : 0x48;
    }
}
/* localdecomp:end func_L35_003A5238 */
