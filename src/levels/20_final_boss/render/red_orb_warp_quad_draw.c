#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L20_003E6150 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} RedOrbWarpQuad;
extern f32 final_boss_game_camera[];
__asm__(".extern D_L20_001E2E80, 16");
extern vu0_v4 hero_gravity_down;
extern vu0_v4 billboard_quad_corners[4];
extern s32 red_orb_warp_texture;
__asm__(".extern D_L20_001DF0E8, 4");
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);

/* from rac3's `vidcomic_holo_shield_distort_quad_draw` */
/* Draws a camera-facing quad of the given size just in front of the moby, then draws it again
   with the screen under it as its texture, probably to warp the view around the orb. to_camera,
   side, up and position are the rows of its matrix. */
void red_orb_warp_quad_draw(u8 *moby, f32 size) {
    RedOrbWarpQuad quad;
    vu0_v4 to_camera;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 position;
    vu0_v4 camera_offset;
    vu0_v4 c[3];
    s32 i;
    s32 j;

    fx_quad_setup(&quad, red_orb_warp_texture, 1, 0x80);
    quad.gif = (0x8000L << 24) | 0x4A;
    position = *(vu0_v4 *)(moby + 0x10);
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    vec_sub_ab(&to_camera, final_boss_game_camera, &position);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    vec3_cross(&side, &to_camera, &hero_gravity_down);
    vec_set_length(&side, &side, 1.0f);
    vec3_cross(&up, &side, &to_camera);
    vec_scale(&camera_offset, &to_camera, 0.05f);
    vec_add_ab(&position, &position, &camera_offset);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&quad.v[i], &quad.v[i], &to_camera);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&quad, 0, 0);
    for (j = 0; j < 4; j++) {
        world_to_screen_uv(&quad.v[j], &quad.uv[j][0], &quad.uv[j][1]);
    }
    fx_quad_setup(&quad, -1, 1, 0x80);
    quad.gif = (0x8000L << 22) | 0x54;
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L20_003E6150 */

/* localdecomp:start func_L20_003E6378 */
/* `red_orb_lightning_build`: builds the final boss's two lightning bolts (32 smoothed points each, plus
 * four branches of eight points) and spawns the
 * bolt effects (`particle_spawn_three_phase`) along them when the moby is at least 4 units from
 * `final_boss_camera_position`.
 * Matching notes: one counter variable per loop and a body-local n (C++ for-scope locals); every
 * vector copy goes through the inline assignment cp_003E6378; the branch loops count m from 1;
 * the second spawn loop of each set picks a colour it never uses (retail calls rand(2) there and
 * drops the result), and the moby position copies into w/y are never read (retail stores them).
 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E6378;
typedef struct {
    V4_003E6378 v[64];      /* +0x000: 0..31 positions, 32..63 velocities */
    V4_003E6378 w[8][4];    /* +0x400: four branches of eight points; 0..3 positions, 4..7 velocities */
    V4_003E6378 ang;        /* +0x600 */
} RedOrbBoltSet;
typedef struct {
    u8 pad0[0x8];
    s32 i8;                 /* 0x08 */
    u8 padC[0x22 - 0xC];
    s16 count;              /* 0x22 */
    s32 color;              /* 0x24 */
    u8 idx[4];              /* 0x28 */
    u8 pad2C[4];
    RedOrbBoltSet set[2];    /* 0x30, 0x640 */
} RedOrbBoltVars;

extern s32 red_orb_bolt_life_min;
__asm__(".extern D_L20_001DF158, 4");
extern s32 red_orb_bolt_life_max;
__asm__(".extern D_L20_001DF15C, 4");
extern f32 red_orb_bolt_jitter;
__asm__(".extern D_L20_001DF130, 4");
extern f32 red_orb_bolt_drift_speed;
__asm__(".extern D_L20_001DF134, 4");
extern f32 red_orb_spark_size;
__asm__(".extern D_L20_001DF148, 4");
extern s32 red_orb_spark_texture_a;
__asm__(".extern D_L20_001DF150, 4");
extern s32 red_orb_spark_texture_b;
__asm__(".extern D_L20_001DF154, 4");
extern s32 red_orb_spark_start_color;
__asm__(".extern D_L20_001DF13C, 4");
extern s32 red_orb_spark_end_color;
__asm__(".extern D_L20_001DF140, 4");
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void matrix_from_angles(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern f32 vec_distance_xy(f32 *, f32 *);
extern u8 final_boss_camera_position[];
__asm__(".extern D_L20_001E2E00, 16");

/* the vector class's assignment (an inline operator= in the original C++): *d = *p */
static __inline__ void cp_003E6378(V4_003E6378 *dst, V4_003E6378 *src) {
    *dst = *src;
}

void red_orb_lightning_build(void *moby_ptr) {
    u8 *moby = moby_ptr;
    RedOrbBoltVars *pvars;
    V4_003E6378 points[32];    /* the bolt's 32 points */
    V4_003E6378 drifts[32];    /* and their drift */
    V4_003E6378 t;
    V4_003E6378 r;
    V4_003E6378 x;
    V4_003E6378 y;
    V4_003E6378 z;
    V4_003E6378 w;
    f32 height;

    {
        s32 lo = (red_orb_bolt_life_min * 5 + 2) / 6;
        s32 hi = (red_orb_bolt_life_max * 5 + 2) / 6;

        *(f32 *)(moby + 0x1C) = 1.0f;
        pvars = *(RedOrbBoltVars **)(moby + 0x68);
        pvars->i8 = pvars->count = rand_int(lo, hi);
    }
    height = rand_range(4.0f, 5.0f);
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            f32 d = i / 31.0f;

            d = (0.5f - d) * height;

            if (i < 3 || i > 28) {
                qzero(&points[i]);
                qzero(&drifts[i]);
            } else {
                vec_random_direction_length(&points[i], 0.0f, red_orb_bolt_jitter);
                vec_random_direction_length(&drifts[i], 0.0f, red_orb_bolt_drift_speed * 0.020000001f);
            }
            points[i].w = 1.0f;
            points[i].y += d;
        }
    }
    {
        s32 j;

        for (j = 0; j < 32; j++) {
            if (j == 0 || j == 31) {
                cp_003E6378(&pvars->set[0].v[j], &points[j]);
                cp_003E6378(&pvars->set[0].v[j + 32], &drifts[j]);
            } else {
                vec_add_ab(&t, &points[j - 1], &points[j]);
                vec_add_ab(&t, &t, &points[j + 1]);
                vec_scale(&pvars->set[0].v[j], &t, 0.333f);
                vec_add_ba(&t, &drifts[j - 1], &drifts[j]);
                vec_add_ba(&t, &t, &drifts[j + 1]);
                vec_scale(&pvars->set[0].v[j + 32], &t, 0.333f);
            }
        }
    }
    {
        s32 j;

        for (j = 0; j < 32; j++) {
            if (j == 0 || j == 31) {
                cp_003E6378(&pvars->set[1].v[j], &points[j]);
                cp_003E6378(&pvars->set[1].v[j + 32], &drifts[j]);
            } else {
                vec_add_ab(&t, &points[j - 1], &points[j]);
                vec_add_ab(&t, &t, &points[j + 1]);
                vec_scale(&pvars->set[1].v[j], &t, 0.333f);
                vec_add_ba(&t, &drifts[j - 1], &drifts[j]);
                vec_add_ba(&t, &t, &drifts[j + 1]);
                vec_scale(&pvars->set[1].v[j + 32], &t, 0.333f);
            }
        }
    }
    {
        s32 k;

        for (k = 0; k < 4; k++) {
            s32 n;

            vec_random_direction_length(&t, red_orb_bolt_jitter, red_orb_bolt_jitter);
            n = (s32)rand_range(k * 6.0f, (k + 1) * 6.0f) + 4;
            pvars->idx[k] = n;
            cp_003E6378(&pvars->set[0].w[0][k], &pvars->set[0].v[n]);
            cp_003E6378(&pvars->set[0].w[4][k], &pvars->set[0].v[n + 32]);
            {
                s32 m;

                for (m = 1; m < 4; m++) {
                    vec_random_direction_length(&r, 0.1f, 0.1f);
                    vec_random_direction_length(&pvars->set[0].w[m + 4][k], 0.0f, red_orb_bolt_drift_speed * 0.020000001f);
                    vec_add_ab(&pvars->set[0].w[m][k], &pvars->set[0].w[m - 1][k], &t);
                    vec_add_ba(&pvars->set[0].w[m][k], &pvars->set[0].w[m][k], &r);
                }
            }
        }
    }
    {
        s32 l;

        for (l = 0; l < 4; l++) {
            s32 n;

            vec_random_direction_length(&t, red_orb_bolt_jitter, red_orb_bolt_jitter);
            n = (s32)rand_range(l * 6.0f, (l + 1) * 6.0f) + 4;
            pvars->idx[l] = n;
            cp_003E6378(&pvars->set[1].w[0][l], &pvars->set[1].v[n]);
            cp_003E6378(&pvars->set[1].w[4][l], &pvars->set[1].v[n + 32]);
            {
                s32 m;

                for (m = 1; m < 4; m++) {
                    vec_random_direction_length(&r, 0.1f, 0.1f);
                    vec_random_direction_length(&pvars->set[1].w[m + 4][l], 0.0f, red_orb_bolt_drift_speed * 0.020000001f);
                    vec_add_ab(&pvars->set[1].w[m][l], &pvars->set[1].w[m - 1][l], &t);
                    vec_add_ba(&pvars->set[1].w[m][l], &pvars->set[1].w[m][l], &r);
                }
            }
        }
    }
    if (vec_distance_xy((f32 *)(moby + 0x10), (f32 *)final_boss_camera_position) >= 4.0f) {
        pvars->set[0].ang.z = *(f32 *)(moby + 0xF8);
        pvars->set[0].ang.y = *(f32 *)(moby + 0xF4);
        pvars->set[0].ang.y += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
        pvars->set[0].ang.x = rand_angle();
        /* x, y, z and w are the four rows of the matrix; w is the moby's position. */
        matrix_from_angles(&x, &pvars->set[0].ang);
        cp_003E6378(&w, (V4_003E6378 *)(moby + 0x10));
        {
            s32 i;

            for (i = 0; i < 32; i += 8) {
                s32 color;

                vec4_transform(&t, &pvars->set[0].v[i], &x);
                cp_003E6378(&r, &pvars->set[0].v[i + 32]);
                r.w = red_orb_spark_size;
                color = rand_below(2) ? red_orb_spark_texture_a : red_orb_spark_texture_b;
                particle_spawn_three_phase(&t, &r, &r, red_orb_spark_start_color, red_orb_spark_end_color, i >> 1, 15,
                                  ((rand_below(10) + 20) * 5 + 2) / 6, color);
            }
        }
        {
            s32 m;

            for (m = 0; m < 2; m++) {
                s32 color;

                vec4_transform(&t, &pvars->set[0].w[3][m], &x);
                cp_003E6378(&r, &pvars->set[0].w[7][m]);
                r.w = red_orb_spark_size;
                color = rand_below(2) ? red_orb_spark_texture_a : red_orb_spark_texture_b;
                particle_spawn_three_phase(&t, &r, &r, red_orb_spark_start_color, red_orb_spark_end_color, pvars->idx[m] >> 1, 15,
                                  ((rand_below(10) + 20) * 5 + 2) / 6, red_orb_spark_texture_b);
            }
        }
    }
    if (vec_distance_xy((f32 *)(moby + 0x10), (f32 *)final_boss_camera_position) >= 4.0f) {
        pvars->set[1].ang.z = *(f32 *)(moby + 0xF8);
        pvars->set[1].ang.y = *(f32 *)(moby + 0xF4);
        pvars->set[1].ang.y += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
        pvars->set[1].ang.x = rand_angle();
        /* Here t, r, x and y are the four rows of the matrix. */
        matrix_from_angles(&t, &pvars->set[1].ang);
        cp_003E6378(&y, (V4_003E6378 *)(moby + 0x10));
        {
            s32 i;

            for (i = 0; i < 32; i += 8) {
                s32 color;

                vec4_transform(&z, &pvars->set[1].v[i], &t);
                cp_003E6378(&w, &pvars->set[1].v[i + 32]);
                w.w = red_orb_spark_size;
                color = rand_below(2) ? red_orb_spark_texture_a : red_orb_spark_texture_b;
                particle_spawn_three_phase(&z, &w, &w, red_orb_spark_start_color, red_orb_spark_end_color, i >> 1, 15,
                                  ((rand_below(10) + 20) * 5 + 2) / 6, color);
            }
        }
        {
            s32 m;

            for (m = 0; m < 2; m++) {
                s32 color;

                vec4_transform(&z, &pvars->set[1].w[3][m], &t);
                cp_003E6378(&w, &pvars->set[1].w[7][m]);
                w.w = red_orb_spark_size;
                color = rand_below(2) ? red_orb_spark_texture_a : red_orb_spark_texture_b;
                particle_spawn_three_phase(&z, &w, &w, red_orb_spark_start_color, red_orb_spark_end_color, pvars->idx[m] >> 1, 15,
                                  ((rand_below(10) + 20) * 5 + 2) / 6, red_orb_spark_texture_b);
            }
        }
    }
}
/* localdecomp:end func_L20_003E6378 */

/* localdecomp:start func_L20_003E6D30 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E6D30;
typedef struct {
    u8 pad0[0x8];
    s32 i8;                 /* 0x08 */
    u8 padC[0x22 - 0xC];
    s16 count;              /* 0x22 */
    s32 color;              /* 0x24 */
    u8 idx[4];              /* 0x28 */
    u8 pad2C[4];
    struct {
        V4_003E6D30 v[64];      /* +0x000: 4..26 positions, 36..58 velocities */
        V4_003E6D30 sel[4];     /* +0x400 */
        V4_003E6D30 g[7][4];    /* +0x440 */
        u8 pad600[0x10];
    } set[2];               /* 0x30, 0x640 */
} S_003E6D30;

extern s32 colour_lerp(s32, s32, f32);
extern s32 red_orb_bolt_fade_mid_frames;
__asm__(".extern D_L20_001DF160, 4");
extern s32 red_orb_lightning_draw_min_frames;
__asm__(".extern D_L20_001DF164, 4");
extern s32 red_orb_bolt_color_start;
__asm__(".extern D_L20_001DF104, 4");
extern s32 red_orb_bolt_color_mid;
__asm__(".extern D_L20_001DF108, 4");
extern s32 red_orb_bolt_color_end;
__asm__(".extern D_L20_001DF10C, 4");

/* Advances lightning bolt set `set_index` one frame: counts the shared frame counter down, moves
   the bolt and branch points by their drift and records where each branch starts. Does nothing
   once the counter is 0. */
static __inline__ void step_003E6D30(S_003E6D30 *pvars, s32 set_index) {
    if (pvars->count != 0) {
        s32 k;
        s32 i;
        s32 j;

        pvars->count--;
        for (k = 0; k < 23; k++) {
            vec_add_ab(&pvars->set[set_index].v[k + 4], &pvars->set[set_index].v[k + 4], &pvars->set[set_index].v[k + 36]);
        }
        for (i = 0; i < 4.0f; i++) {
            /* column i of the grid, addressed from the block base as an integer */
            V4_003E6D30 *c = (V4_003E6D30 *)(i * 16 + (u32)pvars) + set_index * 0x61;
            for (k = 0; k < 3; k++) {
                vec_add_ab(&c[0x47 + k * 4], &c[0x47 + k * 4], &c[0x57 + k * 4]);
            }
        }
        for (j = 0; j < 4; j++) {
            pvars->set[set_index].sel[j] = ((V4_003E6D30 *)(pvars->idx[j] * 16 + (u32)pvars) + set_index * 0x61)[3];
        }
    }
}

/* Advances both lightning bolts and fades their color according to the frames left, ending at 0.
   Each of the two steps counts the frame counter down, so it falls by two a call. */
void red_orb_lightning_update(u8 *moby) {
    S_003E6D30 *pvars = *(S_003E6D30 **)(moby + 0x68);

    step_003E6D30(pvars, 0);
    if (red_orb_bolt_fade_mid_frames < pvars->count) {
        pvars->color = colour_lerp(red_orb_bolt_color_mid, red_orb_bolt_color_start,
                                 (f32)(pvars->count - red_orb_bolt_fade_mid_frames) / (f32)(pvars->i8 - red_orb_bolt_fade_mid_frames));
    } else if (red_orb_lightning_draw_min_frames < pvars->count) {
        pvars->color = colour_lerp(red_orb_bolt_color_end, red_orb_bolt_color_mid,
                                 (f32)(pvars->count - red_orb_lightning_draw_min_frames) / (f32)(red_orb_bolt_fade_mid_frames - red_orb_lightning_draw_min_frames));
    } else {
        pvars->color = 0;
    }
    step_003E6D30(pvars, 1);
}
/* localdecomp:end func_L20_003E6D30 */
