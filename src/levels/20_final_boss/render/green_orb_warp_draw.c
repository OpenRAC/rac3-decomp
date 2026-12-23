#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct GreenOrbGlowVarsUs {
    f32 roll_a;
    f32 roll_b;
    u8 pad8[0x2C - 0x8];
    f32 beam_length;
    u8 pad30[0xC50 - 0x30];
    vu0_v4 beams[12];
    f32 beam_spin[12];
    f32 beam_scroll;
} GreenOrbGlowVarsUs;

/* localdecomp:start func_L20_003E9AC0 */
extern f32 vec_distance_xy(f32 *, f32 *);
extern f32 final_boss_game_camera[];
__asm__(".extern D_L20_001E2E80, 16");
extern f32 approach_float(f32 *, f32, f32);
extern f32 green_orb_warp_size;
__asm__(".extern D_L20_001DF210, 4");
extern void green_orb_warp_quad_draw(u8 *a0, f32 size);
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
extern f32 green_orb_glow_pulse_angle;
__asm__(".extern D_L20_001DF220, 4");
extern s32 green_orb_glow_color_a;
__asm__(".extern D_L20_001DF218, 4");
extern s32 green_orb_glow_color_b;
__asm__(".extern D_L20_001DF21C, 4");
extern f32 green_orb_glow_pulse_rate_min;
__asm__(".extern D_L20_001DF224, 4");
extern f32 green_orb_glow_pulse_rate_max;
__asm__(".extern D_L20_001DF228, 4");
extern f32 green_orb_beam_width;
__asm__(".extern D_L20_001DF22C, 4");
extern u32 green_orb_beam_color_a;
__asm__(".extern D_L20_001DF230, 4");
extern u32 green_orb_beam_color_b;
__asm__(".extern D_L20_001DF234, 4");
extern f32 green_orb_blast_max_radius;
__asm__(".extern D_L20_001DF23C, 4");
extern f32 green_orb_blast_grow_speed;
__asm__(".extern D_L20_001DF240, 4");
extern s32 final_boss_zero_vector;
__asm__(".extern D_L20_001D66B0, 16");
extern void draw_callback2_add(void (*)(void *), void *);

/* Draw callback of the green energy orb: eases the warp quad's size according to the camera's
   flat distance (0 within 1 unit, 0.5 up to 2, otherwise 2) and draws it. */
void green_orb_warp_draw(u8 *moby) {
    f32 camera_distance = vec_distance_xy((f32 *)(moby + 0x10), final_boss_game_camera);
    if (camera_distance <= 2.0f && 1.0f < camera_distance) {
        approach_float(&green_orb_warp_size, 0.5f, 0.2f);
    } else if (camera_distance <= 1.0f) {
        approach_float(&green_orb_warp_size, 0.0f, 0.2f);
    } else {
        approach_float(&green_orb_warp_size, 2.0f, 0.1f);
    }
    green_orb_warp_quad_draw(moby, green_orb_warp_size);
}
/* localdecomp:end func_L20_003E9AC0 */

/* localdecomp:start func_L20_003E9BA8 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003E7C98.c */
#include "vu0.h"

extern f32 green_orb_glow_pulse_angle;
__asm__(".extern D_L20_001DF220, 4");
extern s32 green_orb_glow_color_a;
__asm__(".extern D_L20_001DF218, 4");
extern s32 green_orb_glow_color_b;
__asm__(".extern D_L20_001DF21C, 4");
extern f32 green_orb_glow_pulse_rate_min;
__asm__(".extern D_L20_001DF224, 4");
extern f32 green_orb_glow_pulse_rate_max;
__asm__(".extern D_L20_001DF228, 4");
extern f32 green_orb_beam_width;
__asm__(".extern D_L20_001DF22C, 4");
extern u32 green_orb_beam_color_a;
__asm__(".extern D_L20_001DF230, 4");
extern u32 green_orb_beam_color_b;
__asm__(".extern D_L20_001DF234, 4");
extern u8 final_boss_camera_position[];
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 e, f32 f, f32 g);

/* Draw callback of the green energy orb: three camera-facing glow quads with a pulsing color,
   and twelve beams from its center that turn about the line to the camera and lengthen up to 2.5
   units. */
void green_orb_glow_draw(u8 *moby) {
    vu0_v4 to_camera;
    vu0_v4 beam_end;
    vu0_v4 beam_start;
    GreenOrbGlowVarsUs *pvars;
    s32 i;
    s32 color;

    pvars = *(GreenOrbGlowVarsUs **)(moby + 0x68);
    color = colour_lerp(green_orb_glow_color_a, green_orb_glow_color_b, fast_sin(green_orb_glow_pulse_angle) * 0.5f + 0.5f);
    green_orb_glow_pulse_angle = angle_add(green_orb_glow_pulse_angle, rand_range(green_orb_glow_pulse_rate_min, green_orb_glow_pulse_rate_max) * 0.017453292f * 0.020000001f);
    fx_billboard(moby + 0x10, 0x43, color, 1, 2.25f, -0.1f, pvars->roll_a);
    fx_billboard(moby + 0x10, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -pvars->roll_b);
    fx_billboard(moby + 0x10, 0x4B, 0xDFFFFFFF, 3, 2.0f, 0.025f, -pvars->roll_a);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(&to_camera, &final_boss_camera_position, moby + 0x10);
        vec_rotate_axis(&pvars->beams[i], &pvars->beams[i], &to_camera, pvars->beam_spin[i]);
        pvars->beam_length = pvars->beam_length + 0.03f;
        if (pvars->beam_length > 2.5f) {
            pvars->beam_length = 2.5f;
        }
        vec_set_length(&pvars->beams[i], &pvars->beams[i], pvars->beam_length);
        vec_add_ab(&beam_end, &pvars->beams[i], moby + 0x10);
        beam_start = *(vu0_v4 *)(moby + 0x10);
        fx_beam(&beam_end, &beam_start, 0x12, 1, green_orb_beam_color_a, green_orb_beam_color_a, green_orb_beam_color_b, green_orb_beam_color_b, green_orb_beam_width, 3.0f, pvars->beam_scroll);
    }
    pvars->beam_scroll = pvars->beam_scroll - rand_range(0.025f, 0.035f);
    if (pvars->beam_scroll <= -8.0f) {
        pvars->beam_scroll = pvars->beam_scroll + 8.0f;
    }
}
/* localdecomp:end func_L20_003E9BA8 */

/* localdecomp:start func_L20_003E9E38 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E9E38;

typedef struct {
    f32 roll_a;                     /* 0x000 */
    f32 roll_b;                     /* 0x004 */
    u8 pad8[0xC - 0x8];
    f32 fC;                         /* 0x00C */
    u8 pad10[0x14 - 0x10];
    s16 rebuild_time;               /* 0x014 */
    s16 repeat;                     /* 0x016 */
    s16 h18;                        /* 0x018 */
    s16 h1A;                        /* 0x01A */
    s32 first_time;                 /* 0x01C */
    s16 timer;                      /* 0x020 */
    s16 bolt_frames_left;           /* 0x022 */
    u8 pad24[0x2C - 0x24];
    f32 beam_length;                        /* 0x02C */
    u8 pad30[0xC50 - 0x30];
    V4_003E9E38 beams[12];          /* 0xC50 */
    f32 beam_spin[12];              /* 0xD10 */
} GreenOrbUpdatePvars;

extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 rand_angle(void);
extern s32 timer_tick_short(void *);
extern void rand_direction(void *, f32, f32);
extern u8 *particle_spawn_ray(void *, void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void green_orb_lightning_build(u8 *);
extern void green_orb_lightning_update(u8 *m);
extern void green_orb_lightning_draw(u8 *);
extern void green_orb_glow_draw(u8 *obj);
extern void green_orb_warp_draw(u8 *p);
__asm__(".extern D_L20_001E2E00, 16");
extern s32 green_orb_bolt_fade_end_frames;
__asm__(".extern D_L20_001DF20C, 4");

/* d.xyz = qa - *b, with qa already in a VU0 register */
static __inline__ void sub_003E9E38(void *dst, vu0_q a_quad, void *b_ptr) {
    vu0_q b_quad, result;
    __asm__("lqc2 %0, %1" : "=j"(b_quad) : "m"(*(vu0_v4 *)b_ptr));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(result) : "j"(a_quad), "j"(b_quad));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dst) : "j"(result));
}

/* Update of the green energy orb: like the red orb's (`red_orb_update`) but it fires nothing
   and has no lifetime limit of its own. Rebuilds its lightning on a timer, sheds green and white
   rays into its center and registers its draw callbacks. */
void green_orb_update(u8 *moby) {
    GreenOrbUpdatePvars *pvars = *(GreenOrbUpdatePvars **)(moby + 0x68);
    V4_003E9E38 point;
    V4_003E9E38 dir;
    s32 i;
    s32 j;
    s32 k;
    u8 *particle;
    u8 state;

    pvars->roll_a = angle_add(pvars->roll_a, 0.03490659f);
    pvars->roll_b = angle_add(pvars->roll_b, 0.10471976f);
    state = moby[0x20];
    switch (state) {
    case 0:
        for (i = 0; i < 12; i++) {
            pvars->beam_spin[i] = rand_range(0.017453294f, 0.05235988f);
            pvars->beam_length = 2.0f;
            point.x = fast_cos(*(f32 *)(moby + 0xF8));
            point.y = fast_sin(*(f32 *)(moby + 0xF8));
            point.z = 0.0f;
            vec_sub_ab(&dir, ((f32 *)&final_boss_camera_position), moby + 0x10);
            vec_set_length(&dir, &dir, 1.0f);
            vec3_cross(&pvars->beams[i], &point, &dir);
            vec_set_length(&pvars->beams[i], &pvars->beams[i], pvars->beam_length);
            vec_rotate_axis(&pvars->beams[i], &pvars->beams[i], &dir, rand_angle());
        }
        green_orb_lightning_build(moby);
        pvars->timer = (pvars->first_time * 5 + 2) / 6;
        moby[0x20] = 2;
        pvars->fC = 2.5f;
        pvars->h18 = 1;
        pvars->h1A = 1;
        break;
    case 2:
        if (timer_tick_short(&pvars->timer) != 0) {
            moby[0x20] = 3;
            pvars->timer = (pvars->rebuild_time * 5 + 2) / 6;
            green_orb_lightning_build(moby);
        }
        break;
    case 3:
        if (timer_tick_short(&pvars->timer) != 0) {
            if (pvars->repeat != 0) {
                moby[0x20] = 2;
                pvars->timer = 4;
            } else {
                pvars->timer = 4;
            }
        } else if (pvars->bolt_frames_left == 0) {
            green_orb_lightning_build(moby);
        }
        break;
    }
    for (j = 0; j < 1; j++) {
        vu0_q qp;

        rand_direction(&point, 0.025f, 0.15f);
        vec_add_ba(&point, &point, moby + 0x10);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
        sub_003E9E38(&dir, qp, &point);
        vec_set_length(&dir, &dir, 0.015000001f);
        particle = particle_spawn_ray(&point, &dir, 0xC, 3.0f);
        if (particle != 0) {
            *(u32 *)(particle + 4) = 0xFF20FF20;
        }
    }
    for (k = 0; k < 1; k++) {
        vu0_q qp;

        rand_direction(&point, 0.025f, 0.15f);
        vec_add_ba(&point, &point, moby + 0x10);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
        sub_003E9E38(&dir, qp, &point);
        vec_set_length(&dir, &dir, 0.015000001f);
        particle = particle_spawn_ray(&point, &dir, 0xC, 1.5f);
        if (particle != 0) {
            *(u32 *)(particle + 4) = 0x7FFFFFFF;
        }
    }
    draw_callback_add(green_orb_warp_draw, moby);
    draw_callback_add(green_orb_glow_draw, moby);
    if (pvars->bolt_frames_left != 0) {
        green_orb_lightning_update(moby);
        if (green_orb_bolt_fade_end_frames < pvars->bolt_frames_left) {
            draw_callback_add(green_orb_lightning_draw, moby);
        }
    }
}
/* localdecomp:end func_L20_003E9E38 */

/* localdecomp:start func_L20_003EA258 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003E8318.c */
#include "vu0.h"

extern f32 green_orb_blast_max_radius;
__asm__(".extern D_L20_001DF23C, 4");
extern f32 green_orb_blast_grow_speed;
__asm__(".extern D_L20_001DF240, 4");
extern s32 final_boss_zero_vector;
__asm__(".extern D_L20_001D66B0, 16");
extern void shockwave_ring_draw(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);
extern void draw_callback2_add(void (*)(void *), void *);
extern u8 *moby_damage_record(s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);

/* Update of the expanding shockwave ring (probably the one `shockwave_ring_spawn` spawns). Each frame
   it grows the radius, removes the moby past the maximum, and otherwise registers the draw
   callback and collides twelve chords of the circle with a damage record. */
void shockwave_ring_update(u8 *moby) {
    u8 damage_info[0x30];
    vu0_v4 prev_point;
    vu0_v4 point;
    u8 *pvars;
    u8 *owner_record;
    f32 angle;
    f32 step;
    f32 damage;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(vu0_q *)pvars = *(vu0_q *)(moby + 0x10);
        moby[0x20] = 3;
        *(s32 *)(pvars + 0x18) = 17;
        break;
    case 3:
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (*(f32 *)(pvars + 0x1C) > green_orb_blast_max_radius) {
            moby_remove(moby);
            return;
        }
        draw_callback2_add(shockwave_ring_draw, moby);
        step = green_orb_blast_grow_speed * 0.020000001f;
        *(f32 *)(pvars + 0x1C) = *(f32 *)(pvars + 0x1C) + step;
        *(f32 *)(pvars + 0x20) = *(f32 *)(pvars + 0x20) + step;
        damage = 2.0f;
        if (*(s32 *)(moby + 0xB8) != 0) {
            owner_record = moby_damage_record(*(s32 *)(moby + 0xB8));
            if (owner_record != 0) {
                damage = (f32)owner_record[0x16];
            }
        }
        damage_info_fill(damage_info, moby, 0x08000001, damage, &final_boss_zero_vector);
        angle = 0.0f;
        prev_point.x = fast_cos(angle) * *(f32 *)(pvars + 0x1C);
        prev_point.y = fast_sin(angle) * *(f32 *)(pvars + 0x1C);
        prev_point.z = 0.0f;
        angle = 0.5235988f;
        vec_add_ba(&prev_point, &prev_point, moby + 0x10);
        for (i = 11; i >= 0; i--) {
            point.x = fast_cos(angle) * *(f32 *)(pvars + 0x1C);
            point.y = fast_sin(angle) * *(f32 *)(pvars + 0x1C);
            point.z = 0.0f;
            vec_add_ba(&point, &point, moby + 0x10);
            coll_line(&prev_point, &point, 9, moby, damage_info);
            angle = angle_add(angle, 0.5235988f);
            prev_point = point;
        }
        break;
    }
}
/* localdecomp:end func_L20_003EA258 */

/* localdecomp:start func_L20_003EA488 */
/* Three quads rotate through 24 steps, first with a fading colour and then
 * with a fixed colour. Each pass has its own quad index. The draw mode,
 * blend and FIX arguments follow the pattern in `green_orb_lightning_draw`. */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} ShockwaveRingQuadPacket;
/* Two interleaved UV columns. The assembler uses the size hint for
 * the first column while the compiler addresses the second via $gp. */
extern f32 green_orb_blast_max_radius;
/* The unsuffixed names also refer to different NTSC-U globals. */
extern s32 D_L20_001DF244_003EA488, D_L20_001DF24C_003EA488;
extern s32 shockwave_ring_color_a, shockwave_ring_alpha_b, shockwave_ring_alpha_d;
extern f32 shockwave_ring_height_base;
extern f32 shockwave_ring_uv_u[];
__asm__(".extern D_L20_001DF260, 4");
extern f32 shockwave_ring_uv_v[] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001DF23C, 4");
__asm__(".extern D_L20_001DF244_003EA488, 4");
__asm__(".extern D_L20_001DF248, 4");
__asm__(".extern D_L20_001DF24C_003EA488, 4");
__asm__(".extern D_L20_001DF250, 4");
__asm__(".extern D_L20_001DF254, 4");
__asm__(".extern D_L20_001DF258, 4");

void shockwave_ring_draw(void *moby_ptr) {
    void mat4_from_mat3(void *, void *);
    void matrix_from_angles(void *, void *);
    unsigned long fx_tex0(s32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 colour_lerp(s32, s32, f32);
    void matrix_multiply(void *, void *, void *);
    extern void fx_quad_draw(void *, void *, s32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    ShockwaveRingQuadPacket quads[3];
    vu0_v4 matrix[4], step_matrix[4];
    vu0_v4 step_angles, edge_start, edge_end;
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 fade, phase;
    s32 i, j, k, step, color, quad_index;
    s32 mode = 1;
    s32 blend = 3;
    s32 fix = 0x80;

    *(vu0_q *)&step_angles = 0;
    step_angles.z = 0.2617994f;
    mat4_from_mat3(matrix, *(u8 **)(moby + 0xB8) + 0xC0);
    *(vu0_q *)&matrix[3] = *(vu0_q *)(moby + 0x10);
    matrix[3].w = 1.0f;
    matrix_from_angles(step_matrix, &step_angles);
    fade = (green_orb_blast_max_radius - *(f32 *)(pvars + 0x1C)) * 0.5f;
    phase = *(f32 *)(pvars + 0x20) - (s32)*(f32 *)(pvars + 0x20);
    if (fade > 1.0f) fade = 1.0f;
    else if (fade < 0.0f) fade = 0.0f;
    for (i = 0; i < 3; i++) {
        f32 angle, nextAngle, radius, off;
        quads[i].u78 = fx_tex0(D_L20_001DF24C_003EA488);
        quads[i].u80 = 0xFF9000000260UL;
        quads[i].u70 = 5;
        quads[i].gif = ((unsigned long)shockwave_ring_alpha_b << 2) | ((unsigned long)shockwave_ring_alpha_d << 6) | (0x8000UL << 24);
        radius = *(f32 *)(pvars + 0x1C) - i * 0.05f;
        angle = i * 0.08726646f;
        nextAngle = angle_add(angle, 0.2617994f);
        edge_start.x = fast_cos(angle) * radius;
        edge_start.y = fast_sin(angle) * radius;
        edge_start.z = 0;
        edge_start.w = 1;
        edge_end.x = fast_cos(nextAngle) * radius;
        edge_end.y = fast_sin(nextAngle) * radius;
        edge_end.z = 0;
        edge_end.w = 1;
        off = phase * (shockwave_ring_height_base + rand_range_signed(0.2f, 0.6f));
        *(vu0_q *)&quads[i].v[0] = *(vu0_q *)&edge_start;
        quads[i].v[0].z = off;
        *(vu0_q *)&quads[i].v[1] = *(vu0_q *)&edge_start;
        quads[i].v[1].z = -off;
        *(vu0_q *)&quads[i].v[2] = *(vu0_q *)&edge_end;
        quads[i].v[2].z = off;
        *(vu0_q *)&quads[i].v[3] = *(vu0_q *)&edge_end;
        quads[i].v[3].z = -off;
        color = colour_lerp(shockwave_ring_color_a, D_L20_001DF244_003EA488, (1.0f - phase) * fade);
        for (j = 0; j < 4; j++) {
            quads[i].col[j] = color;
            quads[i].uv[j][0] = shockwave_ring_uv_u[j * 2];
            quads[i].uv[j][1] = shockwave_ring_uv_v[j * 2];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }

    for (step = 0; step < 24; step++) {
        matrix_multiply(matrix, matrix, step_matrix);
        fx_quad_draw(&quads[0], matrix, mode);
        fx_quad_draw(&quads[1], matrix, mode);
        fx_quad_draw(&quads[2], matrix, mode);
    }

    for (quad_index = 0; quad_index < 3; quad_index++) {
        f32 angle, nextAngle, radius, off;
        fx_quad_setup(&quads[quad_index], D_L20_001DF24C_003EA488, blend, fix);
        radius = *(f32 *)(pvars + 0x1C) - quad_index * 0.05f;
        angle = quad_index * 0.08726646f;
        nextAngle = angle_add(angle, 0.2617994f);
        edge_start.x = fast_cos(angle) * radius;
        edge_start.y = fast_sin(angle) * radius;
        edge_start.z = 0;
        edge_start.w = 1;
        edge_end.x = fast_cos(nextAngle) * radius;
        edge_end.y = fast_sin(nextAngle) * radius;
        edge_end.z = 0;
        edge_end.w = 1;
        off = phase * 0.75f;
        *(vu0_q *)&quads[quad_index].v[0] = *(vu0_q *)&edge_start;
        quads[quad_index].v[0].z = off;
        *(vu0_q *)&quads[quad_index].v[1] = *(vu0_q *)&edge_start;
        quads[quad_index].v[1].z = -off;
        *(vu0_q *)&quads[quad_index].v[2] = *(vu0_q *)&edge_end;
        quads[quad_index].v[2].z = off;
        *(vu0_q *)&quads[quad_index].v[3] = *(vu0_q *)&edge_end;
        quads[quad_index].v[3].z = -off;
        for (k = 0; k < 4; k++) {
            quads[quad_index].col[k] = 0x7F7F7F7F;
            quads[quad_index].uv[k][0] = shockwave_ring_uv_u[k * 2];
            quads[quad_index].uv[k][1] = shockwave_ring_uv_v[k * 2];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }

    for (step = 0; step < 24; step++) {
        matrix_multiply(matrix, matrix, step_matrix);
        fx_quad_draw(&quads[0], matrix, mode);
        fx_quad_draw(&quads[1], matrix, mode);
        fx_quad_draw(&quads[2], matrix, mode);
    }
}
/* localdecomp:end func_L20_003EA488 */

/* localdecomp:start func_L20_003EAA70 */
typedef struct ShockwaveRingMobyUs {
    u8 pad0[0x10];
    vu0_q pos;                      /* 0x10 */
    s8 state;                       /* 0x20 */
    u8 pad21[0x2C - 0x21];
    f32 scale;                      /* 0x2C */
    u8 b30;                         /* 0x30 */
    u8 b31;                         /* 0x31 */
    u16 h32;                        /* 0x32 */
    u8 pad34[0x38 - 0x34];
    unsigned long d38;              /* 0x38 */
    u8 pad40[0x68 - 0x40];
    void *pvar;                     /* 0x68 */
    u8 pad6C[0xB8 - 0x6C];
    struct ShockwaveRingMobyUs *parent;      /* 0xB8 */
    u8 padBC[0xF8 - 0xBC];
    f32 rotz;                       /* 0xF8 */
} ShockwaveRingMobyUs;

typedef struct {
    vu0_q pos;                      /* 0x00 */
    u8 pad10[0x18 - 0x10];
    s32 i18;                        /* 0x18 */
    f32 f1C;                        /* 0x1C */
    u8 pad20[0x30 - 0x20];
    vu0_q dir;                      /* 0x30 */
} ShockwaveRingVarsUs;

extern u8 *moby_spawn(s32, s32);
extern f32 fast_atan2(f32, f32);
extern u8 *moby_damage_record(s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);

/* Spawns a shockwave ring (class 0x1D26) at `pos` for `parent`, with radius 2, and hits what is
   within 2 units at once. Returns the moby, or 0 if none was free. */
ShockwaveRingMobyUs *shockwave_ring_spawn(ShockwaveRingMobyUs *parent, f32 *dir, vu0_q *pos) {
    ShockwaveRingMobyUs *moby = (ShockwaveRingMobyUs *)moby_spawn(0x1D26, 0x40);

    if (moby != 0) {
        ShockwaveRingVarsUs *pvars;
        u8 *owner_record;
        f32 damage;

        moby->b30 = parent->b30;
        moby->parent = parent;
        moby->h32 = parent->h32;
        moby->b31 = 1;
        moby->state = 0;
        pvars = moby->pvar;
        moby->d38 = parent->d38;
        damage = 2.0f;
        moby->scale = moby->scale * 0.5f;
        moby->pos = *pos;
        pvars->dir = *(vu0_q *)dir;
        moby->rotz = fast_atan2(dir[0], dir[1]);
        pvars->pos = moby->pos;
        moby->state = 3;
        pvars->i18 = 0x11;
        if (moby->parent != 0) {
            owner_record = moby_damage_record((s32)moby->parent);
            if (owner_record != 0) {
                damage = owner_record[0x16];
            }
        }
        class_sound_play(0x12, 0, moby, 0x1AFD);
        ball_damage_pushed(moby, &moby->pos, 2.0f, 1, damage, 1.0f, 0, 1, 0);
        pvars->f1C = 2.0f;
    }
    return moby;
}
/* localdecomp:end func_L20_003EAA70 */

/* localdecomp:start func_L20_003EABD8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EABD8;
typedef struct {
    u8 p0[0x10];
    V4_003EABD8 pos;
    u8 state;
    u8 p21[3];
    u8 *cls;
    u8 p28[8];      /* 0x2C: scale, written through an offset (see the log) */
    u8 p30[4];
    u16 flags;
    u8 p36[0x32];
    u8 *vars;
    u8 p6C[0x2C];
    s32 w98;
    u8 p9C[0xE];
    s16 oclass;
    u8 pAC[0xC];
    u8 *owner;
    u8 pBC[4];
    u8 mtx[0x30];
    f32 rot[4];
} DropMissileMobyUs;
typedef struct {
    V4_003EABD8 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 p1C[4];
    s32 w20;
    u8 p24[0xC];
} DropMissileDamageInfoUs;

extern void vec_set_length(void *, void *, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 drop_missile_pick_target(void *pv, void *qv);
extern void moby_remove(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void draw_callback2_add(void (*)(void *), void *);
extern void drop_target_marker_draw(void);
extern s32 moby_state_entered(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void moby_set_triggered(void *, s32);
extern void *boss_explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 vec_length(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void drop_missile_trail(u8 *arg0, u8 *arg1);
extern s32 drop_missile_climb_frames;
__asm__(".extern D_L20_001DF280, 4");
extern f32 drop_missile_scale;
__asm__(".extern D_L20_001DF294, 4");
extern s32 drop_missile_target_delay_frames;
__asm__(".extern D_L20_001DF284, 4");
extern s32 drop_marker_warning_frames;
__asm__(".extern D_L20_001DF288, 4");
extern s32 drop_missile_fall_delay_frames;
__asm__(".extern D_L20_001DF28C, 4");
extern s32 drop_missile_fall_frames;
__asm__(".extern D_L20_001DF290, 4");
extern f32 drop_missile_hit_radius;
__asm__(".extern D_L20_001DF298, 4");
extern f32 drop_missile_blast_radius;
__asm__(".extern D_L20_001DF29C, 4");
extern f32 drop_missile_climb_turn_share;
__asm__(".extern D_L20_001DF2A0, 4");
extern f32 drop_missile_roll_speed;
__asm__(".extern D_L20_001DF2A4, 4");
extern f32 drop_missile_fall_start_height;
__asm__(".extern D_L20_001DF2A8, 4");
extern f32 drop_missile_fall_grow_rate;
__asm__(".extern D_L20_001DF2AC, 4");
extern f32 drop_missile_gravity;
__asm__(".extern D_L20_001DF2B0, 4");
extern s32 drop_missile_remove_delay_frames;
__asm__(".extern D_L20_001DF2B4, 4");
extern s16 D_L20_001DF2C0;
__asm__(".extern D_L20_001DF2C0, 16");
extern s16 D_L20_001DF2C2;
__asm__(".extern D_L20_001DF2C2, 16");
extern u8 drop_missile_climb_direction[];
extern u8 *final_boss_coll_hit_moby[];
extern s32 coll_query_mobys_final_boss[];
extern u8 hero[];

/* Update of the drop missile. It climbs, picks a spot near the hero, marks it, then falls onto
   it from above and explodes on hitting anything or when its time runs out; after that it is
   removed. Flags the owner if the blast reached the hero. */
void drop_missile_update(DropMissileMobyUs *moby) {
    u8 *pvars = moby->vars;
    V4_003EABD8 next_pos;
    DropMissileDamageInfoUs damage_info;
    V4_003EABD8 heading;
    f32 t;
    f32 k;
    f32 gravity;
    s32 hit;
    s32 hit_count;
    s32 i;
    void *o;
    u8 *hit_moby;

    /* pvars: +0x0 frame timer, +0x4 damage, +0x8 launch speed, +0x10 velocity, +0x20 target
       point, +0x30 exhaust trail. States: 1 climb, 2 pick a target, 3-4 mark it, 5 fall, 6
       finished. */
    switch (moby->state) {
    case 1:
        k = (f32)*(s32 *)pvars / (f32)drop_missile_climb_frames;
        *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(moby->cls + 0x24) * drop_missile_scale * k;
        *(s16 *)(pvars + 0x38) = (f32)D_L20_001DF2C0 * k;
        *(s16 *)(pvars + 0x3A) = (f32)D_L20_001DF2C2 * k;
        vec_set_length(&heading, pvars + 0x10, 1.0f);
        dir_turn_towards(&heading, &heading, drop_missile_climb_direction, 1, drop_missile_climb_turn_share);
        vec_set_length(pvars + 0x10, &heading, vec_length(pvars + 0x10));
        moby->rot[2] = fast_atan2(*(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x14));
        moby->rot[1] = -fast_atan2(vec_length_xy(pvars + 0x10), *(f32 *)(pvars + 0x18));
        vec_add_ba(&next_pos, &moby->pos, pvars + 0x10);
        moby->rot[0] = angle_add(moby->rot[0], drop_missile_roll_speed);
        mat3_from_euler_vu0(moby->mtx, moby->rot);
        moby->pos = next_pos;
        drop_missile_trail((u8 *)moby, pvars);
        if (timer_tick(pvars)) {
            moby_set_state(moby, 2, -1);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->w98 = 0;
            moby_sounds_stop(moby, 1);
            *(s32 *)pvars = drop_missile_target_delay_frames;
        }
        break;
    case 2:
        if (timer_tick(pvars)) {
            moby_set_state(moby, 3, -1);
            if (drop_missile_pick_target(moby, pvars) == 0) {
                moby_remove(moby);
                return;
            }
            *(s32 *)pvars = drop_marker_warning_frames;
            moby_play_sound(1, 0, moby);
        }
        break;
    case 3:
        draw_callback2_add(drop_target_marker_draw, moby);
        if (timer_tick(pvars)) {
            moby_set_state(moby, 4, -1);
            *(s32 *)pvars = drop_missile_fall_delay_frames;
        }
        break;
    case 4:
        draw_callback2_add(drop_target_marker_draw, moby);
        if (timer_tick(pvars)) {
            u8 *c;
            u8 *vel = pvars + 0x10;
            moby_set_state(moby, 5, -1);
            moby->flags &= ~0x41;
            c = moby->cls;
            moby->flags |= *(u16 *)(c + 0x44) & 0x1000;
            moby->w98 = *(s32 *)(c + 0x10);
            qzero(vel);
            *(f32 *)(pvars + 0x18) = -*(f32 *)(pvars + 0x8);
            moby->rot[2] = fast_atan2(*(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x14));
            moby->rot[1] = -fast_atan2(vec_length_xy(vel), *(f32 *)(pvars + 0x18));
            mat3_from_euler_vu0(moby->mtx, moby->rot);
            *(vu0_q *)&moby->pos = *(vu0_q *)(pvars + 0x20);
            moby->pos.z += drop_missile_fall_start_height;
            *(s32 *)pvars = drop_missile_fall_frames;
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            *(f32 *)(pvars + 0x40) = 0.0f;
            *(f32 *)(pvars + 0x44) = 0.0f;
        }
        if (*(s32 *)pvars < 0x11) {
            *(f32 *)(pvars + 0x40) -= 0.05f;
            if (*(f32 *)(pvars + 0x40) < 0.0f) {
                *(f32 *)(pvars + 0x40) = 0.0f;
            }
        } else {
            *(f32 *)(pvars + 0x40) += 0.05f;
            *(f32 *)(pvars + 0x44) += 0.15f;
            if (1.0f < *(f32 *)(pvars + 0x40)) {
                *(f32 *)(pvars + 0x40) = 1.0f;
            }
        }
        if (2.5f < *(f32 *)(pvars + 0x44)) {
            *(f32 *)(pvars + 0x44) = 2.5f;
        }
        draw_callback2_add(drop_target_marker_draw, moby);
        k = *(f32 *)((u8 *)moby + 0x2C) / *(f32 *)(moby->cls + 0x24) + drop_missile_fall_grow_rate * drop_missile_scale;
        if (drop_missile_scale < k) {
            k = drop_missile_scale;
        }
        t = 1.0f / drop_missile_scale;
        gravity = drop_missile_gravity * 0.00040000002f;
        *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(moby->cls + 0x24) * k;
        k = k * t;
        *(s16 *)(pvars + 0x38) = (f32)D_L20_001DF2C0 * k;
        *(s16 *)(pvars + 0x3A) = (f32)D_L20_001DF2C2 * k;
        vec_add_ba(&next_pos, &moby->pos, pvars + 0x10);
        *(f32 *)(pvars + 0x18) -= gravity;
        damage_info_fill(&damage_info, moby->owner, 0x8000001, *(f32 *)(pvars + 0x4), pvars + 0x10);
        damage_info.h1A = moby->oclass;
        vec_sub_ab(&damage_info.v, &moby->pos, moby->owner + 0x10);
        damage_info.v.z = 0.0f;
        vec_set_length(&damage_info.v, &damage_info.v, 2.0000002f);
        damage_info.b18 = 3;
        damage_info.v.w = 5627.925f;
        damage_info.w20 |= 1;
        o = moby->owner;
        moby_list_coll_on();
        hit = coll_line(&moby->pos, &next_pos, 0, o, &damage_info);
        if (hit) {
            hit_moby = final_boss_coll_hit_moby[0];
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_sphere_push(&moby->pos, 1, drop_missile_hit_radius, moby->owner) ||
            timer_tick(pvars)) {
            hit_count = ball_damage(&moby->pos, 0, drop_missile_blast_radius, moby->owner, &damage_info);
            for (i = 0; i < hit_count; i++) {
                s32 *l = coll_query_mobys_final_boss;
                u8 *h = hero;
                if (l[i] == *(s32 *)(h + 0x25C0)) {
                    moby_set_triggered(moby->owner, 1);
                }
            }
            moby_play_sound(0, 0, moby);
            boss_explosion_spawn(&moby->pos, 1, 0xF, 10, 10, 10, 0x19, 0, 0.75f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->w98 = 0;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 6, -1);
            return;
        }
        moby->pos = next_pos;
        drop_missile_trail((u8 *)moby, pvars);
        break;
    case 6:
        if (moby_state_entered(moby)) {
            *(s32 *)pvars = drop_missile_remove_delay_frames;
        }
        if (timer_tick(pvars)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L20_003EABD8 */

/* localdecomp:start func_L20_003EB388 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EB388;
extern u8 *moby_spawn(s32, s32);
extern void moby_lights_from_hero(u8 *);
extern f32 vec_length(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_angle(void);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);
extern s32 drop_missile_climb_frames;
__asm__(".extern D_L20_001DF280, 4");
extern f32 drop_missile_scale;
__asm__(".extern D_L20_001DF294, 4");
extern u32 drop_missile_exhaust_init[2];
__asm__(".extern D_L20_001DF2B8, 8");

/* Spawns a drop missile (class 0x1D37) at `pos` with initial velocity `dir` and the given
   damage; `aim_at_hero` is stored as a negative damage, which the target picker reads. Returns
   the moby, or 0 if none was free. */
u8 *drop_missile_spawn(void *owner, V4_003EB388 *pos, f32 *dir, f32 damage, s32 aim_at_hero) {
    u8 *moby = moby_spawn(0x1D37, 0x50);
    u8 *pvars;

    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(void **)(moby + 0xB8) = owner;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        moby_lights_from_hero(moby);
        *(V4_003EB388 *)(moby + 0x10) = *pos;
        *(V4_003EB388 *)(pvars + 0x10) = *(V4_003EB388 *)dir;
        *(f32 *)(pvars + 0x8) = vec_length(dir);
        *(f32 *)(pvars + 0x4) = damage;
        if (aim_at_hero) {
            *(f32 *)(pvars + 0x4) = -damage;
        }
        moby_set_state(moby, 1, -1);
        *(s32 *)pvars = drop_missile_climb_frames;
        *(u16 *)(moby + 0x34) |= 0x100;
        *(f32 *)(moby + 0xF0) = rand_angle();
        *(f32 *)(moby + 0xF8) = fast_atan2(dir[0], dir[1]);
        *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(dir), dir[2]);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * drop_missile_scale;
        copy_memory_aligned(pvars + 0x30, drop_missile_exhaust_init, 0x10);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L20_003EB388 */

/* localdecomp:start func_L20_003EB4E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EB4E0;

extern u8 hero[];
extern V4_003EB4E0 hero_beam_target_block;
extern V4_003EB4E0 final_boss_coll_hit_point;
extern f32 drop_marker_size;
__asm__(".extern D_L20_001DF2CC, 4");
extern f32 drop_target_ground_lift;
__asm__(".extern D_L20_001DF2D0, 4");
extern s32 drop_target_attempts;
__asm__(".extern D_L20_001DF2D4, 4");
extern f32 drop_target_min_owner_distance;
__asm__(".extern D_L20_001DF2D8, 4");
extern f32 drop_target_spread_degrees;
__asm__(".extern D_L20_001DF2DC, 4");
extern f32 drop_target_max_radius;
__asm__(".extern D_L20_001DF2E0, 4");
extern f32 drop_target_behind_hero_distance;
__asm__(".extern D_L20_001DF2E4, 4");
extern f32 drop_target_fallback_radius;
__asm__(".extern D_L20_001DF2E8, 4");
extern f32 drop_target_min_depth_below_hero;
__asm__(".extern D_L20_001DF2EC, 4");

extern f32 dist2_xy(void *, void *);
extern f32 ground_l04_height_below(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_angle(void);
extern s32 coll_line(void *, void *, s32, void *, void *);

/* d.xyz = qa + *b, with qa already in a VU0 register */
static __inline__ void add_003EB4E0(void *dst, vu0_q a_quad, void *b_ptr) {
    vu0_q b_quad, result;
    __asm__("lqc2 %0, %1" : "=j"(b_quad) : "m"(*(vu0_v4 *)b_ptr));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(result) : "j"(a_quad), "j"(b_quad));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dst) : "j"(result));
}

/* Chooses where the drop missile will land and stores it in pvars +0x20, raised a little above
   the ground. With the negative-damage flag set it first tries the hero's own position;
   otherwise it tries random points around or just behind the hero, skipping those too close to
   the owner. Returns 1 if a point was stored, else 0. */
s32 drop_missile_pick_target(void *moby_ptr, void *pvars_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = pvars_ptr;
    V4_003EB4E0 target;
    V4_003EB4E0 to_target;
    V4_003EB4E0 best;
    V4_003EB4E0 behind_hero;
    vu0_q hero_pos_quad;
    vu0_q target_quad;
    s32 i;
    u8 *ratchet_moby;
    f32 spread;
    f32 owner_distance_sq;

    if (*(f32 *)(pvars + 0x4) < 0.0f) {
        *(f32 *)(pvars + 0x4) = -*(f32 *)(pvars + 0x4);
        target = hero_beam_target_block;
        owner_distance_sq = dist2_xy(*(u8 **)(moby + 0xB8) + 0x10, &target);
        if (drop_target_min_owner_distance * drop_target_min_owner_distance < owner_distance_sq) {
            target.z += 0.5f;
            owner_distance_sq = ground_l04_height_below(&target);
            if (hero_beam_target_block.z + 64.0f <= owner_distance_sq) {
                target.z = raycast_down_height_front(&target, 0, 0, 0.0f);
                *(vu0_q *)(pvars + 0x20) = *(vu0_q *)&target;
                *(f32 *)(pvars + 0x28) += drop_target_ground_lift;
                return 1;
            }
        }
    }
    best.z = -1.0f;
    for (i = 0; i < drop_target_attempts; i++) {
        u8 *ratchet = hero;

        ratchet_moby = *(u8 **)(ratchet + 0x25C0);
        if (ratchet_moby != 0) {
            f32 r;
            f32 ang;

            vec_set_length(&behind_hero, ratchet_moby + 0xC0, -drop_target_behind_hero_distance);
            r = rand_range(0.0f, drop_target_max_radius);
            spread = drop_target_spread_degrees * 0.017453292f;
            ang = angle_add(*(f32 *)(ratchet_moby + 0xF8), rand_range(-spread, spread));
            target.x = fast_cos(ang) * r;
            target.y = fast_sin(ang) * r;
            target.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(hero_pos_quad) : "m"(*(vu0_v4 *)(ratchet + 0xD0)));
            vec_add_ba(&target, &behind_hero, &target);
            add_003EB4E0(&target, hero_pos_quad, &target);
        } else {
            f32 ang = rand_angle();

            target.x = fast_cos(ang) * drop_target_fallback_radius;
            target.y = fast_sin(ang) * drop_target_fallback_radius;
            target.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(target_quad) : "m"(*(vu0_v4 *)&target));
            add_003EB4E0(&target, target_quad, ratchet + 0xD0);
        }
        if (!(dist2_xy(*(u8 **)(moby + 0xB8) + 0x10, &target) < drop_target_min_owner_distance * drop_target_min_owner_distance)) {
            if (coll_line(&hero_beam_target_block, &target, 2, 0, 0) != 0) {
                vec_sub_ba(&to_target, &target, &hero_beam_target_block);
                vec_set_length(&target, &to_target, -drop_marker_size);
                vec_add_ab(&target, &target, &final_boss_coll_hit_point);
            }
            target.z = raycast_down_height_front(&target, 0, 0, 0.0f);
            if (drop_target_min_depth_below_hero < *(f32 *)(ratchet + 0xD8) - target.z && best.z < target.z) {
                best = target;
            }
            *(vu0_q *)(pvars + 0x20) = *(vu0_q *)&target;
            *(f32 *)(pvars + 0x28) += drop_target_ground_lift;
            return 1;
        }
    }
    if (0.0f <= best.z) {
        *(vu0_q *)(pvars + 0x20) = *(vu0_q *)&best;
        *(f32 *)(pvars + 0x28) += drop_target_ground_lift;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L20_003EB4E0 */

/* localdecomp:start func_L20_003EB838 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { V4 d; f32 k0, k1, k2; } Loc38;

extern f32 rand_range(f32, f32);
extern s32 frame_counter;
extern void particle_spawn_jet(void *a0, void *a1, void *a2, void *a3, s32 a4);

/* Every fourth frame, spawns an exhaust jet for the drop missile, thrown back against its
   velocity with a little random spread. */
void drop_missile_trail(u8 *moby, u8 *pvars) {
    Loc38 jet;

    jet.k0 = rand_range(-1.0f, -0.9f) * *(f32 *)(pvars + 0x8);
    jet.k1 = rand_range(-0.05f, 0.05f) * *(f32 *)(pvars + 0x8);
    jet.k2 = rand_range(-0.05f, 0.05f) * *(f32 *)(pvars + 0x8);
    vec_sub_ab(&jet.d, moby + 0x10, pvars + 0x10);
    if ((frame_counter & 3) == (((s32)moby >> 8) & 3)) {
        particle_spawn_jet(moby, &jet.d, &jet.k0, pvars + 0x30, 1);
    }
}
/* localdecomp:end func_L20_003EB838 */
