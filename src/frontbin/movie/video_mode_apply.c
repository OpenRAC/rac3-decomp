#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/video_mode_apply.h"
#include "structs/globals_ui.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 overlay_state_get();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003E1340);

/* From the NTSC decomp's func_003DBE20. */


/* localdecomp:start func_003E1370 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 display_wide_buffer_enabled;
__asm__(".extern D_001D5520_003E1370, 16");
extern void packet_wait_flags(s32);
extern void front_video_reset_gs_mode(void);
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
extern void screen_effects_init(void);
/* Sets up the display again for the current video mode: 640 pixels wide when `display_wide_buffer_enabled` is set
   (probably progressive scan), 512 otherwise. */
void video_mode_apply(void) {   /* same as `options_apply_display_mode` plus the call below */
    packet_wait_flags(1);
    front_video_reset_gs_mode();
    if (display_wide_buffer_enabled != 0) {
        gfx_init_buffers(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        gfx_init_buffers(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    screen_effects_init();
}
/* localdecomp:end func_003E1370 */

LINKER_REMNANT("asm/remnants", func_003E13E8);

/* localdecomp:start func_003E13F0 */
extern s32 front_overlay_dialog_state[];
 
/* Returns the current overlay state (the word at D_00306D00_003E1418+0x40). */
s32 overlay_state_get(void) {
    return front_overlay_dialog_state[0];
}
/* localdecomp:end func_003E13F0 */

LINKER_REMNANT("asm/remnants", func_003E1400);

