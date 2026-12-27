#include "common.h"
#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"
#include "vu0.h"

/*
 * NTSC-U version of `hud_counter_init_timed` in src/frontbin/ui/hud_counter_init.c: (frontbin):
 * 180 -> 210.
 */

extern u8 D_1D07B0[], D_1D0900[];
s32 hud_anim_find(s32);
/* localdecomp:start func_U_0038F0C0 */
extern void hud_counter_init(void *);
 

/* Initializes a number counter widget that stays up for 210 frames. */
void hud_counter_init_timed(struct HudCounterWidget2 *p) {
    p->unk_7C = 0xD2;
    p->unk_48 = 0;
    p->unk_4A = 0;
    hud_counter_init(p);
}
/* localdecomp:end func_U_0038F0C0 */
