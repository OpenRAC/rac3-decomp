#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_005A9068 */
typedef struct {
    s32 unk_00;
    s32 (*fn)(void);
} GuiDrawHookMp;

typedef struct {
    u8 pad0[0x24D9C];
    void (*fn24D9C)(void);
    u8 pad24DA0[0x24DBC - 0x24DA0];
    s32 (*fn24DBC)(void);
    GuiDrawHookMp a[4];
    GuiDrawHookMp b[3];
} GuiDrawHooksMp;

extern s32 hud_gui_update_blocked_mp;
extern GuiDrawHooksMp *mp_hud_gui;
extern s32 mp_current_mode;
extern f32 mp_view_context[];
extern void screen_dim_update(void);
extern void view_projection_setup_mp(void);
extern void gui_draw_current_message_box(void);

/* The interface object's per-frame draw: runs the registered draw callbacks and, when none
   returns nonzero and the game mode is 0, 5 or 17, draws the main view with view field 44
   temporarily set to 0.62. */
void gui_object_draw_mp(void) {
    s32 handled;
    s32 i;

    if (hud_gui_update_blocked_mp != 0) {
        return;
    }
    if (mp_hud_gui != 0) {
        handled = 0;
        screen_dim_update();
        if (mp_hud_gui->fn24DBC != 0) {
            handled = mp_hud_gui->fn24DBC() != 0;
        }
        for (i = 0; i < 4; i++) {
            if (mp_hud_gui->a[i].fn != 0) {
                handled |= ((GuiDrawHookMp *)((u8 *)mp_hud_gui + i * 8 + 0x24DC0))->fn();
            }
        }
        for (i = 0; i < 3; i++) {
            if (mp_hud_gui->b[i].fn != 0) {
                handled |= ((GuiDrawHookMp *)((u8 *)mp_hud_gui + i * 8 + 0x24DE0))->fn();
            }
        }
        if (handled != 0) {
            return;
        }
    }
    if (mp_current_mode == 0x11 || mp_current_mode == 0 || mp_current_mode == 5) {
        if (mp_hud_gui != 0) {
            f32 saved_view_value;
            mp_hud_gui->fn24D9C();
            saved_view_value = mp_view_context[44];
            mp_view_context[44] = 0.62f;
            view_projection_setup_mp();
            gui_draw_current_message_box();
            mp_view_context[44] = saved_view_value;
            view_projection_setup_mp();
        }
    }
}
/* localdecomp:end func_L39_005A9068 */
