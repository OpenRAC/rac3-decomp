#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/quick_select_pause_close.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 quick_select_pause_active(void);
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern void overlay_answer_clear(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E3DC0 */
typedef struct { u8 pad[0x40]; s32 f40; u8 pad2[0x14]; s32 f58; } OverlayDialog;
extern OverlayDialog overlay_state;
 
/* When the overlay is in state 7 (the quick-select pause) at step 1, moves it on to step 2. */
void quick_select_pause_close(void) {
    OverlayDialog *overlay = &overlay_state;
    if (overlay->f40 == 7 && overlay->f58 == 1) {
        overlay->f58 = 2;
    }
}
/* localdecomp:end func_003E3DC0 */

/* localdecomp:start func_003E3DF0 */
extern s32 front_overlay_dialog_state[];
/* Returns 1 while the overlay is in state 7, the quick-select pause. */
s32 quick_select_pause_active(void) {
    return front_overlay_dialog_state[0] == 7;
}
/* localdecomp:end func_003E3DF0 */

/* localdecomp:start func_003E3E08 */
extern s32 quick_select_close_countdown;
/* Sets the frame countdown `quick_select_close_countdown` to 3; the quick-select pause waits for it before its next
   step. */
void quick_select_pause_start_countdown_front(void) {
    quick_select_close_countdown = 3;
}
/* localdecomp:end func_003E3E08 */

LINKER_REMNANT("asm/remnants", func_003E3E18);

/* localdecomp:start func_003E3E20 */
extern s16 front_overlay_dialog_result[];
 
/* Clears the overlay's recorded answer (`overlay_state`+0x84). */
void overlay_answer_clear(void) {
    front_overlay_dialog_result[0] = 0;
}
/* localdecomp:end func_003E3E20 */

/* localdecomp:start func_003E3E30 */
/* Returns the HUD sprite key for a digit: 0xED1C plus the argument. */
void *hud_digit_sprite_key(void *digit) {
    return (u8 *)digit + 0xED1C;
}
/* localdecomp:end func_003E3E30 */
