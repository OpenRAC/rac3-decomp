#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/final_boss_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/render_types.h"
#include "structs/enemy.h"
#include "structs/particle.h"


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
extern void green_orb_warp_quad_draw(struct Moby *a0, f32 size);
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
void green_orb_warp_draw(struct Moby *moby) {
    f32 camera_distance = vec_distance_xy(&moby->position.x, final_boss_game_camera);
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
#include "vu0.h"

__asm__(".extern D_L20_001DF220, 4");
__asm__(".extern D_L20_001DF218, 4");
__asm__(".extern D_L20_001DF21C, 4");
__asm__(".extern D_L20_001DF224, 4");
__asm__(".extern D_L20_001DF228, 4");
__asm__(".extern D_L20_001DF22C, 4");
__asm__(".extern D_L20_001DF230, 4");
__asm__(".extern D_L20_001DF234, 4");
extern u8 final_boss_camera_position[];
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(vu0_q *a, vu0_q *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 e, f32 f, f32 g);

/* Draw callback of the green energy orb: three camera-facing glow quads with a pulsing color,
   and twelve beams from its center that turn about the line to the camera and lengthen up to 2.5
   units. */
void green_orb_glow_draw(struct Moby *moby) {
    vu0_v4 to_camera;
    vu0_v4 beam_end;
    vu0_v4 beam_start;
    GreenOrbGlowVarsUs *pvars;
    s32 i;
    s32 color;

    pvars = moby->pvar;
    color = colour_lerp(green_orb_glow_color_a, green_orb_glow_color_b, fast_sin(green_orb_glow_pulse_angle) * 0.5f + 0.5f);
    green_orb_glow_pulse_angle = angle_add(green_orb_glow_pulse_angle, rand_range(green_orb_glow_pulse_rate_min, green_orb_glow_pulse_rate_max) * 0.017453292f * 0.020000001f);
    fx_billboard(&moby->position, 0x43, color, 1, 2.25f, -0.1f, pvars->roll_a);
    fx_billboard(&moby->position, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -pvars->roll_b);
    fx_billboard(&moby->position, 0x4B, 0xDFFFFFFF, 3, 2.0f, 0.025f, -pvars->roll_a);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(&to_camera, &final_boss_camera_position, &moby->position);
        vec_rotate_axis(&pvars->beams[i], &pvars->beams[i], &to_camera, pvars->beam_spin[i]);
        pvars->beam_length = pvars->beam_length + 0.03f;
        if (pvars->beam_length > 2.5f) {
            pvars->beam_length = 2.5f;
        }
        vec_set_length(&pvars->beams[i], &pvars->beams[i], pvars->beam_length);
        vec_add_ab(&beam_end, &pvars->beams[i], &moby->position);
        beam_start = moby->position;
        fx_beam(&beam_end, &beam_start, 0x12, 1, green_orb_beam_color_a, green_orb_beam_color_a, green_orb_beam_color_b, green_orb_beam_color_b, green_orb_beam_width, 3.0f, pvars->beam_scroll);
    }
    pvars->beam_scroll = pvars->beam_scroll - rand_range(0.025f, 0.035f);
    if (pvars->beam_scroll <= -8.0f) {
        pvars->beam_scroll = pvars->beam_scroll + 8.0f;
    }
}
/* localdecomp:end func_L20_003E9BA8 */

/* localdecomp:start func_L20_003E9E38 */


extern f32 fast_cos(f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_angle(void);
extern s32 timer_tick_short(void *);
extern void rand_direction(void *, f32, f32);
extern struct Particle *particle_spawn_ray(void *, void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void green_orb_lightning_build(struct Moby *);
extern void green_orb_lightning_update(struct Moby *m);
extern void green_orb_lightning_draw(u8 *);
extern void green_orb_glow_draw(struct Moby *obj);
extern void green_orb_warp_draw(struct Moby *p);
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
void green_orb_update(struct Moby *moby) {
    GreenOrbUpdatePvars *pvars = moby->pvar;
    vu0_v4 point;
    vu0_v4 dir;
    s32 i;
    s32 j;
    s32 k;
    struct Particle *particle;
    u8 state;

    pvars->roll_a = angle_add(pvars->roll_a, 0.03490659f);
    pvars->roll_b = angle_add(pvars->roll_b, 0.10471976f);
    state = moby->state;
    switch (state) {
    case 0:
        for (i = 0; i < 12; i++) {
            pvars->beam_spin[i] = rand_range(0.017453294f, 0.05235988f);
            pvars->beam_length = 2.0f;
            point.x = fast_cos(moby->rotation.z);
            point.y = fast_sin(moby->rotation.z);
            point.z = 0.0f;
            vec_sub_ab(&dir, (&final_boss_camera_position), &moby->position);
            vec_set_length(&dir, &dir, 1.0f);
            vec3_cross(&pvars->beams[i], &point, &dir);
            vec_set_length(&pvars->beams[i], &pvars->beams[i], pvars->beam_length);
            vec_rotate_axis(&pvars->beams[i], &pvars->beams[i], &dir, rand_angle());
        }
        green_orb_lightning_build(moby);
        pvars->timer = (pvars->first_time * 5 + 2) / 6;
        moby->state = 2;
        pvars->unk_0C = 2.5f;
        pvars->unk_18 = 1;
        pvars->unk_1A = 1;
        break;
    case 2:
        if (timer_tick_short(&pvars->timer) != 0) {
            moby->state = 3;
            pvars->timer = (pvars->rebuild_time * 5 + 2) / 6;
            green_orb_lightning_build(moby);
        }
        break;
    case 3:
        if (timer_tick_short(&pvars->timer) != 0) {
            if (pvars->repeat != 0) {
                moby->state = 2;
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
        vec_add_ba(&point, &point, &moby->position);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(moby->position));
        sub_003E9E38(&dir, qp, &point);
        vec_set_length(&dir, &dir, 0.015000001f);
        particle = particle_spawn_ray(&point, &dir, 0xC, 3.0f);
        if (particle != 0) {
            particle->color = 0xFF20FF20;
        }
    }
    for (k = 0; k < 1; k++) {
        vu0_q qp;

        rand_direction(&point, 0.025f, 0.15f);
        vec_add_ba(&point, &point, &moby->position);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(moby->position));
        sub_003E9E38(&dir, qp, &point);
        vec_set_length(&dir, &dir, 0.015000001f);
        particle = particle_spawn_ray(&point, &dir, 0xC, 1.5f);
        if (particle != 0) {
            particle->color = 0x7FFFFFFF;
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
#include "vu0.h"

__asm__(".extern D_L20_001DF23C, 4");
__asm__(".extern D_L20_001DF240, 4");
__asm__(".extern D_L20_001D66B0, 16");
extern void shockwave_ring_draw(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);
extern struct DamageRecord *moby_damage_record(s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);

/* Update of the expanding shockwave ring (probably the one `shockwave_ring_spawn` spawns). Each frame
   it grows the radius, removes the moby past the maximum, and otherwise registers the draw
   callback and collides twelve chords of the circle with a damage record. */
void shockwave_ring_update(struct Moby *moby) {
    u8 damage_info[0x30];
    vu0_v4 prev_point;
    vu0_v4 point;
    struct ShockwaveRingVars *pvars;
    struct DamageRecord *owner_record;
    f32 angle;
    f32 step;
    f32 damage;
    s32 i;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        pvars->position = moby->position;
        moby->state = 3;
        pvars->unk_18 = 17;
        break;
    case 3:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (pvars->unk_1C > green_orb_blast_max_radius) {
            moby_remove(moby);
            return;
        }
        draw_callback2_add(shockwave_ring_draw, moby);
        step = green_orb_blast_grow_speed * 0.020000001f;
        pvars->unk_1C = pvars->unk_1C + step;
        pvars->unk_20 = pvars->unk_20 + step;
        damage = 2.0f;
        if (moby->parent != 0) {
            owner_record = moby_damage_record((s32)moby->parent);
            if (owner_record != 0) {
                damage = (f32)owner_record->damage3;
            }
        }
        damage_info_fill(damage_info, moby, 0x08000001, damage, &final_boss_zero_vector);
        angle = 0.0f;
        prev_point.x = fast_cos(angle) * pvars->unk_1C;
        prev_point.y = fast_sin(angle) * pvars->unk_1C;
        prev_point.z = 0.0f;
        angle = 0.5235988f;
        vec_add_ba(&prev_point, &prev_point, &moby->position);
        for (i = 11; i >= 0; i--) {
            point.x = fast_cos(angle) * pvars->unk_1C;
            point.y = fast_sin(angle) * pvars->unk_1C;
            point.z = 0.0f;
            vec_add_ba(&point, &point, &moby->position);
            coll_line(&prev_point, &point, 9, moby, damage_info);
            angle = angle_add(angle, 0.5235988f);
            prev_point = point;
        }
        break;
    }
}
/* localdecomp:end func_L20_003EA258 */

/* localdecomp:start func_L20_003EA488 */
/* Two interleaved UV columns. The assembler uses the size hint for
 * the first column while the compiler addresses the second via $gp. */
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

/*
 * Draws the shockwave as a ring that bends the picture behind it. Three quads rotate through 24
 * steps, first with a fading colour and then with a fixed colour. Each pass has its own quad
 * index.
 */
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
    BigBlastQuad quads[3];
    vu0_v4 matrix[4], step_matrix[4];
    vu0_v4 step_angles, edge_start, edge_end;
    struct Moby *moby = moby_ptr;
    struct ShockwaveRingVars *pvars = moby->pvar;
    f32 fade, phase;
    s32 i, j, k, step, color, quad_index;
    s32 mode = 1;
    s32 blend = 3;
    s32 fix = 0x80;

    *(vu0_q *)&step_angles = 0;
    step_angles.z = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
    mat4_from_mat3(matrix, moby->parent->matrix);
    matrix[3] = moby->position;
    matrix[3].w = 1.0f;
    matrix_from_angles(step_matrix, &step_angles);
    fade = (green_orb_blast_max_radius - pvars->unk_1C) * 0.5f;
    phase = pvars->unk_20 - (s32)pvars->unk_20;
    if (fade > 1.0f) fade = 1.0f;
    else if (fade < 0.0f) fade = 0.0f;
    for (i = 0; i < 3; i++) {
        f32 angle, nextAngle, radius, off;
        quads[i].tex0 = fx_tex0(D_L20_001DF24C_003EA488);
        quads[i].unk_80 = 0xFF9000000260UL;
        quads[i].unk_70 = 5;
        quads[i].gif = ((unsigned long)shockwave_ring_alpha_b << 2) | ((unsigned long)shockwave_ring_alpha_d << 6) | (0x8000UL << 24);
        radius = pvars->unk_1C - i * 0.05f;
        angle = i * DEG_TO_RAD(5.0f);
        nextAngle = angle_add(angle, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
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
        quads[i].v[1] = edge_start;
        quads[i].v[1].z = -off;
        quads[i].v[2] = edge_end;
        quads[i].v[2].z = off;
        quads[i].v[3] = edge_end;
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
        radius = pvars->unk_1C - quad_index * 0.05f;
        angle = quad_index * DEG_TO_RAD(5.0f);
        nextAngle = angle_add(angle, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
        edge_start.x = fast_cos(angle) * radius;
        edge_start.y = fast_sin(angle) * radius;
        edge_start.z = 0;
        edge_start.w = 1;
        edge_end.x = fast_cos(nextAngle) * radius;
        edge_end.y = fast_sin(nextAngle) * radius;
        edge_end.z = 0;
        edge_end.w = 1;
        off = phase * 0.75f;
        quads[quad_index].v[0] = edge_start;
        quads[quad_index].v[0].z = off;
        quads[quad_index].v[1] = edge_start;
        quads[quad_index].v[1].z = -off;
        quads[quad_index].v[2] = edge_end;
        quads[quad_index].v[2].z = off;
        quads[quad_index].v[3] = edge_end;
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


extern struct Moby *moby_spawn(s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);

/* Spawns a shockwave ring (class 0x1D26) at `pos` for `parent`, with radius 2, and hits what is
   within 2 units at once. Returns the moby, or 0 if none was free. */
ShockwaveRingMobyUs *shockwave_ring_spawn(struct Moby *parent, f32 *dir, vu0_q *pos) {
    struct Moby *moby = moby_spawn(0x1D26, 0x40);

    if (moby != 0) {
        ShockwaveRingVarsUs *pvars;
        struct DamageRecord *owner_record;
        f32 damage;

        moby->update_dist = parent->update_dist;
        moby->parent = parent;
        moby->draw_dist = parent->draw_dist;
        moby->in_view = 1;
        moby->state = 0;
        pvars = moby->pvar;
        moby->light = parent->light;
        damage = 2.0f;
        moby->scale = moby->scale * 0.5f;
        *(vu0_q *)&moby->position = *pos;
        pvars->dir = *(vu0_q *)dir;
        moby->rotation.z = fast_atan2(dir[0], dir[1]);
        pvars->pos = *(vu0_q *)&moby->position;
        moby->state = 3;
        pvars->unk_18 = 0x11;
        if (moby->parent != 0) {
            owner_record = moby_damage_record((s32)moby->parent);
            if (owner_record != 0) {
                damage = owner_record->damage3;
            }
        }
        class_sound_play(0x12, 0, moby, 0x1AFD);
        ball_damage_pushed(moby, &moby->position, 2.0f, 1, damage, 1.0f, 0, 1, 0);
        pvars->unk_1C = 2.0f;
    }
    return moby;
}
/* localdecomp:end func_L20_003EAA70 */

/* localdecomp:start func_L20_003EABD8 */

extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern s32 timer_tick(void *);
extern s32 drop_missile_pick_target(void *pv, struct DropMissilePickTargetVars *qv);
extern s32 moby_play_sound(s32, s32, void *);
extern void drop_target_marker_draw(void);
extern s32 moby_state_entered(void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void moby_set_triggered(void *, s32);
extern void *boss_explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void drop_missile_trail(struct Moby *arg0, struct DropMissileVars *arg1);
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
extern struct Hero hero;

/* Update of the drop missile. It climbs, picks a spot near the hero, marks it, then falls onto
   it from above and explodes on hitting anything or when its time runs out; after that it is
   removed. Flags the owner if the blast reached the hero. */
void drop_missile_update(DropMissileMobyUs *moby) {
    struct DropMissileVars2 *pvars = (struct DropMissileVars2 *)moby->vars;
    vu0_v4 next_pos;
    DropMissileDamageInfoUs damage_info;
    vu0_v4 heading;
    f32 t;
    f32 k;
    f32 gravity;
    s32 hit;
    s32 hit_count;
    s32 i;
    void *o;
    struct Moby *hit_moby;

    /* pvars: +0x0 frame timer, +0x4 damage, +0x8 launch speed, +0x10 velocity, +0x20 target
       point, +0x30 exhaust trail. States: 1 climb, 2 pick a target, 3-4 mark it, 5 fall, 6
       finished. */
    switch (moby->state) {
    case 1:
        k = (f32)*(s32 *)pvars / (f32)drop_missile_climb_frames;
        *(f32 *)&moby->scale = ((struct MobyClass *)moby->cls)->scale * drop_missile_scale * k;
        *(s16 *)&pvars->unk_38 = (f32)D_L20_001DF2C0 * k;
        pvars->unk_3A = (f32)D_L20_001DF2C2 * k;
        vec_set_length(&heading, &pvars->push, 1.0f);
        dir_turn_towards(&heading, &heading, drop_missile_climb_direction, 1, drop_missile_climb_turn_share);
        vec_set_length(&pvars->push, &heading, vec_length(&pvars->push));
        moby->rot[2] = fast_atan2(pvars->push.x, pvars->push.y);
        moby->rot[1] = -fast_atan2(vec_length_xy(&pvars->push), pvars->push.z);
        vec_add_ba(&next_pos, &moby->pos, &pvars->push);
        moby->rot[0] = angle_add(moby->rot[0], drop_missile_roll_speed);
        mat3_from_euler_vu0(moby->mtx, moby->rot);
        moby->pos = next_pos;
        drop_missile_trail(moby, pvars);
        if (timer_tick(pvars)) {
            moby_set_state(moby, 2, -1);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->collision = 0;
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
            struct DropMissileRecord *c;
            u8 *vel = &pvars->push;
            moby_set_state(moby, 5, -1);
            moby->flags &= ~0x41;
            c = (struct DropMissileRecord *)moby->cls;
            moby->flags |= c->unk_44 & 0x1000;
            moby->collision = c->unk_10;
            qzero(vel);
            pvars->push.z = -pvars->unk_08;
            moby->rot[2] = fast_atan2(pvars->push.x, pvars->push.y);
            moby->rot[1] = -fast_atan2(vec_length_xy(vel), pvars->push.z);
            mat3_from_euler_vu0(moby->mtx, moby->rot);
            *(vu0_q *)&moby->pos = *(vu0_q *)&pvars->unk_20;
            moby->pos.z += drop_missile_fall_start_height;
            *(s32 *)pvars = drop_missile_fall_frames;
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            pvars->unk_40 = 0.0f;
            pvars->unk_44 = 0.0f;
        }
        if (*(s32 *)pvars < 0x11) {
            pvars->unk_40 -= 0.05f;
            if (pvars->unk_40 < 0.0f) {
                pvars->unk_40 = 0.0f;
            }
        } else {
            pvars->unk_40 += 0.05f;
            pvars->unk_44 += 0.15f;
            if (1.0f < pvars->unk_40) {
                pvars->unk_40 = 1.0f;
            }
        }
        if (2.5f < pvars->unk_44) {
            pvars->unk_44 = 2.5f;
        }
        draw_callback2_add(drop_target_marker_draw, moby);
        k = moby->scale / ((struct MobyClass *)moby->cls)->scale + drop_missile_fall_grow_rate * drop_missile_scale;
        if (drop_missile_scale < k) {
            k = drop_missile_scale;
        }
        t = 1.0f / drop_missile_scale;
        gravity = drop_missile_gravity * 0.00040000002f;
        *(f32 *)&moby->scale = ((struct MobyClass *)moby->cls)->scale * k;
        k = k * t;
        *(s16 *)&pvars->unk_38 = (f32)D_L20_001DF2C0 * k;
        pvars->unk_3A = (f32)D_L20_001DF2C2 * k;
        vec_add_ba(&next_pos, &moby->pos, &pvars->push);
        pvars->push.z -= gravity;
        damage_info_fill(&damage_info, moby->owner, 0x8000001, pvars->damage, &pvars->push);
        damage_info.oclass = moby->oclass;
        vec_sub_ab(&damage_info.v, &moby->pos, moby->owner + 0x10);
        damage_info.v.z = 0.0f;
        vec_set_length(&damage_info.v, &damage_info.v, 2.0000002f);
        damage_info.unk_18 = 3;
        damage_info.v.w = 5627.925f;
        damage_info.unk_20 |= 1;
        o = moby->owner;
        moby_list_coll_on();
        hit = coll_line(&moby->pos, &next_pos, 0, o, &damage_info);
        if (hit) {
            hit_moby = final_boss_coll_hit_moby[0];
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_sphere_push(&moby->pos, 1, drop_missile_hit_radius, moby->owner) ||
            timer_tick(pvars)) {
            hit_count = ball_damage(&moby->pos, 0, drop_missile_blast_radius, moby->owner, &damage_info);
            for (i = 0; i < hit_count; i++) {
                s32 *l = coll_query_mobys_final_boss;
                struct Hero *h = &hero;
                if (l[i] == (s32)h->body_moby) {
                    moby_set_triggered(moby->owner, 1);
                }
            }
            moby_play_sound(0, 0, moby);
            boss_explosion_spawn(&moby->pos, 1, 0xF, 10, 10, 10, 0x19, 0, 0.75f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->collision = 0;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 6, -1);
            return;
        }
        moby->pos = next_pos;
        drop_missile_trail(moby, pvars);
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
extern void moby_lights_from_hero(struct Moby *);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);
__asm__(".extern D_L20_001DF280, 4");
__asm__(".extern D_L20_001DF294, 4");
extern u32 drop_missile_exhaust_init[2];
__asm__(".extern D_L20_001DF2B8, 8");

/* Spawns a drop missile (class 0x1D37) at `pos` with initial velocity `dir` and the given
   damage; `aim_at_hero` is stored as a negative damage, which the target picker reads. Returns
   the moby, or 0 if none was free. */
struct Moby *drop_missile_spawn(void *owner, vu0_v4 *pos, f32 *dir, f32 damage, s32 aim_at_hero) {
    struct Moby *moby = moby_spawn(0x1D37, 0x50);
    struct DropMissileVars *pvars;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->parent = owner;
        moby->state = 0;
        pvars = moby->pvar;
        moby_lights_from_hero(moby);
        *(vu0_v4 *)&moby->position = *pos;
        *(vu0_v4 *)&pvars->unk_10 = *(vu0_v4 *)dir;
        pvars->length = vec_length(dir);
        pvars->damage = damage;
        if (aim_at_hero) {
            pvars->damage = -damage;
        }
        moby_set_state(moby, 1, -1);
        pvars->unk_00 = drop_missile_climb_frames;
        moby->mode_flags |= 0x100;
        moby->rotation.x = rand_angle();
        moby->rotation.z = fast_atan2(dir[0], dir[1]);
        moby->rotation.y = -fast_atan2(vec_length_xy(dir), dir[2]);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        moby->scale = moby->pclass->scale * drop_missile_scale;
        copy_memory_aligned(pvars->config, drop_missile_exhaust_init, 0x10);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L20_003EB388 */

/* localdecomp:start func_L20_003EB4E0 */

extern vu0_v4 hero_beam_target_block;
extern vu0_v4 final_boss_coll_hit_point;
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
s32 drop_missile_pick_target(void *moby_ptr, struct DropMissilePickTargetVars *pvars_ptr) {
    struct Moby *moby = moby_ptr;
    struct DropMissilePickTargetVars *pvars = pvars_ptr;
    vu0_v4 target;
    vu0_v4 to_target;
    vu0_v4 best;
    vu0_v4 behind_hero;
    vu0_q hero_pos_quad;
    vu0_q target_quad;
    s32 i;
    struct Moby *ratchet_moby;
    f32 spread;
    f32 owner_distance_sq;

    if (pvars->unk_04 < 0.0f) {
        pvars->unk_04 = -pvars->unk_04;
        target = hero_beam_target_block;
        owner_distance_sq = dist2_xy(&moby->parent->position, &target);
        if (drop_target_min_owner_distance * drop_target_min_owner_distance < owner_distance_sq) {
            target.z += 0.5f;
            owner_distance_sq = ground_l04_height_below(&target);
            if (hero_beam_target_block.z + 64.0f <= owner_distance_sq) {
                target.z = raycast_down_height_front(&target, 0, 0, 0.0f);
                *(vu0_q *)&pvars->unk_20 = *(vu0_q *)&target;
                pvars->unk_20.z += drop_target_ground_lift;
                return 1;
            }
        }
    }
    best.z = -1.0f;
    for (i = 0; i < drop_target_attempts; i++) {
        struct Hero *ratchet = &hero;

        ratchet_moby = ratchet->body_moby;
        if (ratchet_moby != 0) {
            f32 r;
            f32 ang;

            vec_set_length(&behind_hero, &ratchet_moby->matrix[0], -drop_target_behind_hero_distance);
            r = rand_range(0.0f, drop_target_max_radius);
            spread = drop_target_spread_degrees * DEG_TO_RAD(1.0f);
            ang = angle_add(ratchet_moby->rotation.z, rand_range(-spread, spread));
            target.x = fast_cos(ang) * r;
            target.y = fast_sin(ang) * r;
            target.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(hero_pos_quad) : "m"(ratchet->body_center));
            vec_add_ba(&target, &behind_hero, &target);
            add_003EB4E0(&target, hero_pos_quad, &target);
        } else {
            f32 ang = rand_angle();

            target.x = fast_cos(ang) * drop_target_fallback_radius;
            target.y = fast_sin(ang) * drop_target_fallback_radius;
            target.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(target_quad) : "m"(*(vu0_v4 *)&target));
            add_003EB4E0(&target, target_quad, &ratchet->body_center);
        }
        if (dist2_xy(&moby->parent->position, &target) < drop_target_min_owner_distance * drop_target_min_owner_distance) {
        } else {
            if (coll_line(&hero_beam_target_block, &target, 2, 0, 0) != 0) {
                vec_sub_ba(&to_target, &target, &hero_beam_target_block);
                vec_set_length(&target, &to_target, -drop_marker_size);
                vec_add_ab(&target, &target, &final_boss_coll_hit_point);
            }
            target.z = raycast_down_height_front(&target, 0, 0, 0.0f);
            if (drop_target_min_depth_below_hero < ratchet->body_center.z - target.z && best.z < target.z) {
                best = target;
            }
            *(vu0_q *)&pvars->unk_20 = *(vu0_q *)&target;
            pvars->unk_20.z += drop_target_ground_lift;
            return 1;
        }
    }
    if (0.0f <= best.z) {
        *(vu0_q *)&pvars->unk_20 = *(vu0_q *)&best;
        pvars->unk_20.z += drop_target_ground_lift;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L20_003EB4E0 */

/* localdecomp:start func_L20_003EB838 */
typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ f32 velocity_x;
    /* 0x14 */ f32 k1;
    /* 0x18 */ f32 k2;
} Loc38;

extern s32 frame_counter;
extern struct Particle *particle_spawn_jet(void *a0, void *a1, void *a2, void *a3, s32 a4);

/* Every fourth frame, spawns an exhaust jet for the drop missile, thrown back against its
   velocity with a little random spread. */
void drop_missile_trail(struct Moby *moby, struct DropMissileVars *pvars) {
    Loc38 jet;

    jet.velocity_x = rand_range(-1.0f, -0.9f) * pvars->length;
    jet.k1 = rand_range(-0.05f, 0.05f) * pvars->length;
    jet.k2 = rand_range(-0.05f, 0.05f) * pvars->length;
    vec_sub_ab(&jet.pos, &moby->position, &pvars->unk_10);
    if ((frame_counter & 3) == (((s32)moby >> 8) & 3)) {
        particle_spawn_jet(moby, &jet.pos, &jet.velocity_x, pvars->config, 1);
    }
}
/* localdecomp:end func_L20_003EB838 */
