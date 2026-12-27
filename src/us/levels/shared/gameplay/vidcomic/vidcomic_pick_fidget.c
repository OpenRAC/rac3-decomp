#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;
#include "vu0.h"
extern struct Pad *hero_pad_us;
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L30_004E1CF0 */
extern struct VidcomicFidgetSlots vidcomic_fidget_slots_us[];
__asm__(".extern D_L30_002F2BB0, 16");
extern f32 rand_range_us(f32, f32);

/* Randomly picks one of up to four free slots in `vidcomic_fidget_slots_us` to trigger, weighting each by
 * 1/(rate*60); writes its index to out and returns 1, or returns 0 when the hero is busy or nothing
 * is chosen. */
s32 vidcomic_pick_fidget_us(s32 *out) {
    s32 idx[20];
    struct VidcomicFidgetSlots *s;
    s32 count = 0;
    s32 i;
    f32 total;
    f32 r;
    struct Hero *h = &hero_us;

    if (h->fidget_cooldown != 0) {
        return 0;
    }
    if ((hero_pad_us->held & 0x20) && h->vidcomic_ammo != 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        s = &vidcomic_fidget_slots_us[i];
        if (s->busy == 0 && s->rate != 0.0f) {
            idx[count++] = i;
        }
    }
    if (count == 0) {
        return 0;
    }
    total = 0.0f;
    for (i = 0; i < count; i++) {
        struct VidcomicFidgetSlots *q = &vidcomic_fidget_slots_us[idx[i]];
        total += 1.0f / (f32)(s32)(q->rate * 60.0f);
    }
    r = rand_range_us(0.0f, 1.0f);
    if (r < total) {
        for (i = 0; i < count; i++) {
            *out = idx[i];
            s = &vidcomic_fidget_slots_us[idx[i]];
            total -= 1.0f / (f32)(s32)(s->rate * 60.0f);
            if (total < r) {
                break;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L30_004E1CF0 */
