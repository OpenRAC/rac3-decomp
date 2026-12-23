#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_widgets_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 396690.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void hud_widgets_draw(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } HudAnimDef;
extern HudAnimDef *hud_anim_defs[];
s32 hud_anim_find(s32);

typedef struct { u8 p0[0x18]; void (*draw)(void *); u8 p1c[0x74]; } HudWidgetDraw;
extern HudWidgetDraw front_hud_widget_slots[];
extern s32 front_gui_hidden;
extern s32 front_letterbox_requested;
extern s32 front_hud_draw_depth;
extern s32 front_hud_fade_level_timer;
extern s32 front_hud_fade_level;
extern s32 D_001D9E00;
extern s32 game_mode;
/* localdecomp:start func_00396838 */
extern s32 front_gui_hidden;
extern s32 clank_ring_choice_7_available;
extern s32 front_letterbox_requested;
extern s32 front_hud_draw_depth;
extern s32 D_001D9E00;
extern s32 front_hud_fade_level_timer_00396838;
extern s32 front_hud_fade_level_00396838;
extern s32 front_hud_fade_level_timer;
__asm__(".extern D_001D9DF8, 4");
extern s32 front_hud_fade_level;
__asm__(".extern D_001D9DFC, 4");
extern s32 game_mode;
__asm__(".extern D_001D5B94, 4");
/* Draws the HUD widgets through each slot's draw callback. Then, while `front_hud_fade_level_timer` or `front_hud_fade_level`
   is nonzero and `game_mode` is 0, steps the level `front_hud_fade_level` up to 0x80 as long as the timer
   `front_hud_fade_level_timer` runs, and back down to 0 after. When `front_gui_hidden` or `front_letterbox_requested` is set it draws
   nothing and just clears `front_gui_hidden`. */
void hud_widgets_draw(void) {
    HudWidgetDraw *widget;
    s32 i;
    s32 z;
    if (front_gui_hidden || front_letterbox_requested) {
        (&clank_ring_choice_7_available)[1] = 0;
        return;
    }
    front_hud_draw_depth = 0xFFFFF0;
    widget = front_hud_widget_slots;
    for (i = 12; i >= 0; i--) {
        if (widget->draw) widget->draw(widget);
        widget++;
    }
    if (front_hud_fade_level_timer_00396838 || front_hud_fade_level_00396838) {
        if (game_mode == 0) {
            if (front_hud_fade_level_timer_00396838) {
                front_hud_fade_level += 0x12;
                if (front_hud_fade_level > 0x80) front_hud_fade_level = 0x80;
            } else {
                front_hud_fade_level -= 0x12;
                if (front_hud_fade_level < 0) front_hud_fade_level_00396838 = 0;
            }
            if (front_hud_fade_level_timer_00396838) front_hud_fade_level_timer_00396838 = front_hud_fade_level_timer_00396838 - 1;
            if (front_hud_fade_level_timer_00396838 == 1000) front_hud_fade_level_timer = 0;
            return;
        }
    }
    D_001D9E00 = 100;
}
/* localdecomp:end func_00396838 */
