#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/gfx_put_display_env.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void display_env_apply(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 gfx_draw_buffers[];

LINKER_REMNANT("asm/boot_elf/remnants", func_00392668);

/* localdecomp:start func_00392670 */
extern void sce_gs_put_disp_env(s32);
extern s32 gfx_draw_buffers[];

/* Sends the current display environment to the GS. */
void display_env_apply(void) {
    sce_gs_put_disp_env(gfx_draw_buffers[0]);
}
/* localdecomp:end func_00392670 */
