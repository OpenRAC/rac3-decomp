#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/quick_select_ring_init_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393FC8 */
/* `quick_select_ring_init` (PAL): US draft of rac3-uya-decomp func_00393EF8, names moved to PAL addresses.
   The only PAL change is the last constant: w78 = 25 (0x19) instead of the US 30 (0x1e). */
typedef struct { u8 pad[0x48]; s16 h48; s16 h4A; u8 p2[0x58-0x4C]; s32 w58; s32 w5C; u8 p3[0x70-0x60]; s32 w70; s32 w74; s32 w78; } QuickSelectRingSetup;
extern void quick_select_fill_slots(s32);
/* Initializes the quick-select ring widget: loads the first ring and sets its size, position
   flags and fade state. */
void quick_select_ring_init(QuickSelectRingSetup *widget) {
    quick_select_fill_slots(0);
    widget->w58 = 0xD2; widget->w5C = 0xC8; widget->w74 = -2; widget->w78 = 25; widget->h48 = 0; widget->h4A = 0; widget->w70 = 0;
}
/* localdecomp:end func_00393FC8 */
