#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003A8090 */

extern u8 hero_position[];
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Update of a sliding object: in state 0 waits to be opened (by its group's signal, or by the
   hero coming within 7 units if it has no group), then for 30 frames moves 0.07 a frame along
   its up axis and 0.07 against its x axis. */
void sliding_door_silent_update(struct Moby *moby) {
    vu0_v4 up_step;
    vu0_v4 back_step;
    vu0_v4 step_copy;

    if (moby->state == 0) {
        if (moby->group != 0xFF) {
            if (moby->class_byte != 0) {
                moby_set_state(moby, 1, -1);
                moby_set_triggered(moby, 1);
            } else if (moby_is_triggered(moby) != 0) {
                moby_set_state(moby, 1, -1);
            }
        } else if (vec_distance_xy(&moby->position, hero_position) < 7.0f) {
            moby_set_state(moby, 1, -1);
            moby_set_triggered(moby, 1);
        }
    }
    if (moby->state == 1) {
        (moby->state_time)++;
        vec_set_length(&up_step, &moby->matrix[2], 0.070000008f);
        vec_set_length(&back_step, moby->matrix, -0.070000008f);
        __asm__ __volatile__(
            "lqc2 $vf1, %2\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf2, $vf2, $vf1\n"
            "lqc2 $vf1, %3\n"
            "sqc2 $vf1, %0\n"
            "sqc2 $vf2, %1\n"
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %0\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %1\n"
            : "=m"(step_copy), "+m"(*(vu0_v4 *)&moby->position)
            : "m"(up_step), "m"(back_step)
            : "memory");
        if (moby->state_time >= 31) {
            moby_set_state(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003A8090 */

/* localdecomp:start func_L08_003A81F0 */
#include "vu0.h"

extern s32 moby_play_sound(s32, s32, void *);
extern void alert_group_e81e0(s32, s32);

/*
 * Like `sliding_door_silent_update`, but opening it plays the class's sound 0, and opening by the
 * signal also alerts its group; signal value 2 opens it with neither.
 */
void sliding_door_sounded_update(struct Moby *moby) {
    vu0_v4 up_step;
    vu0_v4 back_step;
    vu0_v4 step_copy;

    if (moby->state == 0) {
        if (moby->group != 0xFF) {
            if (moby->class_byte != 0) {
                if (moby->class_byte != 2) {
                    moby_play_sound(0, 0, moby);
                    alert_group_e81e0(moby->group, 2);
                }
                moby_set_state(moby, 1, -1);
                moby_set_triggered(moby, 1);
            } else if (moby_is_triggered(moby) != 0) {
                moby_set_state(moby, 1, -1);
            }
        } else if (vec_distance_xy(&moby->position, hero_position) < 7.0f) {
            moby_play_sound(0, 0, moby);
            moby_set_state(moby, 1, -1);
            moby_set_triggered(moby, 1);
        }
    }
    if (moby->state == 1) {
        (moby->state_time)++;
        vec_set_length(&up_step, &moby->matrix[2], 0.0700000077f);
        vec_set_length(&back_step, moby->matrix, -0.0700000077f);
        __asm__ __volatile__(
            "lqc2 $vf1, %2\n"
            "lqc2 $vf2, %0\n"
            "vadd.xyz $vf2, $vf2, $vf1\n"
            "lqc2 $vf1, %3\n"
            "sqc2 $vf1, %1\n"
            "sqc2 $vf2, %0\n"
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(moby->position), "+m"(step_copy)
            : "m"(up_step), "m"(back_step));
        if (moby->state_time >= 0x1F) {
            moby_set_state(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003A81F0 */
