#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/animation/knockback_pick_anim.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 moby_pick_reaction_sequence();
/* --- end of declarations from other files --- */

typedef struct { u8 key; u8 b1; u8 pad[2]; f32 f4, f8, fC, f10, f14, f18, f1C; } E3C;
typedef struct { u8 pad[0x14]; E3C *e; } P3C;
typedef struct { u8 pad[0xC]; u8 n; u8 pad2[0x3B]; P3C *arr[1]; } S3C;
typedef struct { u8 pad[0x24]; S3C *set; } O3C;
extern s32 rand_below();
extern f32 rand_range(f32, f32);
/* localdecomp:start func_003C6420 */
/* Picks at random one of the moby's animation sequences tagged with the knockback type key and
   reads its parameters, with some random spread on the speeds. Returns 1 with the sequence in
   idx, or 0 if none has that type. */
s32 moby_pick_reaction_sequence(O3C *moby, s32 key, s32 *seq_out, f32 *speed, f32 *up_speed, f32 *o3, f32 *o4, f32 *o5, f32 *o6, f32 *o7, u8 *start_key) {
    E3C *e;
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
                *speed = e->f8 * 0.020000001f;
                *up_speed = e->fC * 0.020000001f;
                *o3 = e->f10 * 0.00040000002f;
                *o4 = e->f14 * 0.00040000002f;
                *o7 = e->f4 * 0.00040000002f;
                *o5 = e->f18;
                *o6 = e->f1C;
                if (e->b1) *start_key = e->b1;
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
