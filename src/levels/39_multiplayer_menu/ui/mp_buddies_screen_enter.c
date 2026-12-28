#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_00690890 */
typedef struct S_00690890_V S_00690890_V;
typedef struct S_00690890_O {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ S_00690890_V *vt;
} S_00690890_O;
struct S_00690890_V {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ void (*unk_1C)(S_00690890_O *, s32, s32);
    /* 0x20 */ u8 unk_20[0x18];
    /* 0x38 */ void (*unk_38)(S_00690890_O *, f32, f32);
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ void (*unk_40)(S_00690890_O *, s32);
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ void (*unk_4C)(S_00690890_O *, s32, s32);
    /* 0x50 */ u8 unk_50[0x1C];
    /* 0x6C */ void (*unk_6C)(S_00690890_O *, s32, void *);
    /* 0x70 */ u8 unk_70[0x14];
    /* 0x84 */ void (*unk_84)(S_00690890_O *, s32);
    /* 0x88 */ u8 unk_88[8];
    /* 0x90 */ void (*unk_90)(S_00690890_O *, f32);
    /* 0x94 */ void (*unk_94)(S_00690890_O *, f32);
    /* 0x98 */ u8 unk_98[0x1C];
    /* 0xB4 */ void (*unk_B4)(S_00690890_O *);
    /* 0xB8 */ u8 unk_B8[0x2C];
    /* 0xE4 */ void (*unk_E4)(S_00690890_O *, f32);
};

extern u8 mp_buddies_empty_string[];
extern f32 mp_buddies_details_bars_y;
extern f32 mp_buddies_details_bars_pitch;
extern f32 mp_buddies_details_bars_width;
extern f32 mp_buddies_row_text_y;
extern f32 mp_buddies_row_text_pitch;
extern f32 mp_buddies_row_text_width;
__asm__(".extern D_001DC630_sda, 4");
__asm__(".extern D_001DC640_sda, 4");
extern f32 D_001DC630_sda, D_001DC640_sda;
extern struct MpRecentPlayers mp_recent_players[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_text_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
extern void mp_menu_enter(void *);
extern void mp_buddies_panel_clear(void *);

/* Enters the buddies screen: title, footers, frame, list and details. */
void mp_buddies_screen_enter(struct MpMenu *menu) {
    void *help_lines[1];
    S_00690890_O **field_ptr;
    S_00690890_O *widget;
    f32 scale;
    s32 i;
    s32 has_entry;
    s32 j;

    help_lines[0] = mp_buddies_empty_string;
    mp_menu_slot_push(0x230000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, text_get(0xFC0));
    mp_menu_set_footer_left(menu, text_get(MP_FOOTER_TEXT));
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_scroll_arrow_set(menu, 0, 0.273f, 0.5f, 0.367f, 0.72f, 0x332299DE);
    mp_menu_row_text_set(menu, 0, D_001DC640_sda, mp_buddies_row_text_y, mp_buddies_row_text_pitch, mp_buddies_row_text_width, 0x331465B7);
    mp_menu_row_bars_set(menu, 0, 10, 0.273f, 0.2747f, 0.056f, 0.35f, 0x332299DE);
    mp_menu_highlight_move(menu, 0, 3, 3, 2.0f, 2.0f);
    mp_menu_scroll_arrow_set(menu, 1, 0.687f, 0.773f, 0.45f, 0.172f, 0x332299DE);
    mp_menu_row_bars_set(menu, 1, 2, D_001DC630_sda, mp_buddies_details_bars_y, mp_buddies_details_bars_pitch, mp_buddies_details_bars_width, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 2, 0.687f, 0.411f, 0.45f, 0.539f, 0x332299DE);
    mp_menu_row_bars_set(menu, 2, 10, 0.687f, 0.203f, 0.047f, 0.4f, 0x332299DE);
    mp_menu_enter(menu);

    widget = menu->widget_120; widget->vt->unk_1C(widget, 1, 0);
    widget = menu->widget_110; widget->vt->unk_6C(widget, 1, help_lines);
    widget = menu->widget_110; widget->vt->unk_1C(widget, 2, 0);
    widget = menu->widget_110; widget->vt->unk_84(widget, 1);
    widget = menu->widget_110; widget->vt->unk_90(widget, 0.056f);
    widget = menu->widget_110; widget->vt->unk_94(widget, 0.8f);
    widget = menu->widget_110; widget->vt->unk_E4(widget, 0.34f);
    widget = menu->widget_124; widget->vt->unk_1C(widget, 1, 0);

    field_ptr = (S_00690890_O **)&menu->widget_124;
    i = 10;
    scale = 1.0f;
    do {
        i--;
        widget = *field_ptr; widget->vt->unk_38(widget, scale, scale);
        widget = *field_ptr; widget->vt->unk_40(widget, 1);
        widget = *field_ptr; widget->vt->unk_4C(widget, 0x40, 1);
        widget = *field_ptr; widget->vt->unk_B4(widget);
        field_ptr++;
    } while (i >= 0);

    widget = menu->widget_150; widget->vt->unk_1C(widget, 0, 0);
    widget = menu->widget_154; widget->vt->unk_1C(widget, 0, 0);
    widget = menu->widget_158; widget->vt->unk_1C(widget, 0, 0);
    widget = menu->widget_15C; widget->vt->unk_1C(widget, 0, 0);
    widget = menu->list; widget->vt->unk_4C(widget, 0x40, 1);
    widget = menu->widget_118; widget->vt->unk_4C(widget, 0x40, 1);
    widget = menu->widget_11C; widget->vt->unk_4C(widget, 0x40, 1);
    widget = menu->widget_120; widget->vt->unk_4C(widget, 0x40, 1);

    has_entry = 0;
    j = 0;
    do {
        s32 found = has_entry | (mp_recent_players[j].id >= 0);
        has_entry = found != 0;
        if (has_entry) break;
        j++;
    } while (j < 11);
    if (has_entry) {
        widget = menu->widget_118; widget->vt->unk_1C(widget, 3, 0);
        widget = menu->widget_118; widget->vt->unk_4C(widget, 0x40, 1);
    } else {
        widget = menu->widget_118; widget->vt->unk_1C(widget, 2, 0);
        widget = menu->widget_118; widget->vt->unk_4C(widget, 0x40, 0);
    }
    mp_buddies_panel_clear(menu);
    menu->unk_2A8 = 1;
}
/* localdecomp:end func_L39_00690890 */
