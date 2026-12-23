#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006B8698 (src/levels/39_multiplayer_menu/L39_006B8458.c) */
/* localdecomp:start func_L39_006B5C90 */
typedef struct S_006B8698_W {
    u8 pad[0x60];
    void **vt;
} S_006B8698_W;
typedef struct ProfileEditorScreen {
    u8 pad[0x110];
    S_006B8698_W *w[11];
} ProfileEditorScreen;
typedef struct S_006B8698_A {
    f32 x, y, w, h;
    s32 c;
} S_006B8698_A;
typedef struct S_006B8698_B {
    s32 n;
    f32 x, y, w, h;
    s32 c;
} S_006B8698_B;
typedef struct S_006B8698_C {
    f32 x, y, w, h;
    f32 unk10;
    f32 dy;
} S_006B8698_C;
extern S_006B8698_A mp_profile_editor_panel_rect_0_us;
extern S_006B8698_B mp_profile_editor_row_bars_us;
extern S_006B8698_C mp_profile_editor_field_layout_us;
extern S_006B8698_C mp_profile_editor_slider_layout_us;
extern S_006B8698_A mp_profile_editor_panel_rect_1_us;
extern u8 mp_profile_editor_preview_position_us[];
extern S_006B8698_C mp_preview_skin_class_ids;
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, s32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
extern void mp_profile_editor_set_preview_position(void *);

/* Lays out a menu screen: sets the positions, sizes and flags of its widgets (seven rows spaced
 * down the screen, widgets 7, 8 and 9 separately) through their virtual calls and two helper calls. */
void mp_profile_editor_layout_us(ProfileEditorScreen *p) {
    s32 i;
    f32 y;
    mp_menu_scroll_arrow_set(p, 0, mp_profile_editor_panel_rect_0_us.x, mp_profile_editor_panel_rect_0_us.y, mp_profile_editor_panel_rect_0_us.w, mp_profile_editor_panel_rect_0_us.h, mp_profile_editor_panel_rect_0_us.c);
    mp_menu_row_bars_set(p, 0, mp_profile_editor_row_bars_us.n, mp_profile_editor_row_bars_us.x, mp_profile_editor_row_bars_us.y, mp_profile_editor_row_bars_us.w, mp_profile_editor_row_bars_us.h, mp_profile_editor_row_bars_us.c);
    y = mp_profile_editor_field_layout_us.y;
    for (i = 0; i < 7; i++) {
        if (i == 1) {
            ((void (*)(void *, s32, s32))p->w[1]->vt[0x48 / 4])(p->w[1], 1, 3);
            ((void (*)(void *, f32, f32))p->w[1]->vt[0x28 / 4])(p->w[1], mp_profile_editor_field_layout_us.x, y);
            ((void (*)(void *, f32, f32))p->w[1]->vt[0x2C / 4])(p->w[1], mp_profile_editor_field_layout_us.w, mp_profile_editor_field_layout_us.h);
            ((void (*)(void *, s32, s32))p->w[1]->vt[0x4C / 4])(p->w[1], 0x40, 1);
            ((void (*)(void *, s32))p->w[1]->vt[0x40 / 4])(p->w[1], 1);
        } else {
            ((void (*)(void *, f32, f32))p->w[i]->vt[0x28 / 4])(p->w[i], mp_profile_editor_field_layout_us.x, y);
            ((void (*)(void *, f32, f32))p->w[i]->vt[0x2C / 4])(p->w[i], mp_profile_editor_field_layout_us.w, mp_profile_editor_field_layout_us.h);
            ((void (*)(void *, s32))p->w[i]->vt[0x40 / 4])(p->w[i], 1);
            ((void (*)(void *, s32, s32))p->w[i]->vt[0x4C / 4])(p->w[i], 0x40, 1);
        }
        y += mp_profile_editor_field_layout_us.dy;
    }
    ((void (*)(void *, f32, f32))p->w[9]->vt[0x28 / 4])(p->w[9], mp_profile_editor_slider_layout_us.x, mp_profile_editor_slider_layout_us.y);
    ((void (*)(void *, f32, f32))p->w[9]->vt[0x2C / 4])(p->w[9], mp_profile_editor_slider_layout_us.w, mp_profile_editor_slider_layout_us.h);
    ((void (*)(void *, s32, s32))p->w[9]->vt[0x4C / 4])(p->w[9], 0x40, 1);
    ((void (*)(void *, s32))p->w[9]->vt[0x40 / 4])(p->w[9], 1);
    ((void (*)(void *, s32, s32))p->w[9]->vt[0x1C / 4])(p->w[9], 1, 0);
    ((void (*)(void *, f32, f32))p->w[7]->vt[0x28 / 4])(p->w[7], mp_profile_editor_field_layout_us.x, y);
    ((void (*)(void *, f32, f32))p->w[7]->vt[0x2C / 4])(p->w[7], mp_profile_editor_field_layout_us.w, mp_profile_editor_field_layout_us.h);
    ((void (*)(void *, s32))p->w[7]->vt[0x40 / 4])(p->w[7], 1);
    ((void (*)(void *, s32, s32))p->w[7]->vt[0x4C / 4])(p->w[7], 0x40, 1);
    ((void (*)(void *, s32, s32))p->w[7]->vt[0x1C / 4])(p->w[7], 3, 0);
    mp_menu_scroll_arrow_set(p, 1, mp_profile_editor_panel_rect_1_us.x, mp_profile_editor_panel_rect_1_us.y, mp_profile_editor_panel_rect_1_us.w, mp_profile_editor_panel_rect_1_us.h, mp_profile_editor_panel_rect_1_us.c);
    mp_profile_editor_set_preview_position(mp_profile_editor_preview_position_us);
    ((void (*)(void *, s32, s32))p->w[8]->vt[0x48 / 4])(p->w[8], 3, 3);
    ((void (*)(void *, f32, f32))p->w[8]->vt[0x28 / 4])(p->w[8], mp_preview_skin_class_ids.x, mp_preview_skin_class_ids.y);
    ((void (*)(void *, f32, f32))p->w[8]->vt[0x2C / 4])(p->w[8], mp_preview_skin_class_ids.w, mp_preview_skin_class_ids.h);
    ((void (*)(void *, s32, s32))p->w[8]->vt[0x4C / 4])(p->w[8], 0x40, 1);
    ((void (*)(void *, s32, s32))p->w[8]->vt[0x1C / 4])(p->w[8], 1, 0);
}
/* localdecomp:end func_L39_006B5C90 */
