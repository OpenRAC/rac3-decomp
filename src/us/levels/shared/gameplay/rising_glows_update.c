#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `rising_glows_update`: 60 Hz step 1/60.0f for PAL 0.02f, NTSC-U data
 * addresses.
 */
/* localdecomp:start func_L11_0033C2F8 */
#include "vu0.h"

extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 vec3_dot_us(void *, void *);
extern void rising_glows_advance_us(void *);
extern void rising_glows_draw(void *);
extern void draw_callback2_add(void *, void *);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern u8 coll_hit_point_obani_us[];
extern f32 hero_state86_jump_height_obani_us;
extern s32 level_current_us;
extern u8 hero_position_us[];
extern u8 hero_gravity_down_us[];
extern f32 rising_glows_phase_speed_range_us[2], rising_glows_distance_range_us[2];
extern f32 rising_glows_pulse_degrees_us;
extern s32 rising_glows_pulse_colors_us[2];
__asm__(".extern D_L11_001DCFE8, 8");

/*
 * Update of a level object with four traveling glows. State 0 snaps it to the ground and gives
 * each glow a random speed and distance; state 1 writes pvars +0 to `hero_state86_jump_height`
 * when the hero is within 3 units, and draws the glows and particles while the hero's up vector is
 * turned away from the object's. The color pulses while the object is drawn.
 */
void rising_glows_update_us(struct Moby *obj) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 u20;
    vu0_v4 u30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 u80;
    vu0_v4 u90;
    RisingGlowsUpdateRisingGlowsVars *p;
    s32 i;
    f32 c;
    struct RisingGlowsRatchet *hero;
    u8 state;

    state = obj->state;
    p = obj->pvar;
    switch (state) {
    case 0:
        obj->mode_flags |= 0x100;
        gravity_direction_us(&obj->position, &v0, 0);
        matrix_align_to_down(obj->matrix, &v0, &v1);
        vec_set_length_us(&v40, &obj->matrix[2], 0.5f);
        vec_set_length_us(&v50, &obj->matrix[2], -4.0f);
        vec_add_ba(&v40, &v40, &obj->position);
        vec_add_ba(&v50, &v50, &obj->position);
        if (coll_line_us(&v40, &v50, 2, obj, 0) != 0) {
            *(vu0_q *)&obj->position = *(vu0_q *)coll_hit_point_obani_us;
            vec_set_length_us(&v50, &obj->matrix[2], -0.1f);
            vec_add_ba(&obj->position, &v50, &obj->position);
            gravity_direction_us(&obj->position, &v60, 0);
            matrix_align_to_down(obj->matrix, &v60, &v70);
        }
        moby_set_state(obj, 1, -1);
        obj->draw_dist = 0xFF;
        for (i = 0; i < 4; i++) {
            p->unk_20[i] = (f32)i * 0.25f;
            p->unk_30[i] = rand_range_us(rising_glows_phase_speed_range_us[0], rising_glows_phase_speed_range_us[1]) * NTSC_FRAME_TIME;
            p->unk_10[i] = rand_range_us(rising_glows_distance_range_us[0], rising_glows_distance_range_us[1]);
        }
        break;
    case 1:
        if (level_current_us == 0xB) {
            gravity_direction_us(&obj->position, &v0, 0);
            matrix_align_to_down(obj->matrix, &v0, &v1);
        }
        if (vec_distance_us(hero_position_us, &obj->position) < 3.0f) {
            hero_state86_jump_height_obani_us = p->unk_00;
        }
        hero = hero_position_us - 0x80;
        if (hero->state == 0x86) {
            if (hero->state_timer == state) {
                moby_play_sound_us(0, 0, obj);
            }
        }
        if (vec3_dot_us(&obj->matrix[2], hero_gravity_down_us) < -0.6f) {
            rising_glows_advance_us(obj);
            draw_callback2_add(rising_glows_draw, obj);
        }
        break;
    }
    if (obj->in_view != 0) {
        c = angle_add_us(p->angle, rising_glows_pulse_degrees_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        p->angle = c;
        c = fast_sin_us(c);
        c = c * c;
        c = c * c;
        obj->glow_color = colour_lerp_us(rising_glows_pulse_colors_us[0], rising_glows_pulse_colors_us[1], c * c);
    }
}
/* localdecomp:end func_L11_0033C2F8 */
