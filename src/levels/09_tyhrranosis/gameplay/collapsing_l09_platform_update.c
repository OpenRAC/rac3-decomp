#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_003E8DF8 */
#include "vu0.h"

extern u8 *moby_array;
extern void collapsing_platform_take_damage(u8 *);
extern void collapsing_platform_trigger(void *, s32);
extern void moby_set_state(s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_remove(void *);

/* Update for a collapsing platform. After a delay it sets off up to four neighbouring pieces
   (each with 8 frames less delay), shakes for 75 frames, then drops while tilting and is removed
   after 200 frames. A linked moby is carried along. */
void collapsing_l09_platform_update(u8 *moby) {
    u8 *pvars;
    vu0_v4 offset;
    u8 *carried;

    pvars = *(u8 **)(moby + 0x68);
    collapsing_platform_take_damage(moby);
    switch (moby[0x20]) {
    case 0:
        *(s16 *)(moby + 0x32) = 200;
        moby[0x30] = 200;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(s32 *)(pvars + 0x70) = 0x7D;
        moby_set_state((s32)moby, 1, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(s32 *)(pvars + 0x68) = *(s32 *)(pvars + 0x70);
        }
        if (timer_tick(pvars + 0x68)) {
            moby_set_state((s32)moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            s32 i;
            for (i = 0; i < 4; i++) {
                s32 neighbour_index = *(s32 *)(pvars + 0x40 + i * 4);
                if (neighbour_index != -1) {
                    collapsing_platform_trigger(moby_array + (neighbour_index << 8), *(s32 *)(pvars + 0x70) - 8);
                }
            }
            if (*(s32 *)(pvars + 0x60) != -1) {
                u8 *e = moby_array + (*(s32 *)(pvars + 0x60) << 8);
                u8 *e2 = moby_array + (**(s32 **)(e + 0x68) << 8);
                *(s32 *)(*(u8 **)(e2 + 0x68) + 0xDC) = 8;
            }
            *(s32 *)(pvars + 0x68) = 0x4B;
        }
        if (timer_tick(pvars + 0x68)) {
            moby_set_state((s32)moby, 4, -1);
            break;
        }
        if (*(s16 *)(pvars + 0x66) != 0) {
            *(vu0_q *)(pvars + 0x50) = *(vu0_q *)(moby + 0x10);
            vec_random_direction_length(&offset, 0.0f, 0.1f);
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            if (*(s32 *)(pvars + 0x60) != -1) {
                carried = moby_array + (*(s32 *)(pvars + 0x60) << 8);
                vec_add_ba(carried + 0x10, carried + 0x10, &offset);
            }
            *(s16 *)(pvars + 0x66) = 0;
        } else {
            vec_sub_ab(&offset, pvars + 0x50, moby + 0x10);
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(pvars + 0x50);
            if (*(s32 *)(pvars + 0x60) != -1) {
                carried = moby_array + (*(s32 *)(pvars + 0x60) << 8);
                vec_add_ba(carried + 0x10, carried + 0x10, &offset);
            }
            *(s16 *)(pvars + 0x66) = 1;
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            vec_sub_ab(&offset, pvars + 0x50, moby + 0x10);
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(pvars + 0x50);
            if (*(s32 *)(pvars + 0x60) != -1) {
                u8 *o = moby_array + (*(s32 *)(pvars + 0x60) << 8);
                vec_add_ba(o + 0x10, o + 0x10, &offset);
            }
            *(s16 *)(pvars + 0x66) = 1;
            *(f32 *)(pvars + 0x74) = rand_range_signed(0.1f, 0.5f) * 0.017453292f;
            *(f32 *)(pvars + 0x78) = rand_range_signed(0.1f, 0.5f) * 0.017453292f;
            *(s32 *)(pvars + 0x68) = 200;
        }
        {
            /* The test below sets the vertical speed to this on the first frame, so the piece
               falls at a constant rate. */
            f32 fall_speed = -0.19600002f;
            *(f32 *)(pvars + 0x6C) = *(f32 *)(pvars + 0x6C) + -0.00392f;
            if (fall_speed < *(f32 *)(pvars + 0x6C)) {
                *(f32 *)(pvars + 0x6C) = fall_speed;
            }
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x6C);
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x74));
        *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x78));
        if (*(s32 *)(pvars + 0x60) != -1) {
            u8 *o = moby_array + (*(s32 *)(pvars + 0x60) << 8);
            *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) + *(f32 *)(pvars + 0x6C);
        }
        if (timer_tick(pvars + 0x68)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L09_003E8DF8 */
