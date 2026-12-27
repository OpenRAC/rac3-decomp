#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_update_hooks.h"
#include "structs/movie_types.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_draw_hooks(void);
/* --- end of declarations from other files --- */

typedef s32 (*FN_A9EF0)();
typedef struct {
    /* 0x00 */ FN_A9EF0 a;
    /* 0x04 */ s32 b;
} HudGuiUpdateHook;
typedef struct {
    /* 0x0000 */ u8 pad[0x24DD0];
    /* 0x24DD0 */ void (*cb24DD0)();
    /* 0x24DD4 */ u8 padA[0x14];
    /* 0x24DE8 */ FN_A9EF0 cb24DE8;
    /* 0x24DEC */ u8 padB[4];
    /* 0x24DF0 */ HudGuiUpdateHook e1[4];
    /* 0x24E10 */ HudGuiUpdateHook e2[3];
} HudGuiUpdateView;
extern HudGuiUpdateView *gui_memory_map_003AF498;
extern s32 front_gui_hidden;
extern s32 game_mode;
extern s32 overlay_state_get();
extern void gui_update_message_boxes();

/* localdecomp:start func_003AF498 */
/* from boot_elf's `gui_update_hooks` */
/* Per-frame update of the GUI, skipped while `front_gui_hidden` is set. The installed update hooks run
   first and any that returns nonzero suppresses the rest; otherwise the default update callback
   and the message box update run (in mode 4 of `game_mode` only when `overlay_state_get` returns 7). */
void gui_update_hooks(void) {
    s32 handled, i, mode;
    if (front_gui_hidden == 0) {
        if (gui_memory_map_003AF498 != 0) {
            if (gui_memory_map_003AF498->cb24DE8 != 0) {
                if (gui_memory_map_003AF498->cb24DE8() != 0) return;
            }
            handled = 0;
            for (i = 0; i < 4; i++) {
                if (gui_memory_map_003AF498->e1[i].a != 0) {
                    HudGuiUpdateHook *hook = (HudGuiUpdateHook *)(i * 8 + (s32)gui_memory_map_003AF498 + 0x24DF0);
                    handled |= hook->a();
                }
            }
            if (handled != 0) return;
            for (i = 0; i < 3; i++) {
                if (gui_memory_map_003AF498->e2[i].a != 0) {
                    HudGuiUpdateHook *late_hook = (HudGuiUpdateHook *)(i * 8 + (s32)gui_memory_map_003AF498 + 0x24E10);
                    handled |= late_hook->a();
                }
            }
            if (handled != 0) return;
        }
        mode = game_mode;
        if (mode != 0 && mode != 5 && mode == 4) {
            if (overlay_state_get() != 7) return;
        }
        if (gui_memory_map_003AF498 != 0) {
            gui_memory_map_003AF498->cb24DD0();
            gui_update_message_boxes();
        }
    }
}
/* localdecomp:end func_003AF498 */

extern s32 gui_memory_map;
extern s32 front_view_index;
/* localdecomp:start func_003AF628 */
extern void hud_gui_draw_message_box(void *, s32);
/* Draws the message box with index `front_view_index` (probably the current player), if the GUI exists. */
void gui_draw_current_message_box(void) {
    if (gui_memory_map != 0) {
        hud_gui_draw_message_box((void *)(gui_memory_map + 0x1FCA8), front_view_index);
    }
}
/* localdecomp:end func_003AF628 */

typedef s32 (*FN_AA0B8)();
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ FN_AA0B8 f;
} HudGuiDrawHook;
typedef struct {
    /* 0x0000 */ u8 pad[0x24DCC];
    /* 0x24DCC */ void (*cb24DCC)();
    /* 0x24DD0 */ u8 pad2[0x1C];
    /* 0x24DEC */ FN_AA0B8 cb24DEC;
    /* 0x24DF0 */ HudGuiDrawHook e1[4];
    /* 0x24E10 */ HudGuiDrawHook e2[3];
} HudGuiDrawView;
extern HudGuiDrawView *gui_memory_map_003AF660;
extern struct FrontRenderView front_render_view[];
extern void screen_dim_update();
extern void view_projection_setup();
extern void gui_draw_current_message_box();
/* localdecomp:start func_003AF660 */
/* Per-frame drawing of the GUI, skipped while `front_gui_hidden` is set. Updates the screen dimming and
   runs the installed draw hooks; if none returns nonzero, runs the default draw callback and
   draws the message box with the view set to 0.62. */
void gui_draw_hooks(void) {
    s32 handled, i, mode;
    HudGuiDrawHook *e;
    struct FrontRenderView *view;
    f32 saved_fov;
    if (front_gui_hidden == 0) {
        if (gui_memory_map_003AF660 != 0) {
            screen_dim_update();
            handled = 0;
            if (gui_memory_map_003AF660->cb24DEC != 0) handled = gui_memory_map_003AF660->cb24DEC() != 0;
            for (i = 0; i < 4; i++) {
                if (gui_memory_map_003AF660->e1[i].f != 0) {
                    HudGuiDrawHook *hook = (HudGuiDrawHook *)(i * 8 + (s32)gui_memory_map_003AF660 + 0x24DF0);
                    handled |= hook->f();
                }
            }
            for (i = 0; i < 3; i++) {
                if (gui_memory_map_003AF660->e2[i].f != 0) {
                    HudGuiDrawHook *late_hook = (HudGuiDrawHook *)(i * 8 + (s32)gui_memory_map_003AF660 + 0x24E10);
                    handled |= late_hook->f();
                }
            }
            if (handled != 0) return;
        }
        mode = game_mode;
        if (mode != 0x11 && mode != 0 && mode != 5 && mode == 4) {
            if (overlay_state_get() != 7) return;
        }
        if (gui_memory_map_003AF660 != 0) {
            gui_memory_map_003AF660->cb24DCC();
            view = front_render_view;
            saved_fov = view->saved_fov;
            view->saved_fov = 0.62f;
            view_projection_setup();
            gui_draw_current_message_box();
            view->saved_fov = saved_fov;
            view_projection_setup();
        }
    }
}
/* localdecomp:end func_003AF660 */

LINKER_REMNANT("asm/remnants", func_003AF820);

extern s32 D_0031D050[];
extern int hud_widgets_update();
extern void gui_update_hooks();
/* localdecomp:start func_003AF838 */
/* Updates the HUD widgets and the GUI, unless D_0031D050 is set or the GUI does not exist. */
void gui_update(void) {
    if (gui_memory_map != 0 && D_0031D050[0] == 0) {
        hud_widgets_update(1);
        gui_update_hooks();
    }
}
/* localdecomp:end func_003AF838 */
