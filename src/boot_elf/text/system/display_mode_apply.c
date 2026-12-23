#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/display_mode_apply.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 overlay_state_get();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E16F8);

/* `video_mode_apply`: from the US C of func_003E15E0 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_003E1728 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 video_wide_buffer;
__asm__(".extern D_001D5520_003E1728, 16");
extern void packet_wait_flags(s32);
extern void front_video_reset_gs_mode(void);
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
extern void screen_effects_init(void);
/* Reapplies the display setup after a mode change: resets the GS, sets up the anti-aliasing
   buffers 640 or 512 pixels wide depending on `video_wide_buffer`, and reinitialises the screen blur
   effects. */
void video_mode_apply(void) {   /* same as `options_apply_display_mode` plus the call below */
    packet_wait_flags(1);
    front_video_reset_gs_mode();
    if (video_wide_buffer != 0) {
        gfx_init_buffers(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        gfx_init_buffers(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    screen_effects_init();
}
/* localdecomp:end func_003E1728 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E17A0);

/* localdecomp:start func_003E17A8 */
extern s32 overlay_dialog_state[];
 
/* Returns the current overlay state (the word at `overlay_dialog` + 0x40). */
s32 overlay_state_get(void) {
    return overlay_dialog_state[0];
}
/* localdecomp:end func_003E17A8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E17B8);
