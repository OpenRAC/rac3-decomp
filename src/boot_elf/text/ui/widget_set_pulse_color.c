#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/ui_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_highlight_apply_pulse(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003BB948 */
extern f32 highlight_pulse_value;
extern s32 colour_lerp(f32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
/* Colors widget a with a blend of two fixed colors at the current pulse value (`highlight_pulse_value`). */
void gui_highlight_apply_pulse(s32 widget_id) {
    gui_element_set_colour_by_id(widget_id, ((s32 (*)(s32, s32, f32))colour_lerp)(0x20000000, 0x402299DE, highlight_pulse_value));
}
/* localdecomp:end func_003BB948 */
