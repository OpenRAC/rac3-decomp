#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_state_no_room.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 39BCB0.c's earlier functions */
extern s32 memory_card_type[];

extern s32 memory_card_type[];
extern s32 save_card_step;
/* localdecomp:start func_0039BD20 */
/* from frontbin's func_0039B940 */
extern s32 save_card_step;
__asm__(".extern D_001D4CE8_0039BD20, 16");
extern s32 memory_card_type[];
/* Save screen state 21, not enough room: returns to state 4 when the card is no longer ready. */
void save_card_state_no_room(void) {
    if (memory_card_type[0] != 2) {
        save_card_step = 4;
    }
}
/* localdecomp:end func_0039BD20 */
