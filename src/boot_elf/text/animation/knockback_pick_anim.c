#include "common.h"
#include "names/boot_elf.h"
#include "structs/animation_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 moby_pick_reaction_sequence();
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ MpPickReactionSequenceView *set;
} O3C;
extern s32 rand_below();
extern f32 rand_range(f32, f32);
/* localdecomp:start func_003C6420 */
/* Picks at random one of the moby's animation sequences tagged with the knockback type key and
   reads its parameters, with some random spread on the speeds. Returns 1 with the sequence in
   idx, or 0 if none has that type. */
s32 moby_pick_reaction_sequence(O3C *moby, s32 key, s32 *seq_out, f32 *speed, f32 *up_speed, f32 *o3, f32 *o4, f32 *o5, f32 *o6, f32 *o7, u8 *start_key) {
    KnockbackPickAnimView *e;
    s32 matches = 0;
    s32 pick;
    s32 i;
    s32 j;
    for (j = 0; j < moby->set->n; j++) {
        if (moby->set->arr[j]->e) {
            if (moby->set->arr[j]->e->key == key) matches++;
        }
    }
    if (matches == 0) return 0;
    pick = rand_below(matches);
    for (i = 0; i < moby->set->n; i++) {
        e = moby->set->arr[i]->e;
        if (e && e->key == key) {
            if (pick != 0) {
                pick--;
            } else {
                *speed = e->horizontal_speed * 0.020000001f;
                *up_speed = e->vertical_speed * 0.020000001f;
                *o3 = e->horizontal_accel * 0.00040000002f;
                *o4 = e->vertical_accel * 0.00040000002f;
                *o7 = e->extra_accel * 0.00040000002f;
                *o5 = e->first_limit;
                *o6 = e->second_limit;
                if (e->start_frame) *start_key = e->start_frame;
                *speed = rand_range(*speed * 0.87f, *speed * 1.13f);
                *up_speed = rand_range(*up_speed * 0.85f, *up_speed * 1.15f);
                *o3 = rand_range(*o3 * 0.85f, *o3 * 1.15f);
                *o7 = rand_range(*o7 * 0.9f, *o7 * 1.1f);
                *seq_out = i;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003C6420 */
