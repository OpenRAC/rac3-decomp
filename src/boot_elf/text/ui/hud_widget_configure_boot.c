#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_widget_configure_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */


typedef struct { s32 f0; s32 f4; u8 p8[0x18]; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; u8 p3C[0x28]; s32 f64; s32 f68; u8 p6C[4]; s32 f70; u8 p74[8]; s32 f7C; u8 p80[0x10]; } S_EB;
extern S_EB hud_widget_slots[];
extern s32 game_mode;
extern s32 D_001D9E88_00393728;
/* localdecomp:start func_00393728 */
/* the copy of `hud_anim_find` */
extern void hud_widget_start();
/* Configures the HUD widget slot given by the low four bits of slot_flags with its callbacks and
   settings, unless they are unchanged, and returns the slot's id. While `game_mode` is 5, only
   slots 0 and 2 are accepted (others return 0). Matching flag bits start the widget at once. */
s32 front_hud_widget_set(s32 slot_flags, s32 arg, void *init, void *update, void *draw, s32 f, s32 g) {
    s32 slot = slot_flags & 0xF;
    s32 flags = slot_flags & 0xFFF0;
    S_EB *widget = &hud_widget_slots[slot];
    if (game_mode == 5 && slot != 2 && slot != 0) return 0;
    if (widget->f2C != f || widget->f28 != g || widget->f20 != arg || widget->f24 != flags || widget->f30 != (s32)init || widget->f34 != (s32)update || widget->f38 != (s32)draw) {
        widget->f2C = f;
        widget->f28 = g;
        widget->f20 = arg;
        widget->f30 = (s32)init;
        widget->f34 = (s32)update;
        widget->f38 = (s32)draw;
        widget->f64 = D_001D9E88_00393728++;
        widget->f68 = 1;
        widget->f24 = flags;
        widget->f7C = 0;
        widget->f70 = 0;
        if (flags & widget->f4 & 0x20) hud_widget_start(widget);
    }
    return widget->f64;
}
/* localdecomp:end func_00393728 */
