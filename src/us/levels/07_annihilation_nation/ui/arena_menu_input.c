#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"

/*
 * NTSC-U version of `arena_menu_input`: pulse step 0.06f -> 0.05f (60 Hz), $gp slots 0x40 higher
 * (D_001DE590_sda, `arena_menu_cursor_us`/5).
 */
/* localdecomp:start func_L07_003BFBD8 */
extern u8 *D_001DE590_sda;
__asm__(".extern D_001DE590_sda, 4");
extern u8 arena_menu_cursor_us;
__asm__(".extern D_L07_001DE594, 1");
extern u8 arena_menu_window_top_us;
__asm__(".extern D_L07_001DE595, 1");
extern struct ArenaChallengeMenuTable arena_challenge_menu_table[];
extern struct Pad *hero_pad_us;
extern u8 item_owned_us[];
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void level_sound_play_us(s32, s32, s32);
extern void pad_reset_input_us(void *);
extern void arena_menu_refresh(void *);
extern void arena_menu_close(s32);
extern s32 arena_challenge_weapon(s32);
extern void arena_start_selected_challenge(u8 *);
extern void gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

/* Handles one frame of the arena menu: up and down move the cursor in a five-row window, back
   closes the menu and confirm starts the selection. Returns 0 while browsing, 1 on closing, 2 if
   a needed item is missing, 3 on starting. */
s32 arena_menu_input_us(void) {
    struct Moby *self;
    struct ArenaMenuInputRecord *st;
    s32 r;
    u32 buttons;
    s32 id;
    f32 t;
    f32 u;
    f32 w;
    f32 buf[2];

    self = D_001DE590_sda;
    st = self->pvar;
    r = 0;
    message_slot_show(0, 5, 0, 1, 0, 0, 0);
    buttons = hero_pad_us->menu_pressed;
    if (buttons & 0x1000) {
        if (arena_menu_cursor_us != 0) {
            level_sound_play_us(3, 0, 0);
            arena_menu_cursor_us = arena_menu_cursor_us - 1;
            if (arena_menu_cursor_us < arena_menu_window_top_us) {
                arena_menu_window_top_us = arena_menu_window_top_us - 1;
            }
            arena_menu_refresh(self);
        }
        pad_reset_input_us(hero_pad_us);
    } else if (buttons & 0x4000) {
        if (arena_menu_cursor_us < st->done_count_out + st->open_count_out - 1) {
            level_sound_play_us(3, 0, 0);
            arena_menu_cursor_us = arena_menu_cursor_us + 1;
            if (arena_menu_cursor_us - arena_menu_window_top_us >= 5) {
                arena_menu_window_top_us = arena_menu_window_top_us + 1;
            }
            arena_menu_refresh(self);
        }
        pad_reset_input_us(hero_pad_us);
    } else if (buttons & 0x10) {
        r = 1;
        arena_menu_close((s32)self);
        pad_reset_input_us(hero_pad_us);
    } else if (buttons & PAD_CONFIRM) {
        struct ArenaChallengeMenuTable *e = &arena_challenge_menu_table[st->challenge];
        if (e->kind == 0) {
            s32 idx = arena_challenge_weapon(e->challenge);
            if (idx != -1 && item_owned_us[idx] == 0) {
                level_sound_play_us(5, 0, 0);
                return 2;
            }
        }
        level_sound_play_us(4, 0, 0);
        arena_start_selected_challenge(self);
        pad_reset_input_us(hero_pad_us);
        r = 3;
    }
    w = st->next_phase + 0.05f;
    st->next_phase = w;
    if (2.0f < w) {
        st->next_phase = w - 2.0f;
    }
    id = 0x470024 + (arena_menu_cursor_us - arena_menu_window_top_us);
    gui_element_get_position(id, &buf[0], &buf[1]);
    gui_element_set_position(0x470023, buf[0], buf[1]);
    t = st->next_phase;
    if (t <= 1.0f) {
        u = t;
    } else {
        u = 2.0f - t;
    }
    gui_element_set_colour(id, colour_lerp_us(0x66D6EEFA, 0x80FFFFFF, u));
    return r;
}
/* localdecomp:end func_L07_003BFBD8 */
