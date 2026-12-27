#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"
#include "structs/text_types.h"
#include "structs/ui_types.h"

/* NTSC-U version of `quick_select_ring_init`: (boot_elf): 25 -> 30. */

extern u8 D_1D07B0[], D_1D0900[];
s32 hud_anim_find(s32);
/* localdecomp:start func_U_00393EF8 */
extern void quick_select_fill_slots(s32);
/* Initializes the quick-select ring widget: loads the first ring, sets its size, clears its
   opening state, marks nothing selected (-2) and sets its timer to 30. */
void quick_select_ring_init_boot_us(QuickSelectRingSetup *p) {
    quick_select_fill_slots(0);
    p->unk_58 = 0xD2; p->unk_5C = 0xC8; p->unk_74 = -2; p->unk_78 = 30; p->unk_48 = 0; p->unk_4A = 0; p->unk_70 = 0;
}
/* localdecomp:end func_U_00393EF8 */
