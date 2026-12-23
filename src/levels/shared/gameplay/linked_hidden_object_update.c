#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/shared/gameplay/linked_hidden_object_update.h"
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
extern void linked_hidden_object_axis_rings_draw(u8 *);
extern void linked_hidden_object_ring_draw(u8 *);

/* Updates a moby that is hidden while a progress flag is set and its linked moby is alive; once
   shown it spins (for some classes) and draws an energy effect when near the view. pvars +0x30
   is the flag index (-1 for none) and +0x3C the linked moby's index. */
void linked_hidden_object_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 tmp;
    vu0_v4 rotation[3];
    u8 *linked;
    s32 flag_index;
    s32 linked_index;
    u16 flags;
    s16 class_id;
    if (game_mode_current == 2) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        flags = *(u16 *)(moby + 0x34) | 0x1000;
        *(u16 *)(moby + 0x34) = flags;
        flag_index = *(s32 *)(pvars + 0x30);
        if (flag_index == -1) {
            s32 c = *(s32 *)(pvars + 0x3C);
            if (c == flag_index) goto init;
            linked = moby_array + (c << 8);
            if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) goto init;
        }
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x34) = flags | 0x41;
        moby[0x20] = 2;
        break;
    init:
        moby_set_colour(moby, 0xC0, 0xC0, 0xC0);
        camera_look_up_reset(0);
        if (level_custom_gravity != 0) {
            *(u16 *)(moby + 0x34) |= 0x100;
            moby_gravity_up(moby, &tmp, 1);
            matrix_align_to_down(moby + 0xC0, &tmp, 0);
        }
        moby[0x20] = 1;
        break;
    case 1:
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0x323 || class_id == 0x19C4 || class_id == 0x2F6) {
            if (level_custom_gravity != 0) {
                qzero(&tmp);
                tmp.z = 0.0628318563f;
                mat3_from_euler_vu0(rotation, &tmp);
                matrix_multiply(moby + 0xC0, moby + 0xC0, rotation);
            } else {
                *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.0628318563f);
            }
        }
        if (hero_state[0] != 0x2B) {
            camera_look_up_offer(0, moby);
        }
        break;
    case 2:
        if (progress_flags[*(s32 *)(pvars + 0x30) + level_current * 16] == 0) {
            linked_index = *(s32 *)(pvars + 0x3C);
            if (linked_index == -1) break;
            linked = moby_array + (linked_index << 8);
            if (linked != 0 && linked[0x20] != 0xFE && linked[0x20] != 0xFD) break;
        }
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x1000) & 0xFFBE;
        class_9bb_call_first_handler(moby, moby + 0x10, moby + 0xF0, 0, 0);
        *(s32 *)(pvars + 0x30) = -1;
        moby[0x20] = 0;
        break;
    }
    *(vu0_q *)&tmp = *(vu0_q *)(moby + 0x10);
    tmp.w = 2.0f;
    if (sphere_in_view(&tmp, 0, 64.0f) > 0) {
        if (*(s16 *)(moby + 0xAA) != 0x2F6) {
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

/* Draws the moby's scrolling ring effect at both ends of its axis (the direction at +0xD0).
   pvars +0x40 is the scroll phase, wrapping at 7. */
void linked_hidden_object_axis_rings_draw(u8 *moby) {
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 axis;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 phase;
    if (pvars == 0 || moby[0x31] == 0) {
        return;
    }
    phase = *(f32 *)(pvars + 0x40) + 0.1f;
    *(f32 *)(pvars + 0x40) = phase;
    if (phase >= 7.0f) {
        *(f32 *)(pvars + 0x40) = phase - 7.0f;
    }
    *(vu0_q *)&axis = *(vu0_q *)(moby + 0xD0);
    angles.x = 0.0f;
    angles.y = -fast_atan2(vec_length_xy(&axis), axis.z) + -1.5707964f;
    angles.z = fast_atan2(axis.x, axis.y);
    angles.w = 1.0f;
    matrix_from_angles(matrix, &angles);
    vec_scale(&axis, &axis, 2.5f);
    vec_add_ba(&matrix[3], moby + 0x10, &axis);
    vec_scale(&matrix[2], &matrix[2], 2.5f);
    fx_ring_fan(matrix, linked_hidden_object_ring_texture, 0x80084010, 5, 1, *(f32 *)(pvars + 0x40));
    vec_scale(&matrix[2], &matrix[2], -1.0f);
    *(vu0_q *)&axis = *(vu0_q *)(moby + 0xD0);
    vec_scale(&axis, &axis, -2.5f);
    vec_add_ab(&matrix[3], moby + 0x10, &axis);
    fx_ring_fan(matrix, linked_hidden_object_ring_texture, 0x80084010, 5, 1, *(f32 *)(pvars + 0x40));
}
/* localdecomp:end func_L03_00300DA0 */

/* localdecomp:start func_L03_00300F50 */
__asm__(".extern D_L03_001DC4B4, 4");
extern f32 linked_hidden_object_ring_size;

/* Draws the moby's scrolling ring effect at its position, with more rings and a tunable size.
   pvars +0x40 is the scroll phase, wrapping at 7. */
void linked_hidden_object_ring_draw(u8 *moby) {
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 axis;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 phase;
    if (pvars == 0 || moby[0x31] == 0) {
        return;
    }
    phase = *(f32 *)(pvars + 0x40) + 0.1f;
    *(f32 *)(pvars + 0x40) = phase;
    if (phase >= 7.0f) {
        *(f32 *)(pvars + 0x40) = phase - 7.0f;
    }
    *(vu0_q *)&axis = *(vu0_q *)(moby + 0xD0);
    angles.x = 0.0f;
    angles.y = -fast_atan2(vec_length_xy(&axis), axis.z) + -1.5707964f;
    angles.z = fast_atan2(axis.x, axis.y);
    angles.w = 1.0f;
    matrix_from_angles(matrix, &angles);
    vec_scale(&axis, &axis, linked_hidden_object_ring_size);
    *(vu0_q *)&matrix[3] = *(vu0_q *)(moby + 0x10);
    vec_scale(&matrix[2], &matrix[2], linked_hidden_object_ring_size);
    fx_ring_fan(matrix, linked_hidden_object_ring_texture, 0x80084010, 10, 1, *(f32 *)(pvars + 0x40));
}
/* localdecomp:end func_L03_00300F50 */
