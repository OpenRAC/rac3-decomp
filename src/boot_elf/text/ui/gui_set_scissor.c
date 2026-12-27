#include "common.h"
#include "names/boot_elf.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3EAB38.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003EE0F8 */
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern void packet_set_scissor(s32, s32, s32, s32);
/* Sets the drawing scissor to a rectangle given in fractions of the screen. */
void gui_set_scissor_front(f32 left, f32 top, f32 right, f32 bottom) {
    packet_set_scissor((s32)(left * gui_screen_width), (s32)(right * gui_screen_width), (s32)(top * gui_screen_height), (s32)(bottom * gui_screen_height));
}
/* localdecomp:end func_003EE0F8 */
