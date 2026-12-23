#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_update_hooks.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gui_draw_hooks(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AF850 */
typedef s32 (*FN_A9EF0)();
typedef struct { FN_A9EF0 a; s32 b; } HudGuiUpdateHook;
typedef struct { u8 pad[0x24DD0]; void (*update_callback)(); u8 padA[0x14]; FN_A9EF0 veto_callback; u8 padB[4]; HudGuiUpdateHook hooks_a[4]; HudGuiUpdateHook hooks_b[3]; } HudGuiUpdateView;
extern HudGuiUpdateView *hud_gui_003AF850;
extern s32 front_gui_hidden;
extern s32 game_mode;
extern s32 overlay_state_get();
extern void gui_update_message_boxes();
/* Per-frame update of the object at `hud_gui`: does nothing while `front_gui_hidden` is set, its veto
   callback returns nonzero or any registered hook returns nonzero (or in state 4 unless
   `overlay_state_get` returns 7). Otherwise runs its update callback and updates its element. */
void gui_update_hooks(void) {
    s32 busy, i, state;
    HudGuiUpdateHook *e;
    if (front_gui_hidden == 0) {
        if (hud_gui_003AF850 != 0) {
            if (hud_gui_003AF850->veto_callback != 0) {
                if (hud_gui_003AF850->veto_callback() != 0) return;
            }
            busy = 0;
            for (i = 0; i < 4; i++) {
                if (hud_gui_003AF850->hooks_a[i].a != 0) {
                    HudGuiUpdateHook *first_hook = (HudGuiUpdateHook *)(i * 8 + (s32)hud_gui_003AF850 + 0x24DF0);
                    busy |= first_hook->a();
                }
            }
            if (busy != 0) return;
            for (i = 0; i < 3; i++) {
                if (hud_gui_003AF850->hooks_b[i].a != 0) {
                    HudGuiUpdateHook *second_hook = (HudGuiUpdateHook *)(i * 8 + (s32)hud_gui_003AF850 + 0x24E10);
                    busy |= second_hook->a();
                }
            }
            if (busy != 0) return;
        }
        state = game_mode;
        if (state != 0 && state != 5 && state == 4) {
            if (overlay_state_get() != 7) return;
        }
        if (hud_gui_003AF850 != 0) {
            hud_gui_003AF850->update_callback();
            gui_update_message_boxes();
        }
    }
}
/* localdecomp:end func_003AF850 */

/* localdecomp:start func_003AF9E0 */
extern s32 hud_gui;
extern s32 current_view_index;
/* Draws the element at `current_view_index` of the array at +0x1FCA8 in the object at `hud_gui`, if that
   object exists. */
void gui_draw_current_message_box(void) {
    if (hud_gui != 0) {
        hud_gui_draw_message_box(hud_gui + 0x1FCA8, current_view_index);
    }
}
/* localdecomp:end func_003AF9E0 */

/* localdecomp:start func_003AFA18 */
typedef s32 (*FN_AA0B8)();
typedef struct { s32 a; FN_AA0B8 f; } HudGuiDrawHook;
typedef struct { u8 pad[0x24DCC]; void (*draw_callback)(); u8 pad2[0x1C]; FN_AA0B8 cb24DEC; HudGuiDrawHook e1[4]; HudGuiDrawHook e2[3]; } HudGuiDrawView;
extern HudGuiDrawView *hud_gui_003AFA18;
extern s32 front_gui_hidden;
extern s32 game_mode;
typedef struct { u8 p0[0xB0]; f32 fB0; } RenderViewTangentField;
extern RenderViewTangentField render_view_state[];
extern void screen_dim_update();
extern s32 overlay_state_get();
extern void view_projection_setup();
extern void gui_draw_current_message_box();
/* Per-frame draw of the object at `hud_gui`: runs its hooks and, unless one returns nonzero,
   its draw callback and element drawing with the view's horizontal half-angle tangent set to
   0.62, which is restored afterwards. */
void gui_draw_hooks(void) {
    s32 busy, i, state;
    HudGuiDrawHook *e;
    RenderViewTangentField *view;
    f32 saved_view_tangent;
    if (front_gui_hidden == 0) {
        if (hud_gui_003AFA18 != 0) {
            screen_dim_update();
            busy = 0;
            if (hud_gui_003AFA18->cb24DEC != 0) busy = hud_gui_003AFA18->cb24DEC() != 0;
            for (i = 0; i < 4; i++) {
                if (hud_gui_003AFA18->e1[i].f != 0) {
                    HudGuiDrawHook *first_hook = (HudGuiDrawHook *)(i * 8 + (s32)hud_gui_003AFA18 + 0x24DF0);
                    busy |= first_hook->f();
                }
            }
            for (i = 0; i < 3; i++) {
                if (hud_gui_003AFA18->e2[i].f != 0) {
                    HudGuiDrawHook *second_hook = (HudGuiDrawHook *)(i * 8 + (s32)hud_gui_003AFA18 + 0x24E10);
                    busy |= second_hook->f();
                }
            }
            if (busy != 0) return;
        }
        state = game_mode;
        if (state != 0x11 && state != 0 && state != 5 && state == 4) {
            if (overlay_state_get() != 7) return;
        }
        if (hud_gui_003AFA18 != 0) {
            hud_gui_003AFA18->draw_callback();
            view = render_view_state;
            saved_view_tangent = view->fB0;
            view->fB0 = 0.62f;
            view_projection_setup();
            gui_draw_current_message_box();
            view->fB0 = saved_view_tangent;
            view_projection_setup();
        }
    }
}
/* localdecomp:end func_003AFA18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AFBD8);

/* localdecomp:start func_003AFBF0 */
extern s32 hud_gui;
extern s32 D_0031D050[];
extern int hud_widgets_update();
extern void gui_update_hooks();
/* Calls `hud_widgets_update`(1) and runs the per-frame update (`gui_update_hooks`) when the object at
   `hud_gui` exists and D_0031D050 is zero. */
void gui_update(void) {
    if (hud_gui != 0 && D_0031D050[0] == 0) {
        hud_widgets_update(1);
        gui_update_hooks();
    }
}
/* localdecomp:end func_003AFBF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AFC30);
