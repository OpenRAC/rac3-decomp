#include "common.h"
#include "names/us/mp_core.h"
#include "structs/animation_types.h"

/* NTSC-U version of func_0029BD28 (src/mp_core/moby/pick_reaction_sequence.c): 0.02 -> 0.0166667; 0.0004 -> 0.000277778 */

extern s32 mp_pick_reaction_sequence_us();

/* localdecomp:start func_U_0029BCB8 */
typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ MpPickReactionSequenceView *set;
} O3C;
extern s32 func_U_0027BCE0();
extern f32 func_U_0027BD58(f32, f32);
/* Choose a random sequence on the moby with the requested reaction type. Write its index, speeds,
   accelerations, limits and any nonzero start frame. Vary the motion slightly. Return 1 on
   success or 0 if no match exists. */
s32 mp_pick_reaction_sequence_us(O3C *obj, s32 key, s32 *idx, f32 *o1, f32 *o2, f32 *o3, f32 *o4, f32 *o5, f32 *o6, f32 *o7, u8 *o8) {
    KnockbackPickAnimView *e;
    s32 cnt = 0;
    s32 r;
    s32 i;
    s32 j;
    for (j = 0; j < obj->set->n; j++) {
        if (obj->set->arr[j]->e) {
            if (obj->set->arr[j]->e->key == key) cnt++;
        }
    }
    if (cnt == 0) return 0;
    r = func_U_0027BCE0(cnt);
    for (i = 0; i < obj->set->n; i++) {
        e = obj->set->arr[i]->e;
        if (e && e->key == key) {
            if (r != 0) {
                r--;
            } else {
                *o1 = e->horizontal_speed * 0.0166666675f;
                *o2 = e->vertical_speed * 0.0166666675f;
                *o3 = e->horizontal_accel * 0.000277777785f;
                *o4 = e->vertical_accel * 0.000277777785f;
                *o7 = e->extra_accel * 0.000277777785f;
                *o5 = e->first_limit;
                *o6 = e->second_limit;
                if (e->start_frame) *o8 = e->start_frame;
                *o1 = func_U_0027BD58(*o1 * 0.87f, *o1 * 1.13f);
                *o2 = func_U_0027BD58(*o2 * 0.85f, *o2 * 1.15f);
                *o3 = func_U_0027BD58(*o3 * 0.85f, *o3 * 1.15f);
                *o7 = func_U_0027BD58(*o7 * 0.9f, *o7 * 1.1f);
                *idx = i;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_U_0029BCB8 */
