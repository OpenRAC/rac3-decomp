#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/animation_types.h"

/* NTSC-U version of `moby_pick_reaction_sequence`: (boot_elf), with 60 Hz scales. */

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ MpPickReactionSequenceView *set;
} O3C;
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
/* localdecomp:start func_U_003C62D0 */
s32 moby_pick_reaction_sequence(O3C *obj, s32 key, s32 *idx, f32 *o1, f32 *o2, f32 *o3, f32 *o4, f32 *o5, f32 *o6, f32 *o7, u8 *o8) {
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
    r = rand_below(cnt);
    for (i = 0; i < obj->set->n; i++) {
        e = obj->set->arr[i]->e;
        if (e && e->key == key) {
            if (r != 0) {
                r--;
            } else {
                *o1 = e->horizontal_speed * 0.016666668f;
                *o2 = e->vertical_speed * 0.016666668f;
                *o3 = e->horizontal_accel * 0.00027777778f;
                *o4 = e->vertical_accel * 0.00027777778f;
                *o7 = e->extra_accel * 0.00027777778f;
                *o5 = e->first_limit;
                *o6 = e->second_limit;
                if (e->start_frame) *o8 = e->start_frame;
                *o1 = rand_range(*o1 * 0.87f, *o1 * 1.13f);
                *o2 = rand_range(*o2 * 0.85f, *o2 * 1.15f);
                *o3 = rand_range(*o3 * 0.85f, *o3 * 1.15f);
                *o7 = rand_range(*o7 * 0.9f, *o7 * 1.1f);
                *idx = i;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_U_003C62D0 */
