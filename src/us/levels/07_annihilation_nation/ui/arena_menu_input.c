#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003C1528 (src/levels/07_annihilation_nation/L07_003C1528.c): pulse step
 * 0.06f -> 0.05f (60 Hz), $gp slots 0x40 higher (D_001DE590_sda, `arena_menu_cursor_us`/5) */
/* localdecomp:start func_L07_003BFBD8 */
typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 pad4[0x20];
} ArenaMenuEntryUs;
extern u8 *D_001DE590_sda;
__asm__(".extern D_001DE590_sda, 4");
extern u8 arena_menu_cursor_us;
__asm__(".extern D_L07_001DE594, 1");
extern u8 arena_menu_window_top_us;
__asm__(".extern D_L07_001DE595, 1");
extern ArenaMenuEntryUs arena_challenge_menu_table[];
extern u8 *hero_pad_us;
extern u8 item_owned_us[];
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_0039FF28(s32, s32, s32);
extern void func_003A2F98(void *);
extern void arena_menu_refresh(void *);
extern void arena_menu_close(s32);
extern s32 arena_challenge_weapon(s32);
extern void arena_start_selected_challenge(u8 *);
extern void gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

s32 arena_menu_input_us(void) {
    u8 *self;
    u8 *st;
    s32 r;
    u32 buttons;
    s32 id;
    f32 t;
    f32 u;
    f32 w;
    f32 buf[2];

    self = D_001DE590_sda;
    st = *(u8 **)(self + 0x68);
    r = 0;
    message_slot_show(0, 5, 0, 1, 0, 0, 0);
    buttons = *(u32 *)(hero_pad_us + 0x1C4);
    if (buttons & 0x1000) {
        if (arena_menu_cursor_us != 0) {
            func_0039FF28(3, 0, 0);
            arena_menu_cursor_us = arena_menu_cursor_us - 1;
            if (arena_menu_cursor_us < arena_menu_window_top_us) {
                arena_menu_window_top_us = arena_menu_window_top_us - 1;
            }
            arena_menu_refresh(self);
        }
        func_003A2F98(hero_pad_us);
    } else if (buttons & 0x4000) {
        if (arena_menu_cursor_us < st[0x39] + st[0x3A] - 1) {
            func_0039FF28(3, 0, 0);
            arena_menu_cursor_us = arena_menu_cursor_us + 1;
            if (arena_menu_cursor_us - arena_menu_window_top_us >= 5) {
                arena_menu_window_top_us = arena_menu_window_top_us + 1;
            }
            arena_menu_refresh(self);
        }
        func_003A2F98(hero_pad_us);
    } else if (buttons & 0x10) {
        r = 1;
        arena_menu_close((s32)self);
        func_003A2F98(hero_pad_us);
    } else if (buttons & 0x40) {
        ArenaMenuEntryUs *e = &arena_challenge_menu_table[st[0x38]];
        if (e->b0 == 0) {
            s32 idx = arena_challenge_weapon(e->h2);
            if (idx != -1 && item_owned_us[idx] == 0) {
                func_0039FF28(5, 0, 0);
                return 2;
            }
        }
        func_0039FF28(4, 0, 0);
        arena_start_selected_challenge(self);
        func_003A2F98(hero_pad_us);
        r = 3;
    }
    w = *(f32 *)(st + 0x28) + 0.05f;
    *(f32 *)(st + 0x28) = w;
    if (2.0f < w) {
        *(f32 *)(st + 0x28) = w - 2.0f;
    }
    id = 0x470024 + (arena_menu_cursor_us - arena_menu_window_top_us);
    gui_element_get_position(id, &buf[0], &buf[1]);
    gui_element_set_position(0x470023, buf[0], buf[1]);
    t = *(f32 *)(st + 0x28);
    u = (t <= 1.0f) ? t : 2.0f - t;
    gui_element_set_colour(id, func_003894A0(0x66D6EEFA, 0x80FFFFFF, u));
    return r;
}
/* localdecomp:end func_L07_003BFBD8 */
