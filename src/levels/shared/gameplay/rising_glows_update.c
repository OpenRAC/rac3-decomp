#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/rising_glows_update.h"

/* localdecomp:start func_L11_0033CFB0 */
#include "vu0.h"
typedef struct {
    f32 f00;
    f32 f04;
    u8 pad08[8];
    f32 f10[4];
    f32 f20[4];
    f32 f30[4];
} RisingGlowsVars;

extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern f32 vec_distance(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 vec3_dot(void *, void *);
extern void rising_glows_advance(void *);
extern void rising_glows_draw_0033CFB0(void *);
extern void draw_callback2_add(void *, void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern u8 coll_hit_point_obani[];
extern f32 hero_state86_jump_height;
extern s32 level_current;
extern u8 hero_position[];
extern u8 hero_gravity_down[];
extern f32 rising_glows_phase_speed_range[2], rising_glows_distance_range[2];
extern f32 rising_glows_pulse_degrees;
extern s32 rising_glows_pulse_colors[2];
__asm__(".extern D_L11_001DCFB8, 8");

/* Update of a level object with four traveling glows. State 0 snaps it to the ground and gives
   each glow a random speed and distance; state 1 writes pvars +0 to `hero_state86_jump_height` when the hero
   is within 3 units, and draws the glows and particles while the hero's up vector is turned away
   from the object's. The color at +0x78 pulses while the object is drawn. */
void rising_glows_update(u8 *moby) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 unused20;
    vu0_v4 unused30;
    vu0_v4 above;
    vu0_v4 below;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 u80;
    vu0_v4 u90;
    RisingGlowsVars *pvars;
    s32 i;
    f32 pulse;
    u8 *ratchet;
    u8 state;

    state = moby[0x20];
    pvars = *(RisingGlowsVars **)(moby + 0x68);
    switch (state) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x100;
        gravity_direction(moby + 0x10, &v0, 0);
        matrix_align_to_down(moby + 0xC0, &v0, &v1);
        vec_set_length(&above, moby + 0xE0, 0.5f);
        vec_set_length(&below, moby + 0xE0, -4.0f);
        vec_add_ba(&above, &above, moby + 0x10);
        vec_add_ba(&below, &below, moby + 0x10);
        if (coll_line(&above, &below, 2, moby, 0) != 0) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)coll_hit_point_obani;
            vec_set_length(&below, moby + 0xE0, -0.1f);
            vec_add_ba(moby + 0x10, &below, moby + 0x10);
            gravity_direction(moby + 0x10, &v60, 0);
            matrix_align_to_down(moby + 0xC0, &v60, &v70);
        }
        moby_set_state(moby, 1, -1);
        *(s16 *)(moby + 0x32) = 0xFF;
        for (i = 0; i < 4; i++) {
            pvars->f20[i] = (f32)i * 0.25f;
            pvars->f30[i] = rand_range(rising_glows_phase_speed_range[0], rising_glows_phase_speed_range[1]) * 0.020000001f;
            pvars->f10[i] = rand_range(rising_glows_distance_range[0], rising_glows_distance_range[1]);
        }
        break;
    case 1:
        if (level_current == 0xB) {
            gravity_direction(moby + 0x10, &v0, 0);
            matrix_align_to_down(moby + 0xC0, &v0, &v1);
        }
        if (vec_distance(hero_position, moby + 0x10) < 3.0f) {
            hero_state86_jump_height = pvars->f00;
        }
        ratchet = hero_position - 0x80;
        if (*(s32 *)(ratchet + 0x25C4) == 0x86) {
            if (*(s32 *)(ratchet + 0x1B8) == state) {
                moby_play_sound(0, 0, moby);
            }
        }
        if (vec3_dot(moby + 0xE0, hero_gravity_down) < -0.6f) {
            rising_glows_advance(moby);
            draw_callback2_add(rising_glows_draw_0033CFB0, moby);
        }
        break;
    }
    if (moby[0x31] != 0) {
        pulse = angle_add(pvars->f04, rising_glows_pulse_degrees * 0.017453292f * 0.020000001f);
        pvars->f04 = pulse;
        pulse = fast_sin(pulse);
        pulse = pulse * pulse;
        pulse = pulse * pulse;
        *(s32 *)(moby + 0x78) = colour_lerp(rising_glows_pulse_colors[0], rising_glows_pulse_colors[1], pulse * pulse);
    }
}
/* localdecomp:end func_L11_0033CFB0 */

/* localdecomp:start func_L11_0033D310 */
#include "vu0.h"
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; u8 *f68; } RisingGlowsAdvanceMoby;
extern s32 rand_below(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 rising_glows_phase_speed_range[2], rising_glows_distance_range[2], rising_glows_particle_speed_range[2], rising_glows_particle_size_range[2], rising_glows_particle_radius_range[2];
extern s32 rising_glows_particle_life_range[2];
__asm__(".extern D_L11_001DCFE0, 8");
extern s32 rising_glows_particle_color_a, rising_glows_particle_color_b, rising_glows_particle_chance;

/* Advances the four glows' phases, giving each a new speed and distance when it wraps, and now
   and then spawns a drifting particle from a random point of a circle around the moby, moving
   along its up axis. */
void rising_glows_advance(void *moby_ptr) {
    RisingGlowsAdvanceMoby *moby = moby_ptr;
    vu0_v4 pos;
    vu0_v4 velocity;
    f32 *phase;
    s32 i;
    s32 life;
    s32 colour;
    f32 angle;
    f32 radius;
    f32 size;

    phase = (f32 *)(moby->f68 + 0x30);
    for (i = 3; i >= 0; i--) {
        phase[-4] += phase[0];
        if (1.0f <= phase[-4]) {
            phase[-4] = 0.0f;
            phase[0] = rand_range(rising_glows_phase_speed_range[0], rising_glows_phase_speed_range[1]) * 0.020000001f;
            phase[-8] = rand_range(rising_glows_distance_range[0], rising_glows_distance_range[1]);
        }
        phase++;
    }
    if (rand_below(rising_glows_particle_chance) == 0) {
        return;
    }
    qzero(&velocity);
    velocity.z = rand_range(rising_glows_particle_speed_range[0], rising_glows_particle_speed_range[1]) * 0.020000001f;
    vec_rotate_by_matrix(&velocity, &velocity, (u8 *)moby + 0xC0);
    angle = rand_angle();
    radius = rand_range(rising_glows_particle_radius_range[0], rising_glows_particle_radius_range[1]);
    pos.x = fast_cos(angle) * radius;
    pos.y = fast_sin(angle) * radius;
    pos.z = 0.0f;
    vec_rotate_by_matrix(&pos, &pos, (u8 *)moby + 0xC0);
    vec_add_ba(&pos, &pos, &moby->pos);
    life = (rand_int(rising_glows_particle_life_range[0], rising_glows_particle_life_range[1]) * 5 + 2) / 6;
    size = rand_range(rising_glows_particle_size_range[0], rising_glows_particle_size_range[1]);
    colour = rand_below(2) ? rising_glows_particle_color_a : rising_glows_particle_color_b;
    particle_spawn_drift(&pos, &velocity, colour, size, life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
}
/* localdecomp:end func_L11_0033D310 */

/* localdecomp:start func_L11_0033D510 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    f32 x10[4];
    f32 x20[4];
} RisingGlowsDrawVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 x10;
    u8 pad20[0x68 - 0x20];
    RisingGlowsDrawVars *x68;
    u8 pad6C[0xC0 - 0x6C];
    u8 xC0[0x40];
} RisingGlowsDrawMoby;

extern f32 rising_glows_sprite_size_from;
extern f32 rising_glows_sprite_size_to;
extern s32 rising_glows_alpha;
extern f32 rising_glows_uv_jitter;
__asm__(".extern D_L11_001DCFF8, 4");
__asm__(".extern D_L11_001DD000, 4");
__asm__(".extern D_L11_001DD004, 4");

extern void rising_glows_set_pixel_test(void);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 lerp(f32, f32, f32);
extern void gfx_draw_billboard_quad_with_uv(vu0_v4 *, s32, s32, f32, f32, f32);

/* Draw callback that draws the four glows at their current distance along the moby's up axis,
   growing with their phase and fading in over the first tenth of it, then out. */
void rising_glows_draw(RisingGlowsDrawMoby *moby) {
    RisingGlowsDrawVars *pvars = moby->x68;
    f32 *phase;
    s32 i;
    vu0_v4 pos;
    vu0_v4 local;
    f32 size;
    f32 phase_value;
    f32 alpha;

    rising_glows_set_pixel_test();
    phase = pvars->x20;
    for (i = 3; i >= 0; i--, phase++) {
        *(vu0_q *)&local = 0;
        local.z = phase[0] * phase[-4];
        pos = local;
        vec_rotate_by_matrix(&pos, &pos, moby->xC0);
        vec_add_ab(&pos, &pos, &moby->x10);
        size = lerp(rising_glows_sprite_size_from, rising_glows_sprite_size_to, *phase);
        phase_value = *phase;
        if (phase_value < 0.1f) {
            alpha = (f32)rising_glows_alpha * phase_value * 10.0f;
        } else {
            alpha = (f32)rising_glows_alpha * (1.0f - phase_value);
        }
        gfx_draw_billboard_quad_with_uv(&pos, (s32)alpha, 0, size, rising_glows_uv_jitter, 0.08f);
    }
}
/* localdecomp:end func_L11_0033D510 */
