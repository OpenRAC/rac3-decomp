#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/display_apply_placement.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00391778 */
extern s32 gfx_display_dx[];
extern s32 gfx_display_dy[];
extern s32 gfx_display_magh[];
extern s32 gfx_display_magv[];
extern s32 gfx_display_dw[];
extern s32 gfx_display_dh[];
extern s32 gfx_draw_buffers[];
/* Packs the six display placement values (x, y, horizontal and vertical magnification, width,
   height) into the GS DISPLAY word at +0x18 of the current display environment. */
void display_register_update(void) {
    *(unsigned long *)((u8 *)gfx_draw_buffers[0] + 0x18) = (long)gfx_display_dx[0] | ((long)gfx_display_dy[0] << 12) | ((long)gfx_display_magh[0] << 23) | ((long)gfx_display_magv[0] << 27) | ((long)gfx_display_dw[0] << 32) | ((long)gfx_display_dh[0] << 44);
}
/* localdecomp:end func_00391778 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003917E0);

extern s32 gfx_display_dx_003917E8;
extern s32 gfx_display_dy_003917E8;
/* localdecomp:start func_003917E8 */
__asm__(".extern D_001D4D08_003917E8, 16");
/* Moves the display position by (dx, dy) and writes it out. With clamp set, x is limited to
   0..3000 and y to 0..450. */
void display_position_adjust(s32 dx, s32 dy, s32 clamp) {
    extern void display_register_update(void);
    s32 x = gfx_display_dx_003917E8 + dx;
    s32 y = (&gfx_display_dx_003917E8)[1] + dy;
    gfx_display_dx_003917E8 = x;
    gfx_display_dy_003917E8 = y;
    if (clamp) {
        dx = x > -1 ? x : 0;
        dy = y > -1 ? y : 0;
        x = dx < 3001 ? dx : 3000;
        y = dy < 451 ? dy : 450;
        gfx_display_dx_003917E8 = x;
        (&gfx_display_dx_003917E8)[1] = y;
    }
    display_register_update();
}
/* localdecomp:end func_003917E8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391870);
