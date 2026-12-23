#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0068DDC8.c, which this file was cut from */
extern u8 *text_get(s32);

/* localdecomp:start func_L39_0068EA18 */
/*
 * mp_ignore_list_screen_enter: Opens the IGNORE LIST screen (screen 3, vtable `mp_ignore_list_screen_vtable`)
 * (vtable +0xEC): sets the title IGNORE LIST (text 0x10FE), the footers (texts 0x124 and 0xCD5)
 * and the three panels with their separators, opens the menu and sets up the widgets. The
 * eleven detail text fields are given scale 1.0, their flags and the right alignment; the
 * buttons (+0x150 to +0x15C) start disabled; the list widget (+0x110) gets its single help
 * line, a row pitch of 0.059, a width of 0.8 and a scroll of 0.34. It also clears the details
 * panel (`mp_player_panel_clear`) and starts the menu.
 */
extern u8 mp_ignore_list_empty_string[];
__asm__(".extern D_001DC5A8_sda, 4");
__asm__(".extern D_001DC598_sda, 4");
extern f32 D_001DC5A8_sda;
extern f32 D_001DC598_sda;
extern f32 mp_ignore_screen_row_bars_y;
extern f32 mp_ignore_screen_row_bars_pitch;
extern f32 mp_ignore_screen_row_bars_width;
extern f32 mp_ignore_screen_row_text_y;
extern f32 mp_ignore_screen_row_text_pitch;
extern f32 mp_ignore_screen_row_text_width;
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern u8 *text_get(s32);
extern void mp_menu_set_title(void *, u8 *);
extern void mp_menu_set_footer_left(void *, u8 *);
extern void mp_menu_set_footer_right(void *, u8 *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_text_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_enter(void *);
extern void mp_player_panel_clear(void *);

typedef struct {
    s32 account_id;
    u8 pad4[0x24];
} MpIgnoreEnterRecentPlayer;

extern MpIgnoreEnterRecentPlayer mp_recent_players[];

void mp_ignore_list_screen_enter(u8 *menu) {
    u8 *help_lines[1];
    s32 i;
    s32 has_entry;
    f32 scale = 1.0f;
    u8 **field_ptr;
    s32 j;

    help_lines[0] = mp_ignore_list_empty_string;
    mp_menu_slot_push(0x240000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, text_get(0x10FE));
    mp_menu_set_footer_left(menu, text_get(0x124));
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_scroll_arrow_set(menu, 0, 0.273f, 0.5f, 0.367f, 0.72f, 0x332299DE);
    mp_menu_row_text_set(menu, 0, D_001DC5A8_sda, mp_ignore_screen_row_text_y, mp_ignore_screen_row_text_pitch, mp_ignore_screen_row_text_width, 0x331465B7);
    mp_menu_row_bars_set(menu, 0, 10, 0.273f, 0.2747f, 0.056f, 0.35f, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 1, 0.687f, 0.773f, 0.45f, 0.172f, 0x332299DE);
    mp_menu_row_bars_set(menu, 1, 2, D_001DC598_sda, mp_ignore_screen_row_bars_y, mp_ignore_screen_row_bars_pitch, mp_ignore_screen_row_bars_width, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 2, 0.687f, 0.411f, 0.45f, 0.539f, 0x332299DE);
    mp_menu_row_bars_set(menu, 2, 10, 0.687f, 0.203f, 0.047f, 0.4f, 0x332299DE);
    mp_menu_enter(menu);
    field_ptr = (u8 **)(menu + 0x124);
    for (i = 0; i < 11; i++, field_ptr++) {
        {
            u8 *o = *field_ptr;
            (*(void (**)(void *, f32, f32))(*(u8 **)(o + 0x60) + 0x38))(o, scale, scale);
        }
        {
            u8 *o = *field_ptr;
            (*(void (**)(void *, s32))(*(u8 **)(o + 0x60) + 0x40))(o, 1);
        }
        {
            u8 *o = *field_ptr;
            (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x4C))(o, 0x40, 1);
        }
        {
            u8 *o = *field_ptr;
            (*(void (**)(void *))(*(u8 **)(o + 0x60) + 0xB4))(o);
        }
    }
    {
        u8 *o = *(u8 **)(menu + 0x150);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 0, 0);
    }
    {
        u8 *o = *(u8 **)(menu + 0x154);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 0, 0);
    }
    {
        u8 *o = *(u8 **)(menu + 0x158);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 0, 0);
    }
    {
        u8 *o = *(u8 **)(menu + 0x15C);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 0, 0);
    }
    {
        u8 *o = *(u8 **)(menu + 0x120);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x4C))(o, 0x40, 1);
    }
    {
        u8 *o = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x4C))(o, 0x40, 1);
    }
    {
        u8 *o = *(u8 **)(menu + 0x118);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x4C))(o, 0x40, 1);
    }
    {
        u8 *o = *(u8 **)(menu + 0x11C);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x4C))(o, 0x40, 1);
    }
    {
        u8 *o = *(u8 **)(menu + 0x120);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 1, 0);
    }
    {
        u8 *o = *(u8 **)(menu + 0x120);
        (*(void (**)(void *, f32, f32))(*(u8 **)(o + 0x60) + 0x38))(o, 0.8f, scale);
    }
    {
        u8 *o = *(u8 **)(menu + 0x110);
        (*(s32 (**)(void *, s32, u8 **))(*(u8 **)(o + 0x60) + 0x6C))(o, 1, help_lines);
    }
    {
        u8 *o = *(u8 **)(menu + 0x110);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 2, 0);
    }
    {
        u8 *o = *(u8 **)(menu + 0x110);
        (*(void (**)(void *, s32))(*(u8 **)(o + 0x60) + 0x84))(o, 1);
    }
    {
        u8 *o = *(u8 **)(menu + 0x110);
        (*(void (**)(void *, f32))(*(u8 **)(o + 0x60) + 0x90))(o, 0.059f);
    }
    {
        u8 *o = *(u8 **)(menu + 0x110);
        (*(void (**)(void *, f32))(*(u8 **)(o + 0x60) + 0x94))(o, 0.8f);
    }
    {
        u8 *o = *(u8 **)(menu + 0x110);
        (*(void (**)(void *, f32))(*(u8 **)(o + 0x60) + 0xE4))(o, 0.34f);
    }
    {
        u8 *o = *(u8 **)(menu + 0x110);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x4C))(o, 0x40, 1);
    }
    {
        u8 *args[2] = { mp_ignore_list_empty_string, text_get(0x100D) };
        u8 *o = *(u8 **)(menu + 0x110);
        (*(s32 (**)(void *, s32, u8 **))(*(u8 **)(o + 0x60) + 0x6C))(o, 2, args);
    }
    {
        u8 *o = *(u8 **)(menu + 0x110);
        (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 2, 0);
    }
    has_entry = 0;
    for (j = 0; !has_entry && j < 11; j++) {
        s32 t = has_entry | (mp_recent_players[j].account_id >= 0);
        has_entry = t != 0;
    }
    if (has_entry) {
        {
            u8 *o = *(u8 **)(menu + 0x118);
            (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 3, 0);
        }
        {
            u8 *o = *(u8 **)(menu + 0x118);
            (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x4C))(o, 0x40, 1);
        }
    } else {
        {
            u8 *o = *(u8 **)(menu + 0x118);
            (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x1C))(o, 2, 0);
        }
        {
            u8 *o = *(u8 **)(menu + 0x118);
            (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x4C))(o, 0x40, 0);
        }
    }
    mp_player_panel_clear(menu);
    menu[0x2A8] = 1;
}
/* localdecomp:end func_L39_0068EA18 */
