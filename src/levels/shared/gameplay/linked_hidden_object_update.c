#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/shared/gameplay/linked_hidden_object_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

__asm__(".extern D_L03_001DC4B0, 4");

/* localdecomp:start func_L03_00300AD8 */
extern s32 game_mode_current;
extern s32 level_custom_gravity;
extern s32 hero_state[];
extern u8 progress_flags[];
extern s32 level_current;
extern char *moby_array;
__asm__(".extern D_L03_001DF99C, 4");
extern void moby_set_colour(void *, s32, s32, s32);
extern void camera_look_up_reset(s32);
extern void moby_gravity_up(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern f32 angle_add(f32, f32);
extern void camera_look_up_offer(s32, void *);
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern s32 sphere_in_view(void *, void *, f32);
extern void draw_callback3_add(void *, void *);
extern void linked_hidden_object_axis_rings_draw(struct Moby *);
extern void linked_hidden_object_ring_draw(struct Moby *);

/* Updates a moby that is hidden while a progress flag is set and its linked moby is alive; once
   shown it spins (for some classes) and draws an energy effect when near the view. pvars +0x30
   is the flag index (-1 for none) and +0x3C the linked moby's index. */
void linked_hidden_object_update(struct Moby *moby) {
    struct LinkedHiddenObjectVars *pvars = moby->pvar;
    vu0_v4 tmp;
    vu0_v4 rotation[3];
    struct Moby *linked;
    s32 flag_index;
    s32 linked_index;
    u16 flags;
    s16 class_id;
    if (game_mode_current == 2) {
        return;
    }
    switch (moby->state) {
    case 0:
        flags = moby->mode_flags | 0x1000;
        moby->mode_flags = flags;
        flag_index = pvars->flag_index;
        if (flag_index == -1) {
            s32 c = pvars->linked_index;
            if (c == flag_index) goto init;
            linked = moby_array + (c << 8);
            if (linked == 0 || linked->state == 0xFE || linked->state == 0xFD) goto init;
        }
        moby->update_dist = 0xFF;
        moby->mode_flags = flags | 0x41;
        moby->state = 2;
        break;
    init:
        moby_set_colour(moby, 0xC0, 0xC0, 0xC0);
        camera_look_up_reset(0);
        if (level_custom_gravity != 0) {
            moby->mode_flags |= 0x100;
            moby_gravity_up(moby, &tmp, 1);
            matrix_align_to_down(moby->matrix, &tmp, 0);
        }
        moby->state = 1;
        break;
    case 1:
        class_id = moby->oclass;
        if (class_id == 0x323 || class_id == 0x19C4 || class_id == 0x2F6) {
            if (level_custom_gravity != 0) {
                qzero(&tmp);
                tmp.z = 0.0628318563f;
                mat3_from_euler_vu0(rotation, &tmp);
                matrix_multiply(moby->matrix, moby->matrix, rotation);
            } else {
                moby->rotation.z = angle_add(moby->rotation.z, 0.0628318563f);
            }
        }
        if (hero_state[0] != 0x2B) {
            camera_look_up_offer(0, moby);
        }
        break;
    case 2:
        if (progress_flags[pvars->flag_index + level_current * 16] == 0) {
            linked_index = pvars->linked_index;
            if (linked_index == -1) break;
            linked = moby_array + (linked_index << 8);
            if (linked != 0 && linked->state != 0xFE && linked->state != 0xFD) break;
        }
        moby->mode_flags = (moby->mode_flags | 0x1000) & 0xFFBE;
        class_9bb_call_first_handler(moby, &moby->position, &moby->rotation, 0, 0);
        pvars->flag_index = -1;
        moby->state = 0;
        break;
    }
    tmp = moby->position;
    tmp.w = 2.0f;
    if (sphere_in_view(&tmp, 0, 64.0f) > 0) {
        if (moby->oclass != 0x2F6) {
            draw_callback3_add(linked_hidden_object_axis_rings_draw, moby);
        } else {
            draw_callback3_add(linked_hidden_object_ring_draw, moby);
        }
    }
}
/* localdecomp:end func_L03_00300AD8 */

/* localdecomp:start func_L03_00300DA0 */
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void matrix_from_angles(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
extern s32 linked_hidden_object_ring_texture;

/*
 * Draws the moby's scrolling ring effect at both ends of its axis (the direction). pvars +0x40 is
 * the scroll phase, wrapping at 7.
 */
void linked_hidden_object_axis_rings_draw(struct Moby *moby) {
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 axis;
    struct LinkedHiddenObject2Vars *pvars = moby->pvar;
    f32 phase;
    if (pvars == 0 || moby->in_view == 0) {
        return;
    }
    phase = pvars->phase + 0.1f;
    pvars->phase = phase;
    if (phase >= 7.0f) {
        pvars->phase = phase - 7.0f;
    }
    axis = moby->matrix[1];
    angles.x = 0.0f;
    angles.y = -fast_atan2(vec_length_xy(&axis), axis.z) + -DEG_TO_RAD(90.0f);
    angles.z = fast_atan2(axis.x, axis.y);
    angles.w = 1.0f;
    matrix_from_angles(matrix, &angles);
    vec_scale(&axis, &axis, 2.5f);
    vec_add_ba(&matrix[3], &moby->position, &axis);
    vec_scale(&matrix[2], &matrix[2], 2.5f);
    fx_ring_fan(matrix, linked_hidden_object_ring_texture, 0x80084010, 5, 1, pvars->phase);
    vec_scale(&matrix[2], &matrix[2], -1.0f);
    axis = moby->matrix[1];
    vec_scale(&axis, &axis, -2.5f);
    vec_add_ab(&matrix[3], &moby->position, &axis);
    fx_ring_fan(matrix, linked_hidden_object_ring_texture, 0x80084010, 5, 1, pvars->phase);
}
/* localdecomp:end func_L03_00300DA0 */

/* localdecomp:start func_L03_00300F50 */
__asm__(".extern D_L03_001DC4B4, 4");
extern f32 linked_hidden_object_ring_size;

/* Draws the moby's scrolling ring effect at its position, with more rings and a tunable size.
   pvars +0x40 is the scroll phase, wrapping at 7. */
void linked_hidden_object_ring_draw(struct Moby *moby) {
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 axis;
    struct LinkedHiddenObject2Vars *pvars = moby->pvar;
    f32 phase;
    if (pvars == 0 || moby->in_view == 0) {
        return;
    }
    phase = pvars->phase + 0.1f;
    pvars->phase = phase;
    if (phase >= 7.0f) {
        pvars->phase = phase - 7.0f;
    }
    axis = moby->matrix[1];
    angles.x = 0.0f;
    angles.y = -fast_atan2(vec_length_xy(&axis), axis.z) + -DEG_TO_RAD(90.0f);
    angles.z = fast_atan2(axis.x, axis.y);
    angles.w = 1.0f;
    matrix_from_angles(matrix, &angles);
    vec_scale(&axis, &axis, linked_hidden_object_ring_size);
    matrix[3] = moby->position;
    vec_scale(&matrix[2], &matrix[2], linked_hidden_object_ring_size);
    fx_ring_fan(matrix, linked_hidden_object_ring_texture, 0x80084010, 10, 1, pvars->phase);
}
/* localdecomp:end func_L03_00300F50 */
