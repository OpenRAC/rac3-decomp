#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

extern u8 hero_position_us[];
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L08_003A63F8 */
#include "vu0.h"

extern s32 moby_play_sound_us(s32, s32, void *);
extern void alert_group_e81e0(s32, s32);

/*
 * Like `sliding_door_silent_update`, but opening it plays the class's sound 0, and opening by the
 * signal also alerts its group; signal value 2 opens it with neither.
 */
void sliding_door_sounded_update_us(struct SlidingDoorSoundedRecord *o) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;

    if (o->unk_20 == 0) {
        if (o->group != 0xFF) {
            if (o->unk_BC != 0) {
                if (o->unk_BC != 2) {
                    moby_play_sound_us(0, 0, o);
                    alert_group_e81e0(o->group, 2);
                }
                moby_set_state(o, 1, -1);
                moby_set_triggered(o, 1);
            } else if (moby_is_triggered(o) != 0) {
                moby_set_state(o, 1, -1);
            }
        } else if (vec_distance_xy_us(&o->unk_10, hero_position_us) < 7.0f) {
            moby_play_sound_us(0, 0, o);
            moby_set_state(o, 1, -1);
            moby_set_triggered(o, 1);
        }
    }
    if (o->unk_20 == 1) {
        (o->counter)++;
        vec_set_length_us(&a, (u8 *)o + 0xE0, 0.058333337f);
        vec_set_length_us(&b, (u8 *)o + 0xC0, -0.058333337f);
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
            : "+m"(o->unk_10), "+m"(c)
            : "m"(a), "m"(b));
        if (o->counter >= 0x1F) {
            moby_set_state(o, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003A63F8 */
