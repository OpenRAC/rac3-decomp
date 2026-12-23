#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_draw_framed_message.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AF7C0 */
/* forwards its ten arguments to `draw_framed_message` with the object at `hud_gui` + 0x1FCA8 in front.
   Retail saves $s0, $s1 and $ra with sq (config/boot_elf/sq_ra_funcs.txt), which needs a file
   without -fopt-stack. */
extern s32 hud_gui;
__asm__(".extern D_001D5C78, 16");
extern void draw_framed_message();
void gui_draw_framed_message(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, u8 a9) {
    if (hud_gui != 0) {
        draw_framed_message(hud_gui + 0x1FCA8, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
    }
}
/* localdecomp:end func_003AF7C0 */
