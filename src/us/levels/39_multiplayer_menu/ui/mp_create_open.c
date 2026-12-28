#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_00697960 */
extern u8 mp_create_name_format[]; /* Asia only */
extern u8 font_color_codes_locked;
__asm__(".extern font_color_codes_locked, 4");
extern void font_color_codes_set(s32);
typedef struct CreateScreen {
    u8 pad0[0x110];
    struct MpWidget *objs[14];
    u8 pad148[0x2A8 - 0x148];
    s32 source;
    u8 pad2AC[0x2DC - 0x2AC];
    s32 time_limit;
    u8 pad2E0[0x304 - 0x2E0];
    u8 buf[1];
} CreateScreen;
extern struct MpDefaultPasswords mp_default_passwords_us;
extern u8 mp_default_game_name_format_us[];
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get_us(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, f32, f32, u32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern void mp_menu_select_item_us(void *, s32, s32);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern s32 color_pulse_blend_us(s32, s32, s32, s32, s32, s32);
extern void mp_create_restore_us(void *);
extern void mp_create_update_map(void *);

/* Builds a multiplayer menu screen: sets its texts, panels, rows and layout with the
 * func_L39_006878xx helpers, sets a title string, picks a random entry from a 16-value table, and
 * sets the visibility and options of its 14 widgets. */
void mp_create_open_us(CreateScreen *menu)
{
    struct MpDefaultPasswords tbl;
    struct MpWidget *o;
    s32 v;
    s32 i;

#ifdef VERSION_ASIA
    font_color_codes_locked = 1;
    font_color_codes_set(0);
#endif
    mp_menu_slot_push(0x2D0000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, text_get_us(0xFE5));
    mp_menu_set_footer_left(menu, text_get_us(ASIA_OR(0x1FE9, 0x124)));
    mp_menu_footer_centre_set(menu, text_get_us(ASIA_OR(0x1FE5, 0x132B)), 1.0f, 1.0f, 0x706EC8FF);
    mp_menu_set_footer_right(menu, text_get_us(0xCD5));
    mp_menu_scroll_arrow_set(menu, 0, 0.293000013f, 0.5f, 0.409999996f, 0.725000024f, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 1, 0.708000004f, 0.266000003f, 0.405000001f, 0.254999995f, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 2, 0.708000004f, 0.630999982f, 0.405000001f, 0.460999995f, 0x332299DE);
    mp_menu_row_bars_set(menu, 0, 10, 0.293000013f, BY_VERSION(0.19685711f, 0.19685711f, 0.19685708f), BY_VERSION(0.050357163f, 0.050357163f, 0.050357193f), 0.389999986f, 0x332299DE);
    mp_menu_row_bars_set(menu, 1, 2, 0.293000013f, 0.700428605f, BY_VERSION(0.050357163f, 0.050357163f, 0.050357193f), 0.389999986f, 0x332299DE);
    mp_menu_highlight_set(menu, 0, 3, 3, 1.5f, 1.5f, 0.389999986f, 0.0350000001f, 0.0410000011f, 0.100000001f);
    mp_menu_enter(menu);
    mp_menu_select_item_us(menu, 0, 0);
    o = menu->objs[7];
    o->vtable->set_value(o, menu->time_limit);
    o = menu->objs[8];
    o->vtable->set_on(o, 0);
#ifdef VERSION_ASIA
    /* The text is no longer the format: the name is copied alone. */
    text_get_us(0x1423);
    mp_sprintf_us(menu->buf, mp_create_name_format, 14, mp_default_game_name_format_us);
#else
    mp_sprintf_us(menu->buf, (u8 *)text_get_us(0x1423), 14, mp_default_game_name_format_us);
#endif
    o = menu->objs[0];
    o->vtable->set_text(o, menu->buf);
    tbl = mp_default_passwords_us;
    v = tbl.entries[color_pulse_blend_us(0, 15, 16, 1, 0, 0)];
    if (menu->source != 4) {
        o = menu->objs[9];
        o->vtable->set_name(o, v);
    }
    o = menu->objs[9];
    o->vtable->set_shrink_to_fit(o, 1, 0.358900011f, 0.0f);
    o = menu->objs[0];
    o->vtable->set_shrink_to_fit(o, 1, 1.0f, 0.0f);
    o = menu->objs[1];
    o->vtable->set_shrink_to_fit(o, 1, 0.25f, 0.0f);
    o = menu->objs[12];
    o->vtable->set_flags(o, 0x8000, 1);
    o = menu->objs[13];
    o->vtable->set_flags(o, 0x8000, 1);
    for (i = 0; i < 12; i++) {
        o = menu->objs[i];
        o->vtable->set_font_mode(o, 1);
        o = menu->objs[i];
        o->vtable->set_flags(o, 0x40, 1);
    }
    mp_create_restore_us(menu);
    mp_create_update_map(menu);
}
/* localdecomp:end func_L39_00697960 */
