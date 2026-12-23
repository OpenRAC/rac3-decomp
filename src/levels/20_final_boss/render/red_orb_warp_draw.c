#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/level_20.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/render/red_orb_warp_draw.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L20_003E7988 */
extern f32 vec_distance_xy(f32 *, f32 *);
extern f32 final_boss_game_camera[];
__asm__(".extern D_L20_001E2E80, 16");
extern f32 approach_float(f32 *, f32, f32);
extern f32 red_orb_warp_size;
__asm__(".extern D_L20_001DF168, 4");
extern void red_orb_warp_quad_draw(u8 *a0, f32 size);

/* Draw callback of the red energy orb: eases the warp quad's size according to the camera's flat
   distance (0 within 1 unit, 0.5 up to 2, otherwise 2) and draws it. */
void red_orb_warp_draw(u8 *moby) {
    f32 camera_distance = vec_distance_xy((f32 *)(moby + 0x10), final_boss_game_camera);

    if (camera_distance <= 2.0f && 1.0f < camera_distance) {
        approach_float(&red_orb_warp_size, 0.5f, 0.2f);
    } else if (camera_distance <= 1.0f) {
        approach_float(&red_orb_warp_size, 0.0f, 0.2f);
    } else {
        approach_float(&red_orb_warp_size, 2.0f, 0.1f);
    }
    red_orb_warp_quad_draw(moby, red_orb_warp_size);
}
/* localdecomp:end func_L20_003E7988 */

/* localdecomp:start func_L20_003E7A70 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003E5C28.c */
#include "vu0.h"

extern f32 red_orb_glow_phase;
__asm__(".extern D_L20_001DF178, 4");
extern s32 red_orb_glow_color_a;
__asm__(".extern D_L20_001DF170, 4");
extern s32 red_orb_glow_color_b;
__asm__(".extern D_L20_001DF174, 4");
extern f32 red_orb_glow_speed_min;
__asm__(".extern D_L20_001DF17C, 4");
extern f32 red_orb_glow_speed_max;
__asm__(".extern D_L20_001DF180, 4");
extern f32 red_orb_beam_width;
__asm__(".extern D_L20_001DF184, 4");
extern u32 red_orb_beam_tip_color;
__asm__(".extern D_L20_001DF188, 4");
extern u32 red_orb_beam_center_color;
__asm__(".extern D_L20_001DF18C, 4");
extern u8 final_boss_camera_position[];
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 e, f32 f, f32 g);

/* Draw callback of the red energy orb: three camera-facing glow quads with a pulsing color, and
   twelve beams from its center that turn about the line to the camera and lengthen up to 2.5
   units. */
void red_orb_glow_draw(u8 *moby) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 beam_end[4] __attribute__((aligned(16)));
    f32 beam_start[4] __attribute__((aligned(16)));
    u8 *pvars;
    s32 color;
    s32 i;
    f32 phase;
    f32 roll;

    pvars = *(u8 **)(moby + 0x68);
    color = colour_lerp(red_orb_glow_color_a, red_orb_glow_color_b, fast_sin(red_orb_glow_phase) * 0.5f + 0.5f);
    phase = angle_add(red_orb_glow_phase, rand_range(red_orb_glow_speed_min, red_orb_glow_speed_max) * 0.017453292f * 0.020000001f);
    roll = *(f32 *)pvars;
    red_orb_glow_phase = phase;
    fx_billboard(moby + 0x10, 0x43, color, 1, 2.25f, -0.1f, roll);
    fx_billboard(moby + 0x10, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -*(f32 *)(pvars + 4));
    fx_billboard(moby + 0x10, 0x4B, 0x7FFFFFFF, 3, 2.0f, 0.025f, -*(f32 *)pvars);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(to_camera, final_boss_camera_position, moby + 0x10);
        vec_rotate_axis(pvars + 0xC50 + i * 0x10, pvars + 0xC50 + i * 0x10, to_camera, *(f32 *)(pvars + 0xD10 + i * 4));
        *(f32 *)(pvars + 0x2C) = *(f32 *)(pvars + 0x2C) + 0.03f;
        if (*(f32 *)(pvars + 0x2C) > 2.5f) {
            *(f32 *)(pvars + 0x2C) = 2.5f;
        }
        vec_set_length(pvars + 0xC50 + i * 0x10, pvars + 0xC50 + i * 0x10, *(f32 *)(pvars + 0x2C));
        vec_add_ab(beam_end, pvars + 0xC50 + i * 0x10, moby + 0x10);
        *(u128_t *)beam_start = *(u128_t *)(moby + 0x10);
        fx_beam((u128_t *)beam_end, (u128_t *)beam_start, 0x12, 1, red_orb_beam_tip_color, red_orb_beam_tip_color, red_orb_beam_center_color, red_orb_beam_center_color, red_orb_beam_width, 3.0f, *(f32 *)(pvars + 0xD40));
    }
    *(f32 *)(pvars + 0xD40) = *(f32 *)(pvars + 0xD40) - rand_range(0.025f, 0.035f);
    if (*(f32 *)(pvars + 0xD40) <= -8.0f) {
        *(f32 *)(pvars + 0xD40) = *(f32 *)(pvars + 0xD40) + 8.0f;
    }
}
/* localdecomp:end func_L20_003E7A70 */

/* localdecomp:start func_L20_003E7D00 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E7D00;

typedef struct {
    f32 roll_a;                 /* 0x000 */
    f32 roll_b;                 /* 0x004 */
    u8 pad8[0xC - 0x8];
    f32 fC;                     /* 0x00C */
    u8 pad10[0x14 - 0x10];
    s16 rebuild_time;           /* 0x014 */
    s16 repeat;                 /* 0x016 */
    s16 h18;                    /* 0x018 */
    s16 h1A;                    /* 0x01A */
    s32 first_time;             /* 0x01C */
    s16 timer;                  /* 0x020 */
    s16 bolt_frames_left;       /* 0x022 */
    u8 pad24[0x2C - 0x24];
    f32 beam_length;                    /* 0x02C */
    u8 pad30[0xC50 - 0x30];
    V4_003E7D00 beams[12];      /* 0xC50 */
    f32 beam_spin[12];          /* 0xD10 */
} RedOrbPvars;

typedef struct {
    u8 pad0[0x80];
    f32 x;                      /* 0x80 */
    f32 y;                      /* 0x84 */
} RedOrbHeroView;

extern void moby_remove(void *);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern u8 *drop_missile_spawn(void *, void *, f32 *, f32, s32);
extern void red_orb_lightning_build(void *);
extern s32 timer_tick_short(void *);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_angle(void);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void rand_direction(void *, f32, f32);
extern u8 *particle_spawn_ray(void *, void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void red_orb_lightning_update(u8 *m);
extern void red_orb_lightning_draw(u8 *);
extern void red_orb_warp_draw(u8 *p);
extern void red_orb_glow_draw(u8 *a0);
extern s32 frame_counter;
extern RedOrbHeroView hero;
__asm__(".extern D_L20_001E2E00, 16");
extern s32 red_orb_lightning_draw_min_frames;
__asm__(".extern D_L20_001DF164, 4");

/* Update of the red energy orb, removed after 126 updates. Every eighth frame it fires a drop
   missile (45 damage) roughly toward the hero; it rebuilds its lightning on a timer, sheds red
   and white rays that fall into its center, and registers its draw callbacks. */
void red_orb_update(u8 *moby) {
    RedOrbPvars *pvars = *(RedOrbPvars **)(moby + 0x68);
    V4_003E7D00 pos;
    V4_003E7D00 dir;
    V4_003E7D00 aim;
    u8 *particle;
    s32 i;
    s32 j;
    s32 k;

    *(u16 *)(moby + 0x96) += 1;
    if (*(u16 *)(moby + 0x96) >= 0x7E) {
        moby_remove(moby);
        return;
    }
    if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
        pos = *(V4_003E7D00 *)(moby + 0x10);
        aim.x = fast_cos(angle_add(fast_atan2(hero.x - *(f32 *)(moby + 0x10),
                                                        hero.y - *(f32 *)(moby + 0x14)),
                                          rand_range_signed(5.0f, 25.0f) * 0.017453292f));
        aim.y = fast_sin(angle_add(fast_atan2(hero.x - *(f32 *)(moby + 0x10),
                                                        hero.y - *(f32 *)(moby + 0x14)),
                                          rand_range_signed(5.0f, 25.0f) * 0.017453292f));
        aim.z = 0.0f;
        vec_set_length(&dir, &aim, rand_range(10.0f, 15.0f) * 0.020000001f);
        class_sound_play(0x14, 0, moby, 0x1AFD);
        drop_missile_spawn(moby, &pos, &dir.x, 45.0f, 0);
    }
    pvars->roll_a = angle_add(pvars->roll_a, 0.034906588f);
    pvars->roll_b = angle_add(pvars->roll_b, 0.10471976f);
    switch (moby[0x20]) {
    case 0:
        for (i = 0; i < 12; i++) {
            pvars->beam_spin[i] = rand_range(0.017453294f, 0.05235988f);
            pvars->beam_length = 2.0f;
            pos.x = fast_cos(*(f32 *)(moby + 0xF8));
            pos.y = fast_sin(*(f32 *)(moby + 0xF8));
            pos.z = 0.0f;
            vec_sub_ba(&dir, ((f32 *)&final_boss_camera_position), moby + 0x10);
            vec_set_length(&dir, &dir, 1.0f);
            vec3_cross(&pvars->beams[i], &pos, &dir);
            vec_set_length(&pvars->beams[i], &pvars->beams[i], pvars->beam_length);
            vec_rotate_axis(&pvars->beams[i], &pvars->beams[i], &dir, rand_angle());
        }
        red_orb_lightning_build(moby);
        pvars->timer = (pvars->first_time * 5 + 2) / 6;
        moby[0x20] = 2;
        pvars->fC = 2.5f;
        pvars->h18 = 1;
        pvars->h1A = 1;
        break;
    case 2:
        if (timer_tick_short(&pvars->timer)) {
            moby[0x20] = 3;
            pvars->timer = (pvars->rebuild_time * 5 + 2) / 6;
            red_orb_lightning_build(moby);
        }
        break;
    case 3:
        if (timer_tick_short(&pvars->timer)) {
            if (pvars->repeat != 0) {
                moby[0x20] = 2;
                pvars->timer = 4;
            } else {
                pvars->timer = 4;
            }
        } else if (pvars->bolt_frames_left == 0) {
            red_orb_lightning_build(moby);
        }
        break;
    }
    for (j = 0; j < 1; j++) {
        vu0_q qx, qy, qd;

        rand_direction(&pos, 0.025f, 0.15f);
        __asm__("lqc2 %0, %1" : "=j"(qx) : "m"(*(vu0_v4 *)(moby + 0x10)));
        vec_add_ba(&pos, &pos, moby + 0x10);
        __asm__("lqc2 %0, %1" : "=j"(qy) : "m"(pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qx), "j"(qy));
        __asm__("sqc2 %1, %0" : "=m"(dir) : "j"(qd));
        vec_set_length(&dir, &dir, 0.015000001f);
        particle = particle_spawn_ray(&pos, &dir, 0xC, 3.0f);
        if (particle != 0) {
            *(u32 *)(particle + 4) = 0xFF2020FF;
        }
    }
    for (k = 0; k < 1; k++) {
        vu0_q qx, qy, qd;

        rand_direction(&pos, 0.025f, 0.15f);
        __asm__("lqc2 %0, %1" : "=j"(qx) : "m"(*(vu0_v4 *)(moby + 0x10)));
        vec_add_ba(&pos, &pos, moby + 0x10);
        __asm__("lqc2 %0, %1" : "=j"(qy) : "m"(pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qx), "j"(qy));
        __asm__("sqc2 %1, %0" : "=m"(dir) : "j"(qd));
        vec_set_length(&dir, &dir, 0.015000001f);
        particle = particle_spawn_ray(&pos, &dir, 0xC, 1.5f);
        if (particle != 0) {
            *(u32 *)(particle + 4) = 0x7FFFFFFF;
        }
    }
    draw_callback_add(red_orb_warp_draw, moby);
    draw_callback_add(red_orb_glow_draw, moby);
    if (pvars->bolt_frames_left != 0) {
        red_orb_lightning_update(moby);
        if (red_orb_lightning_draw_min_frames < pvars->bolt_frames_left) {
            draw_callback_add(red_orb_lightning_draw, moby);
        }
    }
}
/* localdecomp:end func_L20_003E7D00 */

/* localdecomp:start func_L20_003E8288 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} GreenOrbQuadPacket;
extern s32 green_orb_warp_texture;
__asm__(".extern D_L20_001DF190, 4");
extern vu0_v4 hero_gravity_down;
extern vu0_v4 billboard_quad_corners[4];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);

/* the same shape as `vidcomic_holo_shield_distort_quad_draw` */
/* The green orb's copy of `red_orb_warp_quad_draw`: draws a camera-facing quad just in front of the
   moby, then again with the screen under it as its texture. */
void green_orb_warp_quad_draw(u8 *moby, f32 size) {
    GreenOrbQuadPacket quad;
    vu0_v4 to_camera;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 position;
    vu0_v4 camera_offset;
    vu0_v4 c;               /* c, t, w: unused here; `vidcomic_holo_shield_distort_quad_draw` uses them in its */
    vu0_v4 t;               /* shrink branch, and retail's frame keeps their 0x30 bytes */
    vu0_v4 w;
    s32 i;
    s32 n;

    fx_quad_setup(&quad, green_orb_warp_texture, 1, 0x80);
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
    vec_sub_ab(&to_camera, (vu0_v4 *)final_boss_game_camera, &position);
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
    for (n = 0; n < 4; n++) {
        world_to_screen_uv(&quad.v[n], &quad.uv[n][0], &quad.uv[n][1]);
    }
    fx_quad_setup(&quad, -1, 1, 0x80);
    quad.gif = (0x8000L << 22) | 0x54;
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L20_003E8288 */

/* localdecomp:start func_L20_003E84B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E84B0;
typedef struct {
    u8 pad0[0x8];
    s32 i8;                 /* 0x08 */
    u8 padC[0x22 - 0xC];
    s16 count;              /* 0x22 */
    s32 color;              /* 0x24 */
    u8 idx[4];              /* 0x28 */
    u8 pad2C[4];
    struct {
        V4_003E84B0 pos[32];    /* +0x000 */
        V4_003E84B0 vel[32];    /* +0x200 */
        V4_003E84B0 g[8][4];    /* +0x400 */
        V4_003E84B0 rot;        /* +0x600 */
    } set[2];               /* 0x30, 0x640 */
} S_003E84B0;

extern s32 green_orb_bolt_life_min;
__asm__(".extern D_L20_001DF200, 4");
extern s32 green_orb_bolt_life_max;
__asm__(".extern D_L20_001DF204, 4");
extern f32 green_orb_bolt_jitter;
__asm__(".extern D_L20_001DF1D8, 4");
extern f32 green_orb_bolt_drift_speed;
__asm__(".extern D_L20_001DF1DC, 4");
extern f32 green_orb_spark_size;
__asm__(".extern D_L20_001DF1F0, 4");
extern s32 green_orb_spark_texture_a;
__asm__(".extern D_L20_001DF1F8, 4");
extern s32 green_orb_spark_texture_b;
__asm__(".extern D_L20_001DF1FC, 4");
extern s32 green_orb_spark_start_color;
__asm__(".extern D_L20_001DF1E4, 4");
extern s32 green_orb_spark_end_color;
__asm__(".extern D_L20_001DF1E8, 4");
extern u8 final_boss_camera_position[];
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(f32 *, f32 *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 rand_below(s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one quadword vector. */
static __inline__ void vcopy_003E84B0(V4_003E84B0 *dst, V4_003E84B0 *src)
{
    *(vu0_q *)dst = *(vu0_q *)src;
}

/* the two-set version of `obani_trooper_shot_build_arc` */
/* The green orb's copy of `red_orb_lightning_build`: makes two jagged, smoothed 32-point bolts with four
   branches each in the pvars, and spawns particles along them when the orb is at least 4 units
   from the camera. */
void green_orb_lightning_build(u8 *moby) {
    V4_003E84B0 points[32];
    V4_003E84B0 drifts[32];
    S_003E84B0 *pvars;
    s32 life_min;
    s32 life_max;
    s32 life;
    f32 height;
    f32 offset_y;
    s32 i;
    s32 j0;
    s32 j1;
    s32 branch_index;
    s32 link;
    s32 branch_index_2;
    s32 link_2;
    s32 point_index;
    s32 branch;
    s32 point_index_2;
    s32 branch_2;

    life_min = (green_orb_bolt_life_min * 5 + 2) / 6;
    life_max = (green_orb_bolt_life_max * 5 + 2) / 6;
    *(f32 *)(moby + 0x1C) = 1.0f;
    pvars = *(S_003E84B0 **)(moby + 0x68);
    life = rand_int(life_min, life_max);
    pvars->i8 = (s16)life;
    pvars->count = life;
    height = rand_range(4.0f, 5.0f);
    for (i = 0; i < 32; i++) {
        offset_y = (f32)i / 31.0f;
        offset_y = (0.5f - offset_y) * height;
        if (i < 3 || i > 28) {
            qzero(&points[i]);
            qzero(&drifts[i]);
        } else {
            vec_random_direction_length(&points[i], 0.0f, green_orb_bolt_jitter);
            vec_random_direction_length(&drifts[i], 0.0f, green_orb_bolt_drift_speed * 0.020000001f);
        }
        points[i].w = 1.0f;
        points[i].y += offset_y;
    }
    for (j0 = 0; j0 < 32; j0++) {
        V4_003E84B0 t;

        if (j0 == 0 || j0 == 31) {
            vcopy_003E84B0(&pvars->set[0].pos[j0], &points[j0]);
            vcopy_003E84B0(&pvars->set[0].vel[j0], &drifts[j0]);
        } else {
            vec_add_ab(&t, &points[j0 - 1], &points[j0]);
            vec_add_ab(&t, &t, &points[j0 + 1]);
            vec_scale(&pvars->set[0].pos[j0], &t, 0.333f);
            vec_add_ba(&t, &drifts[j0 - 1], &drifts[j0]);
            vec_add_ba(&t, &t, &drifts[j0 + 1]);
            vec_scale(&pvars->set[0].vel[j0], &t, 0.333f);
        }
    }
    for (j1 = 0; j1 < 32; j1++) {
        V4_003E84B0 t;

        if (j1 == 0 || j1 == 31) {
            vcopy_003E84B0(&pvars->set[1].pos[j1], &points[j1]);
            vcopy_003E84B0(&pvars->set[1].vel[j1], &drifts[j1]);
        } else {
            vec_add_ab(&t, &points[j1 - 1], &points[j1]);
            vec_add_ab(&t, &t, &points[j1 + 1]);
            vec_scale(&pvars->set[1].pos[j1], &t, 0.333f);
            vec_add_ba(&t, &drifts[j1 - 1], &drifts[j1]);
            vec_add_ba(&t, &t, &drifts[j1 + 1]);
            vec_scale(&pvars->set[1].vel[j1], &t, 0.333f);
        }
    }
    {
        /* scratch vectors of the grids and of set 0's bolt (C++ block scope: freed for set 1's) */
        V4_003E84B0 t;
        V4_003E84B0 u;

        {
            for (branch_index = 0; branch_index < 4; branch_index++) {
                s32 k;

                vec_random_direction_length(&t, green_orb_bolt_jitter, green_orb_bolt_jitter);
                k = (s32)rand_range((f32)branch_index * 6.0f, (f32)(branch_index + 1) * 6.0f) + 4;
                pvars->idx[branch_index] = k;
                vcopy_003E84B0(&pvars->set[0].g[0][branch_index], &pvars->set[0].pos[k]);
                vcopy_003E84B0(&pvars->set[0].g[4][branch_index], &pvars->set[0].vel[k]);
                for (link = 1; link < 4; link++) {
                    vec_random_direction_length(&u, 0.1f, 0.1f);
                    vec_random_direction_length(&pvars->set[0].g[link + 4][branch_index], 0.0f, green_orb_bolt_drift_speed * 0.020000001f);
                    vec_add_ab(&pvars->set[0].g[link][branch_index], &pvars->set[0].g[link - 1][branch_index], &t);
                    vec_add_ab(&pvars->set[0].g[link][branch_index], &pvars->set[0].g[link][branch_index], &u);
                }
            }
            for (branch_index_2 = 0; branch_index_2 < 4; branch_index_2++) {
                s32 k;

                vec_random_direction_length(&t, green_orb_bolt_jitter, green_orb_bolt_jitter);
                k = (s32)rand_range((f32)branch_index_2 * 6.0f, (f32)(branch_index_2 + 1) * 6.0f) + 4;
                pvars->idx[branch_index_2] = k;
                vcopy_003E84B0(&pvars->set[1].g[0][branch_index_2], &pvars->set[1].pos[k]);
                vcopy_003E84B0(&pvars->set[1].g[4][branch_index_2], &pvars->set[1].vel[k]);
                for (link_2 = 1; link_2 < 4; link_2++) {
                    vec_random_direction_length(&u, 0.1f, 0.1f);
                    vec_random_direction_length(&pvars->set[1].g[link_2 + 4][branch_index_2], 0.0f, green_orb_bolt_drift_speed * 0.020000001f);
                    vec_add_ab(&pvars->set[1].g[link_2][branch_index_2], &pvars->set[1].g[link_2 - 1][branch_index_2], &t);
                    vec_add_ab(&pvars->set[1].g[link_2][branch_index_2], &pvars->set[1].g[link_2][branch_index_2], &u);
                }
            }
        }
        if (vec_distance_xy((f32 *)(moby + 0x10), (f32 *)final_boss_camera_position) >= 4.0f) {
            V4_003E84B0 m[4];

            pvars->set[0].rot.z = *(f32 *)(moby + 0xF8);
            pvars->set[0].rot.y = *(f32 *)(moby + 0xF4);
            pvars->set[0].rot.y += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
            pvars->set[0].rot.x = rand_angle();
            matrix_from_angles(m, &pvars->set[0].rot);
            m[3] = *(V4_003E84B0 *)(moby + 0x10);
            for (point_index = 0; point_index < 32; point_index += 8) {
                s32 color;

                vec4_transform(&t, &pvars->set[0].pos[point_index], m);
                vcopy_003E84B0(&u, &pvars->set[0].vel[point_index]);
                u.w = green_orb_spark_size;
                color = rand_below(2) ? green_orb_spark_texture_a : green_orb_spark_texture_b;
                particle_spawn_three_phase(&t, &u, &u, green_orb_spark_start_color, green_orb_spark_end_color, point_index >> 1, 15,
                                  ((rand_below(10) + 20) * 5 + 2) / 6, color);
            }
            for (branch = 0; branch < 2; branch++) {
                s32 color;

                vec4_transform(&t, &pvars->set[0].g[3][branch], m);
                vcopy_003E84B0(&u, &pvars->set[0].g[7][branch]);
                u.w = green_orb_spark_size;
                color = rand_below(2) ? green_orb_spark_texture_a : green_orb_spark_texture_b;   /* unused: branches pass `green_orb_spark_texture_b` */
                particle_spawn_three_phase(&t, &u, &u, green_orb_spark_start_color, green_orb_spark_end_color, pvars->idx[branch] >> 1, 15,
                                  ((rand_below(10) + 20) * 5 + 2) / 6, green_orb_spark_texture_b);
            }
        }
    }
    if (vec_distance_xy((f32 *)(moby + 0x10), (f32 *)final_boss_camera_position) >= 4.0f) {
        V4_003E84B0 m[4];
        V4_003E84B0 t;
        V4_003E84B0 u;

        pvars->set[1].rot.z = *(f32 *)(moby + 0xF8);
        pvars->set[1].rot.y = *(f32 *)(moby + 0xF4);
        pvars->set[1].rot.y += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
        pvars->set[1].rot.x = rand_angle();
        matrix_from_angles(m, &pvars->set[1].rot);
        m[3] = *(V4_003E84B0 *)(moby + 0x10);
        for (point_index_2 = 0; point_index_2 < 32; point_index_2 += 8) {
            s32 color;

            vec4_transform(&t, &pvars->set[1].pos[point_index_2], m);
            vcopy_003E84B0(&u, &pvars->set[1].vel[point_index_2]);
            u.w = green_orb_spark_size;
            color = rand_below(2) ? green_orb_spark_texture_a : green_orb_spark_texture_b;
            particle_spawn_three_phase(&t, &u, &u, green_orb_spark_start_color, green_orb_spark_end_color, point_index_2 >> 1, 15,
                              ((rand_below(10) + 20) * 5 + 2) / 6, color);
        }
        for (branch_2 = 0; branch_2 < 2; branch_2++) {
            s32 color;

            vec4_transform(&t, &pvars->set[1].g[3][branch_2], m);
            vcopy_003E84B0(&u, &pvars->set[1].g[7][branch_2]);
            u.w = green_orb_spark_size;
            color = rand_below(2) ? green_orb_spark_texture_a : green_orb_spark_texture_b;   /* unused: branches pass `green_orb_spark_texture_b` */
            particle_spawn_three_phase(&t, &u, &u, green_orb_spark_start_color, green_orb_spark_end_color, pvars->idx[branch_2] >> 1, 15,
                              ((rand_below(10) + 20) * 5 + 2) / 6, green_orb_spark_texture_b);
        }
    }
}
/* localdecomp:end func_L20_003E84B0 */

/* localdecomp:start func_L20_003E8E68 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E8E68;
typedef struct {
    u8 pad0[0x8];
    s32 i8;                 /* 0x08 */
    u8 padC[0x22 - 0xC];
    s16 count;              /* 0x22 */
    s32 color;              /* 0x24 */
    u8 idx[4];              /* 0x28 */
    u8 pad2C[4];
    struct {
        V4_003E8E68 v[64];      /* +0x000: 4..26 positions, 36..58 velocities */
        V4_003E8E68 sel[4];     /* +0x400 */
        V4_003E8E68 g[7][4];    /* +0x440 */
        u8 pad600[0x10];
    } set[2];               /* 0x30, 0x640 */
} S_003E8E68;

extern s32 colour_lerp(s32, s32, f32);
extern s32 green_orb_bolt_fade_mid_frames;
__asm__(".extern D_L20_001DF208, 4");
extern s32 green_orb_bolt_fade_end_frames;
__asm__(".extern D_L20_001DF20C, 4");
extern s32 green_orb_bolt_color_start;
__asm__(".extern D_L20_001DF1AC, 4");
extern s32 green_orb_bolt_color_mid;
__asm__(".extern D_L20_001DF1B0, 4");
extern s32 green_orb_bolt_color_end;
__asm__(".extern D_L20_001DF1B4, 4");

/* Advances lightning bolt set `set_index` one frame: counts the shared frame counter down, moves
   the bolt and branch points by their drift and records where each branch starts. Does nothing
   once the counter is 0. */
static __inline__ void step_003E8E68(S_003E8E68 *pvars, s32 set_index) {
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
            V4_003E8E68 *c = (V4_003E8E68 *)(i * 16 + (u32)pvars) + set_index * 0x61;
            for (k = 0; k < 3; k++) {
                vec_add_ab(&c[0x47 + k * 4], &c[0x47 + k * 4], &c[0x57 + k * 4]);
            }
        }
        for (j = 0; j < 4; j++) {
            pvars->set[set_index].sel[j] = ((V4_003E8E68 *)(pvars->idx[j] * 16 + (u32)pvars) + set_index * 0x61)[3];
        }
    }
}

/* Advances both lightning bolts and fades their color according to the frames left, ending at 0.
   Each of the two steps counts the frame counter down, so it falls by two a call. */
void green_orb_lightning_update(u8 *moby) {
    S_003E8E68 *pvars = *(S_003E8E68 **)(moby + 0x68);

    step_003E8E68(pvars, 0);
    if (green_orb_bolt_fade_mid_frames < pvars->count) {
        pvars->color = colour_lerp(green_orb_bolt_color_mid, green_orb_bolt_color_start,
                                 (f32)(pvars->count - green_orb_bolt_fade_mid_frames) / (f32)(pvars->i8 - green_orb_bolt_fade_mid_frames));
    } else if (green_orb_bolt_fade_end_frames < pvars->count) {
        pvars->color = colour_lerp(green_orb_bolt_color_end, green_orb_bolt_color_mid,
                                 (f32)(pvars->count - green_orb_bolt_fade_end_frames) / (f32)(green_orb_bolt_fade_mid_frames - green_orb_bolt_fade_end_frames));
    } else {
        pvars->color = 0;
    }
    step_003E8E68(pvars, 1);
}
/* localdecomp:end func_L20_003E8E68 */
