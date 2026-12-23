#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* declared by functions of L31_003A06D0.c, which this file was cut from */
extern s32 colour_lerp(f32, s32, s32);

/* localdecomp:start func_L31_003A0D30 */
#include "vu0.h"
__asm__(".extern D_L31_001DE6EC, 4");
extern s32 vidcomic_l31_shot_fade_frames;
__asm__(".extern D_L31_001DE72C, 4");
extern f32 vidcomic_l31_shot_spark_rate;
__asm__(".extern D_L31_001DE710, 4");
extern f32 vidcomic_l31_shot_spark_along_spread;
__asm__(".extern D_L31_001DE714, 4");
extern f32 vidcomic_l31_shot_spark_side_spread;
__asm__(".extern D_L31_001DE71C, 4");
extern s32 vidcomic_l31_shot_spark_life_min;
__asm__(".extern D_L31_001DE720, 4");
extern s32 vidcomic_l31_shot_spark_life_max;
__asm__(".extern D_L31_001DE764, 4");
extern s32 vidcomic_l31_shot_spark_color_lerp;
__asm__(".extern D_L31_001DE724, 4");
extern f32 vidcomic_l31_shot_spark_size_min;
__asm__(".extern D_L31_001DE728, 4");
extern f32 vidcomic_l31_shot_spark_size_max;
__asm__(".extern D_L31_001DE718, 4");
extern f32 D_L31_001DE718;
__asm__(".extern D_L31_001DE730, 4");
extern s32 vidcomic_l31_shot_spark_texture;
__asm__(".extern D_L31_001DE75C, 1");
extern u8 vidcomic_l31_shot_spark_blend;
__asm__(".extern D_L31_001DE704, 4");
extern f32 vidcomic_l31_shot_puff_rate;
__asm__(".extern D_L31_001DE6F0, 4");
extern f32 vidcomic_l31_shot_puff_spread;
__asm__(".extern D_L31_001DE6E8, 4");
extern f32 vidcomic_l31_shot_puff_offset_y;
__asm__(".extern D_L31_001DE70C, 4");
extern f32 vidcomic_l31_shot_puff_velocity_scale;
__asm__(".extern D_L31_001DE768, 4");
extern s32 vidcomic_l31_shot_puff_color_lerp;
__asm__(".extern D_L31_001DE700, 4");
extern f32 vidcomic_l31_shot_puff_size_min;
__asm__(".extern D_L31_001DE6FC, 4");
extern f32 vidcomic_l31_shot_puff_size_max;
__asm__(".extern D_L31_001DE6F8, 4");
extern s32 vidcomic_l31_shot_puff_life;
__asm__(".extern D_L31_001DE6F4, 4");
extern f32 D_L31_001DE6F4;
__asm__(".extern D_L31_001DE708, 4");
extern s32 vidcomic_l31_shot_puff_texture;
__asm__(".extern D_L31_001DE760, 1");
extern u8 vidcomic_l31_shot_puff_blend;
typedef int u128_003A0D30 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    vu0_v4 vel;
    u8 pad20[0x3C - 0x20];
    s32 x3C;
    u8 pad40[0x44 - 0x40];
    s32 col0a;
    s32 col0b;
    s32 col1a;
    s32 col1b;
    u8 pad54[0x58 - 0x54];
    f32 acc0;
    f32 acc1;
    f32 scale;
} VidcomicShotParticleVars;
extern s32 moby_is_triggered(void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 colour_lerp(f32, s32, s32);
extern s32 rand_color_between(s32, s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Emits the shot's two particle streams while it is in view: sparks scattered along and across
   its path, and a second puff around it that drifts with its velocity. Secondary shots emit
   smaller particles that fade with age. */
void vidcomic_shot_particles(u8 *moby) {
    VidcomicShotParticleVars *vars = *(VidcomicShotParticleVars **)(moby + 0x68);
    vu0_v4 offset;
    vu0_v4 spawn_pos;
    vu0_v4 velocity;
    f32 scale;
    f32 opacity;
    f32 swap;
    f32 size;
    f32 side_random;
    s32 life;
    s32 color;
    u8 *particle;

    if (vars->x3C == 0) {
        scale = vars->scale;
    } else {
        scale = 1.0f;
    }
    if (vars->x3C == 0) {
        opacity = (f32)*(u16 *)(moby + 0x96) / (f32)vidcomic_l31_shot_fade_frames;
        if (1.0f < opacity) {
            opacity = 1.0f;
        }
        opacity = 1.0f - opacity;
        opacity *= 128.0f;
    } else {
        opacity = 128.0f;
    }
    if (moby[0x20] == 3) {
        opacity = 0.0f;
    }
    if (moby_is_triggered(moby) == 0) {
        scale *= 0.5f;
    }
    if (vidcomic_point_in_view(moby + 0x10, 1.1f) == 0) {
        return;
    }
    vars->acc0 += vidcomic_l31_shot_spark_rate * scale;
    while (1.0f < vars->acc0) {
        vars->acc0 -= 1.0f;
        *(u128_003A0D30 *)&spawn_pos = *(u128_003A0D30 *)(moby + 0x10);
        vec_set_length(&offset, &vars->vel, 1.0f);
        vec_scale(&offset, &offset, rand_range(-vidcomic_l31_shot_spark_along_spread * scale, vidcomic_l31_shot_spark_along_spread * scale));
        vec_add_ab(&spawn_pos, &offset, &spawn_pos);
        vec_set_length(&offset, &vars->vel, 1.0f);
        swap = offset.x;
        offset.x = -offset.z;
        offset.z = swap;
        offset.y = 0.0f;
        side_random = rand_range(-1.0f, 1.0f);
        vec_scale(&offset, &offset, vidcomic_l31_shot_spark_side_spread * side_random * scale);
        vec_add_ab(&spawn_pos, &offset, &spawn_pos);
        qzero(&velocity);
        life = vidcomic_l31_shot_spark_life_min + (s32)((f32)(vidcomic_l31_shot_spark_life_max - vidcomic_l31_shot_spark_life_min) * fabs_asm(side_random));
        if (vidcomic_l31_shot_spark_color_lerp != 0) {
            color = colour_lerp(rand_range(0.0f, 1.0f), vars->col0a, vars->col0b);
        } else {
            color = rand_color_between(vars->col0a, vars->col0b);
        }
        size = rand_range(vidcomic_l31_shot_spark_size_min * scale, vidcomic_l31_shot_spark_size_max * scale);
        particle = particle_spawn_sprite(&spawn_pos, &velocity, life, color, rand_int(-4, 4), opacity < 64.0f ? 64 : (s32)opacity, 0, size, 0.0f, D_L31_001DE718, vidcomic_l31_shot_spark_texture);
        if (particle != 0) {
            particle[3] = vidcomic_l31_shot_spark_blend;
        }
    }
    vars->acc1 += vidcomic_l31_shot_puff_rate;
    while (1.0f < vars->acc1) {
        vars->acc1 -= 1.0f;
        qzero(&spawn_pos);
        spawn_pos.x = rand_range(-vidcomic_l31_shot_puff_spread * scale, vidcomic_l31_shot_puff_spread * scale);
        spawn_pos.y = vidcomic_l31_shot_puff_offset_y;
        spawn_pos.z = rand_range(-vidcomic_l31_shot_puff_spread * scale, vidcomic_l31_shot_puff_spread * scale);
        vec_add_ba(&spawn_pos, &spawn_pos, moby + 0x10);
        *(u128_003A0D30 *)&velocity = *(u128_003A0D30 *)&vars->vel;
        vec_scale(&velocity, &velocity, vidcomic_l31_shot_puff_velocity_scale);
        if (moby[0x20] == 3) {
            qzero(&velocity);
        }
        if (vidcomic_l31_shot_puff_color_lerp != 0) {
            color = colour_lerp(rand_range(0.0f, 1.0f), vars->col1a, vars->col1b);
        } else {
            color = rand_color_between(vars->col1a, vars->col1b);
        }
        size = rand_range(vidcomic_l31_shot_puff_size_min * scale, vidcomic_l31_shot_puff_size_max * scale);
        particle = particle_spawn_sprite(&spawn_pos, &velocity, vidcomic_l31_shot_puff_life, color, rand_int(-4, 4), (s32)opacity, 0, size, 0.0f, D_L31_001DE6F4, vidcomic_l31_shot_puff_texture);
        if (particle != 0) {
            particle[3] = vidcomic_l31_shot_puff_blend;
        }
    }
}
/* localdecomp:end func_L31_003A0D30 */
