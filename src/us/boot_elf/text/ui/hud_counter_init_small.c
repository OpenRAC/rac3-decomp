#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"

/*
 * NTSC-U version of `hud_counter_init_small` in src/boot_elf/text/ui/hud_bar_draw.c: (boot_elf):
 * 130 -> 150.
 */

extern u8 D_1D07B0[], D_1D0900[];
s32 hud_anim_find(s32);
extern void hud_counter_init(void *);
/* localdecomp:start func_U_00396688 */
 

/* Initializes a 32 by 32 counter widget with a 150-frame display time. */
void hud_counter_init_small_boot_us(struct HudCounterWidget *p) {
    p->unk_7C = 0x96;
    p->unk_58 = 0x20;
    p->unk_5C = 0x20;
    hud_counter_init(p);
}
/* localdecomp:end func_U_00396688 */
