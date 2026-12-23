#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* declared by functions of L20_003368E0.c, which this file was cut from */
extern void lightning_l20_bolt_spawn(void *);

/* localdecomp:start func_L20_00336AA0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00336AA0;

typedef struct {
    s32 cuboid;                   /* 0x000 */
    u8 pad004[0xE];
    s16 frames_left;                      /* 0x012 */
    u8 pad014[4];
    u8 fork_start[8];                 /* 0x018 */
    V_00336AA0 points[32];            /* 0x020 */
    V_00336AA0 velocities[32];        /* 0x220 */
    V_00336AA0 fork_points[4][4];     /* 0x420 */
    V_00336AA0 fork_velocities[4][4]; /* 0x520 */
    s32 lifetime;                     /* 0x620 */
    u8 pad624[0x2C];
    f32 rot[3];                 /* 0x650 */
} LightningL20BoltVars;

typedef struct {
    u8 pad00[0x10];
    V_00336AA0 pos;             /* 0x10 */
    u8 pad20[0x48];
    LightningL20BoltVars *state;          /* 0x68 */
} LightningL20BoltMoby;

extern s32 level_current;
extern s32 lightning_l20_bolt_life_min;
__asm__(".extern D_L20_001DCAAC, 4");
extern s32 lightning_l20_bolt_life_max;
__asm__(".extern D_L20_001DCAB0, 4");
extern f32 lightning_l20_bolt_jitter;
__asm__(".extern D_L20_001DCB10, 4");
extern f32 lightning_l20_bolt_drift_speed;
__asm__(".extern D_L20_001DCB14, 4");
extern s32 lightning_l20_spark_start_color;
__asm__(".extern D_L20_001DCB1C, 4");
extern s32 lightning_l20_spark_end_color;
__asm__(".extern D_L20_001DCB20, 4");
extern f32 lightning_l20_spark_size;
__asm__(".extern D_L20_001DCB28, 4");
extern s32 lightning_l20_spark_texture_a;
__asm__(".extern D_L20_001DCB30, 4");
extern s32 lightning_l20_spark_texture_b;
__asm__(".extern D_L20_001DCB34, 4");
extern f32 final_boss_camera_position[];
__asm__(".extern D_L20_001E2E00, 16");
typedef struct {
    u8 pad00[0x74];
    f32 f74;
    f32 f78;
    u8 pad7C[4];
} LightningL20Cuboid;

extern LightningL20Cuboid *cuboid_table;
__asm__(".extern D_L20_001E0380, 16");
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 rand_below(s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one quadword vector. */
static __inline__ void copy_00336AA0(V_00336AA0 *dest, V_00336AA0 *src)
{
    *(vu0_q *)dest = *(vu0_q *)src;
}

/* Builds a new lightning bolt in the moby's pvars: 32 jittered and smoothed points with drift
   velocities along the local y axis, plus four forks of four points each, and a random lifetime.
   If the camera is at least 4 units away it also spawns glow particles along the bolt, oriented
   by the angles of a cuboid (probably) with a random roll. */
void lightning_l20_bolt_spawn(void *moby_ptr)
{
    LightningL20BoltVars *pvars;
    V_00336AA0 raw_points[32];
    V_00336AA0 raw_velocities[32];
    V_00336AA0 tmp;
    V_00336AA0 tmp2;
    V_00336AA0 matrix[4];
    s32 i, j, segment, point, fork_start;
    LightningL20BoltMoby *moby = moby_ptr;
    s32 fork, tip;
    f32 length, along;

    pvars = moby->state;
    moby->pos.w = 1.0f;
    pvars->frames_left = rand_int((lightning_l20_bolt_life_min * 5 + 2) / 6, (lightning_l20_bolt_life_max * 5 + 2) / 6);
    pvars->lifetime = pvars->frames_left;
    if (level_current == 0xD5 || level_current == 0x10 || level_current == 0x14)
        length = rand_range(15.0f, 20.0f);
    else
        length = rand_range(4.0f, 8.0f);

    for (i = 0; i < 32; i++) {
        along = (f32)i / 31.0f;
        along = (0.5f - along) * length;
        /* The three points at each end get no jitter or drift. */
        if (i < 3 || i > 28) {
            qzero(&raw_points[i]);
            qzero(&raw_velocities[i]);
        } else {
            vec_random_direction_length(&raw_points[i], 0.0f, lightning_l20_bolt_jitter);
            if (level_current == 0x10 || level_current == 0xD5)
                vec_random_direction_length(&raw_velocities[i], 0.0f, 0.24000001f);
            else
                vec_random_direction_length(&raw_velocities[i], 0.0f, lightning_l20_bolt_drift_speed * 0.020000001f);
        }
        raw_points[i].w = 1.0f;
        raw_points[i].y += along;
    }

    for (j = 0; j < 32; j++) {
        if (j == 0 || j == 31) {
            copy_00336AA0(&pvars->points[j], &raw_points[j]);
            copy_00336AA0(&pvars->velocities[j], &raw_velocities[j]);
        } else {
            vec_add_ab(&tmp, &raw_points[j - 1], &raw_points[j]);
            vec_add_ab(&tmp, &tmp, &raw_points[j + 1]);
            vec_scale(&pvars->points[j], &tmp, 0.333f);
            vec_add_ba(&tmp, &raw_velocities[j - 1], &raw_velocities[j]);
            vec_add_ba(&tmp, &tmp, &raw_velocities[j + 1]);
            vec_scale(&pvars->velocities[j], &tmp, 0.333f);
        }
    }

    for (fork = 0; fork < 4; fork++) {
        if (level_current == 0xD5 || level_current == 0x10)
            vec_random_direction_length(&tmp, 1.0f, 1.0f);
        else
            vec_random_direction_length(&tmp, lightning_l20_bolt_jitter, lightning_l20_bolt_jitter);
        fork_start = (s32)rand_range((f32)fork * 6.0f, (f32)(fork + 1) * 6.0f) + 4;
        pvars->fork_start[fork] = fork_start;
        copy_00336AA0(&pvars->fork_points[0][fork], &pvars->points[fork_start]);
        copy_00336AA0(&pvars->fork_velocities[0][fork], &pvars->velocities[fork_start]);
        for (segment = 1; segment < 4; segment++) {
            vec_random_direction_length(&tmp2, 0.1f, 0.1f);
            if (level_current == 0xD5 || level_current == 0x10)
                vec_random_direction_length(&pvars->fork_velocities[segment][fork], 0.0f, 0.24000001f);
            else
                vec_random_direction_length(&pvars->fork_velocities[segment][fork], 0.0f, lightning_l20_bolt_drift_speed * 0.020000001f);
            vec_add_ab(&pvars->fork_points[segment][fork], &pvars->fork_points[segment - 1][fork], &tmp);
            vec_add_ab(&pvars->fork_points[segment][fork], &pvars->fork_points[segment][fork], &tmp2);
        }
    }

    if (vec_distance_xy(&moby->pos, final_boss_camera_position) >= 4.0f) {
        pvars->rot[2] = cuboid_table[pvars->cuboid].f78;
        pvars->rot[1] = cuboid_table[pvars->cuboid].f74;
        pvars->rot[0] = rand_angle();
        matrix_from_angles(matrix, pvars->rot);
        matrix[3] = moby->pos;
        for (point = 0; point < 32; point += 8) {
            s32 color;
            vec4_transform(&tmp, &pvars->points[point], matrix);
            tmp2 = pvars->velocities[point];
            tmp2.w = lightning_l20_spark_size;
            color = rand_below(2) ? lightning_l20_spark_texture_a : lightning_l20_spark_texture_b;
            particle_spawn_three_phase(&tmp, &tmp2, &tmp2, lightning_l20_spark_start_color, lightning_l20_spark_end_color, point >> 1, 15, ((rand_below(10) + 20) * 5 + 2) / 6, color);
        }
        for (tip = 0; tip < 2; tip++) {
            s32 color;
            vec4_transform(&tmp, &pvars->fork_points[3][tip], matrix);
            tmp2 = pvars->fork_velocities[3][tip];
            tmp2.w = lightning_l20_spark_size;
            color = rand_below(2) ? lightning_l20_spark_texture_a : lightning_l20_spark_texture_b;
            particle_spawn_three_phase(&tmp, &tmp2, &tmp2, lightning_l20_spark_start_color, lightning_l20_spark_end_color, pvars->fork_start[tip] >> 1, 15, ((rand_below(10) + 20) * 5 + 2) / 6, lightning_l20_spark_texture_b);
        }
    }
}
/* localdecomp:end func_L20_00336AA0 */
