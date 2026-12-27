#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_ui.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 quick_select_pause_active(void);
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern void overlay_answer_clear(void);
/* --- end of declarations from other files --- */

/* declarations of 3E15B0.c's earlier functions (tools/port_from_us.py) */
extern s32 overlay_dialog_state[];


/* localdecomp:start func_003E4178 */
extern struct OverlayDialog overlay_dialog;
 
/* If the overlay is the quick-select pause and at its first step, moves it to the closing step. */
void quick_select_pause_close(void) {
    struct OverlayDialog *overlay = &overlay_dialog;
    if (overlay->state == 7 && overlay->state2 == 1) {
        overlay->state2 = 2;
    }
}
/* localdecomp:end func_003E4178 */

/* localdecomp:start func_003E41A8 */
/* Returns 1 while the overlay state is 7, the quick-select pause. */
s32 quick_select_pause_active(void) {
    return overlay_dialog_state[0] == 7;
}
/* localdecomp:end func_003E41A8 */

/* localdecomp:start func_003E41C0 */
extern s32 quick_select_close_delay;
/* Sets the quick-select pause's closing countdown, `quick_select_close_delay`, to 3 frames. */
void quick_select_pause_start_countdown_front(void) {
    quick_select_close_delay = 3;
}
/* localdecomp:end func_003E41C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E41D0);

/* localdecomp:start func_003E41D8 */
extern s16 overlay_dialog_result[];
 
/* Clears the overlay's chosen result (the halfword at `overlay_dialog` + 0x84). */
void overlay_answer_clear(void) {
    overlay_dialog_result[0] = 0;
}
/* localdecomp:end func_003E41D8 */

/* localdecomp:start func_003E41E8 */
/* Returns the HUD sprite or text id of a digit: the digit plus 0xED1C. */
void *hud_digit_sprite_key(void *digit) {
    return (u8 *)digit + 0xED1C;
}
/* localdecomp:end func_003E41E8 */
