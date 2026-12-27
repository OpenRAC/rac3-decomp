#include "common.h"
#include "names/frontbin.h"
#include "structs/animation_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 moby_pick_reaction_sequence();
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ MpPickReactionSequenceView *set;
} O3C;
extern f32 rand_range(f32, f32);
/* localdecomp:start func_003C6068 */
/* Picks at random one of the moby's animation sequences whose reaction data has the given kind
   and writes its movement values, randomly varied by 10 to 15 percent, and its index. Returns 0
   if no sequence has that kind. Same code as `moby_pick_reaction_sequence`. */
s32 moby_pick_reaction_sequence(O3C *moby, s32 kind, s32 *sequence_out, f32 *speed_out, f32 *up_speed_out, f32 *o3, f32 *o4, f32 *o5, f32 *o6, f32 *o7, u8 *keyframe_out) {
    KnockbackPickAnimView *info;
    s32 matches = 0;
    s32 pick;
    s32 i;
    s32 j;
    for (j = 0; j < moby->set->n; j++) {
        if (moby->set->arr[j]->e) {
            if (moby->set->arr[j]->e->key == kind) matches++;
        }
    }
    if (matches == 0) return 0;
    pick = func_00382468_a003C6068(matches);
    for (i = 0; i < moby->set->n; i++) {
        info = moby->set->arr[i]->e;
        if (info && info->key == kind) {
            if (pick != 0) {
                pick--;
            } else {
                *speed_out = info->horizontal_speed * 0.020000001f;
                *up_speed_out = info->vertical_speed * 0.020000001f;
                *o3 = info->horizontal_accel * 0.00040000002f;
                *o4 = info->vertical_accel * 0.00040000002f;
                *o7 = info->extra_accel * 0.00040000002f;
                *o5 = info->first_limit;
                *o6 = info->second_limit;
                if (info->start_frame) *keyframe_out = info->start_frame;
                *speed_out = rand_range(*speed_out * 0.87f, *speed_out * 1.13f);
                *up_speed_out = rand_range(*up_speed_out * 0.85f, *up_speed_out * 1.15f);
                *o3 = rand_range(*o3 * 0.85f, *o3 * 1.15f);
                *o7 = rand_range(*o7 * 0.9f, *o7 * 1.1f);
                *sequence_out = i;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003C6068 */
