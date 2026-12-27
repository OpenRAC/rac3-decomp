#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L08_003C57A8 */
#include "vu0.h"
extern u8 hero_position_us[];
extern void alert_group_e81e0(s32, s32);
extern void moby_set_triggered(void *, s32);
extern f32 vec_distance_xy_us(void *, void *);

/*
 * Opens a sliding door: it waits for its group's signal (byte +0xBC), or for the hero to come
 * within 7 units when it has no group, then slides for 36 frames.
 */
void sliding_door_update_us(struct Moby *a0) {
    vu0_v4 a;
    vu0_v4 b;

    if (a0->state == 0) {
        if (a0->group != 0xFF) {
            if (a0->class_byte != 0) {
                if (a0->class_byte != 2) {
                    moby_play_sound_us(0, 0, a0);
                    alert_group_e81e0(a0->group, 2);
                }
                moby_set_state(a0, 1, -1);
                moby_set_triggered(a0, 1);
            }
        } else if (vec_distance_xy_us(&a0->position, hero_position_us) < 7.0f) {
            moby_play_sound_us(0, 0, a0);
            moby_set_state(a0, 1, -1);
            moby_set_triggered(a0, 1);
        }
    }
    if (a0->state == 1) {
        a0->state_time++;
        vec_set_length_us(&a, &a0->matrix[2], 0.058333337f);
        vec_set_length_us(&b, &a0->matrix[0], -0.058333337f);
        vec_add_ab(&a0->position, &a0->position, &a);
        vec_add_ab(&a0->position, &a0->position, &b);
        if (a0->state_time > 30) {
            moby_set_state(a0, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003C57A8 */
