#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004E5BF0 (src/levels/shared/L30_004E5370.c) */
typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;
extern VidcomicHeroStateView hero_us;
#include "vu0.h"
extern u8 *hero_pad_us;
#include "vu0.h"
extern u8 *hero_pad_us;
extern u8 *hero_pad_us;

/* localdecomp:start func_L30_004E1CF0 */
typedef struct VidcomicFidgetHeroView {
    u8 pad0[0x208];
    s16 h208;
    u8 pad20A[0x1B08 - 0x20A];
    s32 w1B08;
} VidcomicFidgetHeroView;
typedef struct VidcomicFidgetSlot {
    u8 pad0[0x58];
    f32 rate;
    u8 pad5C[4];
    s32 busy;
    u8 pad64[0xC];
} VidcomicFidgetSlot;
extern u8 *hero_pad_us;
extern VidcomicFidgetSlot vidcomic_fidget_slots_us[];
__asm__(".extern D_L30_002F2BB0, 16");
extern f32 func_0037E250(f32, f32);

/* Randomly picks one of up to four free slots in `vidcomic_fidget_slots_us` to trigger, weighting each by
 * 1/(rate*60); writes its index to out and returns 1, or returns 0 when the hero is busy or nothing
 * is chosen. */
s32 vidcomic_pick_fidget(s32 *out) {
    s32 idx[20];
    VidcomicFidgetSlot *s;
    s32 count = 0;
    s32 i;
    f32 total;
    f32 r;
    VidcomicFidgetHeroView *h = (VidcomicFidgetHeroView *)&hero_us;

    if (h->h208 != 0) {
        return 0;
    }
    if ((*(s32 *)(hero_pad_us + 0x1A0) & 0x20) && h->w1B08 != 0) {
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
        VidcomicFidgetSlot *q = &vidcomic_fidget_slots_us[idx[i]];
        total += 1.0f / (f32)(s32)(q->rate * 60.0f);
    }
    r = func_0037E250(0.0f, 1.0f);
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
