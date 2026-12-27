#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"

/*
 * NTSC-U version of `hud_counter_init_timed` in src/boot_elf/text/ui/hud_counter_init.c:
 * (boot_elf): 180 -> 210.
 */

extern u8 D_1D07B0[], D_1D0900[];
s32 hud_anim_find(s32);
/* localdecomp:start func_U_00393C18 */
extern void hud_counter_init(void *);
 

/* Initializes a number counter with a 210-frame display time. */
void hud_counter_init_timed_boot_us(struct HudCounterWidget *p) {
    p->unk_7C = 0xD2;
    p->unk_48 = 0;
    p->unk_4A = 0;
    hud_counter_init(p);
}
/* localdecomp:end func_U_00393C18 */
