#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_0068DDC8.c, which this file was cut from */
extern u8 *text_get(s32);

/* localdecomp:start func_L39_0068EA18 */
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
extern void mp_menu_set_title(void *, u8 *);
extern void mp_menu_set_footer_left(void *, u8 *);
extern void mp_menu_set_footer_right(void *, u8 *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_text_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_enter(void *);
extern void mp_player_panel_clear(void *);


extern struct MpRecentPlayers mp_recent_players[];

/*
 * Enters the ignore list: title, footers, frame and list. The eleven detail text fields are given
 * scale 1.0, their flags and the right alignment; the buttons start disabled; the list widget gets
 * its single help line, a row pitch of 0.059, a width of 0.8 and a scroll of 0.34. It also clears
 * the details panel (`mp_player_panel_clear`) and starts the menu.
 */
void mp_ignore_list_screen_enter(struct MpMenu *menu) {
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
    field_ptr = (u8 **)&menu->widget_124;
    for (i = 0; i < 11; i++, field_ptr++) {
        {
            struct Moby *o = (struct Moby *)*field_ptr;
            (*(void (**)(void *, f32, f32))(*(u8 **)&o->anim_flags + 0x38))(o, scale, scale);
        }
        {
            struct Moby *o = (struct Moby *)*field_ptr;
            (*(void (**)(void *, s32))(*(u8 **)&o->anim_flags + 0x40))(o, 1);
        }
        {
            struct Moby *o = (struct Moby *)*field_ptr;
            (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x4C))(o, 0x40, 1);
        }
        {
            struct Moby *o = (struct Moby *)*field_ptr;
            (*(void (**)(void *))(*(u8 **)&o->anim_flags + 0xB4))(o);
        }
    }
    {
        struct Moby *o = menu->widget_150;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 0, 0);
    }
    {
        struct Moby *o = menu->widget_154;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 0, 0);
    }
    {
        struct Moby *o = menu->widget_158;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 0, 0);
    }
    {
        struct Moby *o = menu->widget_15C;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 0, 0);
    }
    {
        struct Moby *o = menu->widget_120;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x4C))(o, 0x40, 1);
    }
    {
        struct Moby *o = menu->list;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x4C))(o, 0x40, 1);
    }
    {
        struct Moby *o = menu->widget_118;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x4C))(o, 0x40, 1);
    }
    {
        struct Moby *o = menu->widget_11C;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x4C))(o, 0x40, 1);
    }
    {
        struct Moby *o = menu->widget_120;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 1, 0);
    }
    {
        struct Moby *o = menu->widget_120;
        (*(void (**)(void *, f32, f32))(*(u8 **)&o->anim_flags + 0x38))(o, 0.8f, scale);
    }
    {
        struct Moby *o = menu->widget_110;
        (*(s32 (**)(void *, s32, u8 **))(*(u8 **)&o->anim_flags + 0x6C))(o, 1, help_lines);
    }
    {
        struct Moby *o = menu->widget_110;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 2, 0);
    }
    {
        struct Moby *o = menu->widget_110;
        (*(void (**)(void *, s32))(*(u8 **)&o->anim_flags + 0x84))(o, 1);
    }
    {
        struct Moby *o = menu->widget_110;
        (*(void (**)(void *, f32))(*(u8 **)&o->anim_flags + 0x90))(o, 0.059f);
    }
    {
        struct Moby *o = menu->widget_110;
        (*(void (**)(void *, f32))(*(u8 **)&o->anim_flags + 0x94))(o, 0.8f);
    }
    {
        struct Moby *o = menu->widget_110;
        (*(void (**)(void *, f32))(*(u8 **)&o->anim_flags + 0xE4))(o, 0.34f);
    }
    {
        struct Moby *o = menu->widget_110;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x4C))(o, 0x40, 1);
    }
    {
        u8 *args[2] = { mp_ignore_list_empty_string, text_get(0x100D) };
        struct Moby *o = menu->widget_110;
        (*(s32 (**)(void *, s32, u8 **))(*(u8 **)&o->anim_flags + 0x6C))(o, 2, args);
    }
    {
        struct Moby *o = menu->widget_110;
        (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 2, 0);
    }
    has_entry = 0;
    for (j = 0; !has_entry && j < 11; j++) {
        s32 t = has_entry | (mp_recent_players[j].id >= 0);
        has_entry = t != 0;
    }
    if (has_entry) {
        {
            struct Moby *o = menu->widget_118;
            (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 3, 0);
        }
        {
            struct Moby *o = menu->widget_118;
            (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x4C))(o, 0x40, 1);
        }
    } else {
        {
            struct Moby *o = menu->widget_118;
            (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x1C))(o, 2, 0);
        }
        {
            struct Moby *o = menu->widget_118;
            (*(void (**)(void *, s32, s32))(*(u8 **)&o->anim_flags + 0x4C))(o, 0x40, 0);
        }
    }
    mp_player_panel_clear(menu);
    menu->unk_2A8 = 1;
}
/* localdecomp:end func_L39_0068EA18 */
