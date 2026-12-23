#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/clank_ring_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00395328 */

/* US draft of `clank_ring_init` (rac3-uya-decomp func_00395240, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */
extern s32 ring_slot_count[];
extern s32 ring_slot_tables[];
extern s32 clank_ring_slot_pages;
extern s32 quick_select_page;
/* Initializes Clank's four-slot ring widget: four slots, the first page, and the same size and
   fade state as the quick-select ring. */
void clank_ring_init(u8 *widget) {
    ring_slot_count[0] = 4;
    ring_slot_tables[0] = (s32)&clank_ring_slot_pages;
    *(s32 *)(widget + 0x58) = 0xD2;
    *(s32 *)(widget + 0x5C) = 0xC8;
    *(s32 *)(widget + 0x74) = -2;
    *(s16 *)(widget + 0x48) = 0;
    *(s16 *)(widget + 0x4A) = 0;
    *(s32 *)(widget + 0x78) = 0x19;
    quick_select_page = 0;
}
/* localdecomp:end func_00395328 */
