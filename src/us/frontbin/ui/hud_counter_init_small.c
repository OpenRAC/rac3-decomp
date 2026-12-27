#include "common.h"
#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"

/*
 * NTSC-U version of `hud_counter_init_small` in src/frontbin/ui/hud_bar_draw.c: (frontbin): 130 ->
 * 150.
 */
/* localdecomp:start func_U_00391B30 */
extern void hud_counter_init(void *);
 

/* Initializes a 32 by 32 counter widget that stays up for 150 frames. */
void hud_counter_init_small(struct HudCounterWidget2 *p) {
    p->unk_7C = 0x96;
    p->unk_58 = 0x20;
    p->unk_5C = 0x20;
    hud_counter_init(p);
}
/* localdecomp:end func_U_00391B30 */
