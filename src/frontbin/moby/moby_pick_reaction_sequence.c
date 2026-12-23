#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_pick_reaction_sequence.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 moby_pick_reaction_sequence();
/* --- end of declarations from other files --- */

typedef struct { u8 key; u8 b1; u8 pad[2]; f32 f4, f8, fC, f10, f14, f18, f1C; } E3C;
typedef struct { u8 pad[0x14]; E3C *e; } P3C;
typedef struct { u8 pad[0xC]; u8 n; u8 pad2[0x3B]; P3C *arr[1]; } S3C;
typedef struct { u8 pad[0x24]; S3C *set; } O3C;
extern s32 rand_below();
extern f32 rand_range(f32, f32);
/* localdecomp:start func_003C6068 */
/* Picks at random one of the moby's animation sequences whose reaction data has the given kind
   and writes its movement values, randomly varied by 10 to 15 percent, and its index. Returns 0
   if no sequence has that kind. Same code as func_003C6420. */
s32 moby_pick_reaction_sequence(O3C *moby, s32 kind, s32 *sequence_out, f32 *speed_out, f32 *up_speed_out, f32 *o3, f32 *o4, f32 *o5, f32 *o6, f32 *o7, u8 *keyframe_out) {
    E3C *info;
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
                *speed_out = info->f8 * 0.020000001f;
                *up_speed_out = info->fC * 0.020000001f;
                *o3 = info->f10 * 0.00040000002f;
                *o4 = info->f14 * 0.00040000002f;
                *o7 = info->f4 * 0.00040000002f;
                *o5 = info->f18;
                *o6 = info->f1C;
                if (info->b1) *keyframe_out = info->b1;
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
