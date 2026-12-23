#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_00356318 */
typedef int u128_t_356318 __attribute__((mode(TI)));
extern u8 hero[];
__asm__(".extern D_001D545C, 16");
extern s32 level_current;

extern u8 *coll_hit_moby[];
extern u8 zero_vector[8];
__asm__(".extern D_L04_001D66B0, 16");
__asm__(".extern D_L04_001DD310, 4");
__asm__(".extern D_L04_001DD314, 4");
__asm__(".extern D_L04_001DD318, 4");
extern f32 energy_tube_pulse_rate;
extern f32 energy_tube_scroll_rate;
extern f32 energy_tube_sweep_rate;
extern s32 level_chunk_is_current_at(void *);
extern f32 rand_angle(void);
extern void moby_set_state(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void hero_death_done(void);
extern f32 vec_distance_xy(void *, void *);
extern void moby_remove(void *);
extern void vec4_scale(f32 *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void draw_callback2_add(void *, void *);
extern void energy_tube_draw(void *);
extern f32 approach_float(f32 *, f32, f32);

/* Update of an animated effect that only runs while its chunk of the level is current and is
   removed once the hero comes within 8 units. On level 16, running or leaning into it kills the
   hero. Each frame it advances the turning and scrolling values and queues its draw callback. */
void energy_tube_update(u8 *moby) {
    f32 *pvars = *(f32 **)(moby + 0x68);
    vu0_v4 point;
    vu0_v4 reach;
    u8 damage[0x30];
    vu0_v4 push;
    u8 *hero_data;
    u8 *hero_now;
    f32 frame_time;
    s32 i;
    f32 scroll_step;
    f32 *scroll;

    if (level_chunk_is_current_at(moby + 0x10) == 0)
        return;
    switch (moby[0x20]) {
    case 0:
        pvars[0] = 1.0f;
        pvars[8] = rand_angle();
        pvars[2] = 0.5f;
        pvars[1] = 0.0f;
        pvars[0] = 1.0f;
        for (i = 0; i < 4; i++)
            pvars[4 + i] = 1.0f;
        moby[0x30] = 0xFF;
        moby_set_state(moby, 1, -1);
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        break;
    case 1:
        if (level_current == 0x10) {
            *(u128_t_356318 *)&point = *(u128_t_356318 *)(hero + 0x80);
            hero_data = hero;
            vec_set_length(&reach, *(u8 **)(hero_data + 0x25C0) + 0xE0, 0.75f);
            vec_add_ab(&point, &point, &reach);
            if (coll_sphere_push(&point, 0, *(u8 **)(hero_data + 0x25C0), 0.5f) != 0 && coll_hit_moby[0] != 0 && coll_hit_moby[0] == moby) {
                damage_info_fill(damage, moby, 1, 100.0f, zero_vector);
                *(u16 *)(damage + 0x1A) = *(u16 *)(moby + 0xAA);
                hero_death_done();
            }
            hero_now = hero;
            if (*(u8 **)(hero_now + 0x35C) != 0 && *(u8 **)(hero_now + 0x35C) == moby && *(s32 *)(hero_now + 0x360) != 0) {
                push.x = 0.0f;
                push.y = 1.0f;
                push.z = 0.0f;
                push.w = 1.0f;
                vec_set_length(&push, &push, 10.0f);
                damage_info_fill(damage, moby, 1, 10.0f, &push);
                *(u16 *)(damage + 0x1A) = *(u16 *)(moby + 0xAA);
                hero_death_done();
            }
        }
        break;
    case 2:
        break;
    }
    if (vec_distance_xy(moby + 0x10, hero + 0x80) < 8.0f) {
        moby_remove(moby);
        return;
    }
    if (pvars[0] == 0.0f)
        return;
    frame_time = 0.020000001f;
    vec4_scale(&point.x, moby, 0.0009765625f);
    pvars[8] = angle_add(pvars[8], energy_tube_pulse_rate * 0.017453292f * frame_time);
    pvars[3] = pvars[3] + (energy_tube_scroll_rate + rand_range_signed(0.25f, 0.5f)) * frame_time;
    if (1.0f < pvars[3])
        pvars[3] = pvars[3] - 1.0f;
    scroll_step = energy_tube_sweep_rate * frame_time;
    scroll = pvars + 1;
    for (i = 0; i < 2; i++) {
        *scroll = *scroll + scroll_step;
        if (1.0f < *scroll)
            *scroll = *scroll - 1.0f;
        scroll++;
    }
    draw_callback2_add(energy_tube_draw, moby);
    approach_float(pvars, 1.0f, 0.010000001f);
}
/* localdecomp:end func_L04_00356318 */

/* localdecomp:start func_L04_00356690 */
#include "vu0.h"
typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    u8 pad10[0x10];
    f32 f20;
} EnergyTubeVars;
extern u8 camera_position[];
__asm__(".extern D_L04_001DD370, 4");
__asm__(".extern D_L04_001DD320, 4");
__asm__(".extern D_L04_001DD330, 4");
__asm__(".extern D_L04_001DD350_00356690, 4");
__asm__(".extern D_L04_001DD390, 4");
__asm__(".extern D_L04_001DD3D0, 4");
__asm__(".extern D_L04_001DD410, 4");
__asm__(".extern D_L04_001DD450, 4");
__asm__(".extern D_L04_001DD454, 4");
__asm__(".extern D_L04_001DD458, 4");
__asm__(".extern D_L04_001DD45C, 4");
__asm__(".extern D_L04_001DD460, 4");
extern s32 energy_tube_core_colour_low;
extern s32 energy_tube_core_colour_high;
extern s32 energy_tube_outer_colours[2];
extern s32 energy_tube_core_texture;
extern s32 energy_tube_outer_texture;
extern u8 energy_tube_core_uvs[] __attribute__((section(".sdata")));
extern u8 D_L04_001DD350_00356690[] __attribute__((section(".sdata")));
extern vu0_v4 energy_tube_core_corners[] __attribute__((section(".sdata")));
extern vu0_v4 energy_tube_near_corners[] __attribute__((section(".sdata")));
extern vu0_v4 energy_tube_far_corners[] __attribute__((section(".sdata")));
extern f32 energy_tube_second_ring_height;
extern f32 energy_tube_sweep_height;
extern f32 energy_tube_half_turn_steps;
extern s32 energy_tube_quad_count;
extern s32 energy_tube_segment_count;

/* Draw callback of the effect above: builds seven textured strips facing the camera side, with
   colors pulsing between tuning values and fading with the two scrolling phases, then draws them
   as a ring of quads in two passes. */
void energy_tube_draw(void *moby_arg) {
    extern void mat4_from_mat3(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_to_moby_space(void *, void *, void *, s32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void fx_quad_build(void *, s32, s32, void *, void *, s32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void fx_quad_ring_draw(void *, s32, void *, s32, void *);
    extern void *func_0011A264(void *, s32, s32);
    u8 *moby = moby_arg;
    EnergyTubeVars *pvars;
    vu0_v4 frame[4];
    vu0_v4 to_camera;
    vu0_v4 mesh[7][9];
    s32 fade_colors[2];
    vu0_v4 ring_step;
    vu0_v4 offset;
    vu0_v4 start_offset;
    vu0_v4 k0;
    vu0_v4 k1;
    vu0_v4 z[2];
    vu0_v4 rotation[3];
    s32 core_color, outer_color;
    f32 f, pulse;
    s32 k, i;

    pvars = *(EnergyTubeVars **)(moby + 0x68);
    mat4_from_mat3(&frame[0], moby + 0xC0);
    frame[3] = *(vu0_v4 *)(moby + 0x10);
    frame[3].w = 1.0f;
    vec_set_length(&frame[0], &frame[0], 4.0f);
    vec_set_length(&frame[1], &frame[1], 10.0f);
    vec_sub_ba(&to_camera, camera_position, moby + 0x10);
    vec_to_moby_space(moby, &to_camera, &to_camera, 0);
    if (to_camera.x < 0.0f) {
        vec_scale(&frame[0], &frame[0], -1.0f);
    }
    pulse = fast_sin(pvars->f20) * 0.5f + 0.5f;
    core_color = colour_lerp(energy_tube_core_colour_low, energy_tube_core_colour_high, pulse);
    outer_color = colour_lerp(energy_tube_outer_colours[0], energy_tube_outer_colours[1], pulse);
    f = pvars->f04;
    f = (f < 0.2f) ? 1.0f - f * 5.0f : f;
    fade_colors[0] = colour_lerp(energy_tube_outer_colours[1], energy_tube_outer_colours[1] & 0xFFFFFF, f);
    f = pvars->f08;
    f = (f < 0.2f) ? 1.0f - f * 5.0f : f;
    fade_colors[1] = colour_lerp(energy_tube_outer_colours[1], energy_tube_outer_colours[1] & 0xFFFFFF, f);
    if (pvars->f00 < 1.0f) {
        core_color = colour_lerp(core_color & 0xFFFFFF, core_color, pvars->f00);
        outer_color = colour_lerp(outer_color & 0xFFFFFF, outer_color, pvars->f00);
        fade_colors[0] = colour_lerp(fade_colors[0] & 0xFFFFFF, fade_colors[0], pvars->f00);
        fade_colors[1] = colour_lerp(fade_colors[1] & 0xFFFFFF, fade_colors[1], pvars->f00);
    }
    fx_quad_build(mesh[0], energy_tube_core_texture, core_color, energy_tube_core_uvs, energy_tube_core_corners, 1);
    fx_quad_build(mesh[1], energy_tube_outer_texture, outer_color, D_L04_001DD350_00356690, energy_tube_near_corners, 1);
    fx_quad_build(mesh[2], energy_tube_outer_texture, outer_color, D_L04_001DD350_00356690, energy_tube_far_corners, 1);
    fx_quad_build(mesh[3], energy_tube_outer_texture, fade_colors[0], D_L04_001DD350_00356690, energy_tube_near_corners, 1);
    fx_quad_build(mesh[4], energy_tube_outer_texture, fade_colors[0], D_L04_001DD350_00356690, energy_tube_far_corners, 1);
    fx_quad_build(mesh[5], energy_tube_outer_texture, fade_colors[1], D_L04_001DD350_00356690, energy_tube_near_corners, 1);
    fx_quad_build(mesh[6], energy_tube_outer_texture, fade_colors[1], D_L04_001DD350_00356690, energy_tube_far_corners, 1);
    for (k = 0; k < 4; k++) {
        ((f32 *)&mesh[1][5])[2 * k] += pvars->f0C;
        ((f32 *)&mesh[2][5])[2 * k] -= pvars->f0C;
        ((f32 *)&mesh[3][5])[2 * k] += pvars->f0C;
        ((f32 *)&mesh[4][5])[2 * k] -= pvars->f0C;
        ((f32 *)&mesh[5][5])[2 * k] += pvars->f0C;
        ((f32 *)&mesh[6][5])[2 * k] -= pvars->f0C;
        mesh[3][k].z -= pvars->f04 * energy_tube_sweep_height;
        mesh[4][k].z += pvars->f04 * energy_tube_sweep_height;
        mesh[5][k].z -= pvars->f08 * energy_tube_sweep_height;
        mesh[6][k].z += pvars->f08 * energy_tube_sweep_height;
    }
    *(vu0_q *)&offset = 0;
    *(vu0_q *)&start_offset = 0;
    start_offset.z = energy_tube_second_ring_height;
    offset.z = -3.1415927f / energy_tube_half_turn_steps;
    ring_step = offset;
    offset = start_offset;
    func_0011A264(z, 0, 0x20);
    z[0].z = pvars->f04 * energy_tube_sweep_height;
    z[1].z = pvars->f08 * energy_tube_sweep_height;
    k0 = z[0];
    k1 = z[1];
    mat3_from_euler_vu0(rotation, &ring_step);
    fx_quad_ring_draw(mesh, energy_tube_quad_count, rotation, energy_tube_segment_count, frame);
    for (i = 0; i < 4; i++) {
        vec_add_ba(&mesh[0][i], &energy_tube_core_corners[i], &offset);
        vec_add_ba(&mesh[1][i], &energy_tube_near_corners[i], &offset);
        vec_add_ba(&mesh[2][i], &energy_tube_far_corners[i], &offset);
        vec_add_ba(&mesh[3][i], &energy_tube_near_corners[i], &offset);
        vec_add_ba(&mesh[4][i], &energy_tube_far_corners[i], &offset);
        vec_add_ba(&mesh[5][i], &energy_tube_near_corners[i], &offset);
        vec_add_ba(&mesh[6][i], &energy_tube_far_corners[i], &offset);
        vec_sub_ab(&mesh[3][i], &mesh[3][i], &k0);
        vec_add_ab(&mesh[4][i], &mesh[4][i], &k0);
        vec_sub_ab(&mesh[5][i], &mesh[5][i], &k1);
        vec_add_ab(&mesh[6][i], &mesh[6][i], &k1);
    }
    mat3_from_euler_vu0(rotation, &ring_step);
    fx_quad_ring_draw(mesh, energy_tube_quad_count, rotation, energy_tube_segment_count, frame);
}
/* localdecomp:end func_L04_00356690 */
