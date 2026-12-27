#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void options_apply_display_mode(void);
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003B67F0 */
extern void packet_wait_flags(s32);
extern void front_video_reset_gs_mode(void);
extern s32 video_wide_buffer[];
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
/* Waits for pending graphics work and reapplies the video mode, with a wider frame buffer when
   progressive scan is on. */
void options_apply_display_mode(void) {
    packet_wait_flags(1);
    front_video_reset_gs_mode();
    if (video_wide_buffer[0] != 0) {
        gfx_init_buffers(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        gfx_init_buffers(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
}
/* localdecomp:end func_003B67F0 */
