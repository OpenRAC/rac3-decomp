#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/starship_phoenix_records.h"
#include "structs/pad.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `challenge_menu_update` in
 * src/levels/03_starship_phoenix/gameplay/challenge_enemy_think.c: in the buttons & 0x40 arm 'r =
 * 1' is written AFTER the last call: with r = 1 right after `level_sound_play_us`(4, 0, 0) sched2
 * orders the argument moves a0, a1, a2 instead of retail's a2, a0, a1 (3 differing words).
 */

/* localdecomp:start func_L03_0032F7A0 */
extern struct Pad *hero_pad_us;
extern u8 *D_001DD144_sda;
__asm__(".extern D_001DD144_sda, 4");
extern u8 D_001DD148_sda;
__asm__(".extern D_001DD148_sda, 1");
extern u8 D_001DD149_sda;
__asm__(".extern D_001DD149_sda, 1");
extern s32 D_L03_001DF594;
extern void moby_set_state(void *, s32, s32);
extern void pad_reset_input_us(void *);
extern s32 level_sound_play_us(s32, s32, s32);
extern void challenge_menu_refresh(void *);
extern void vr_course_begin_us(void *, s32);
extern void gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

/* Handles a menu list's input: button 0x10 or 0x40 closes it (returns 1), d-pad up/down moves the
 * selection and scrolls a 5-row window with a sound, and the selected row's color pulses between
 * two values. */
s32 challenge_menu_update_us(void) {
    s32 r;
    struct Moby *self;
    struct ChallengeMenuRecord *st;
    s32 buttons;
    s32 id;
    f32 t;
    f32 u;
    f32 w;
    f32 buf[2];

    r = 0;
    self = D_001DD144_sda;
    st = self->pvar;
    if (hero_pad_us->menu_pressed & 0x10) {
        D_L03_001DF594 = 2;
        moby_set_state(self, 12, -1);
        r = 1;
        pad_reset_input_us(hero_pad_us);
    }
    buttons = hero_pad_us->menu_pressed;
    if (buttons & 0x1000) {
        if (D_001DD149_sda != 0) {
            level_sound_play_us(3, 0, 0);
            D_001DD149_sda = D_001DD149_sda - 1;
            if (D_001DD149_sda < D_001DD148_sda) {
                D_001DD148_sda = D_001DD148_sda - 1;
            }
            challenge_menu_refresh(self);
            pad_reset_input_us(hero_pad_us);
        }
    } else if (buttons & 0x4000) {
        if (D_001DD149_sda < st->unk_112 - 1) {
            level_sound_play_us(3, 0, 0);
            D_001DD149_sda = D_001DD149_sda + 1;
            if (D_001DD149_sda - D_001DD148_sda >= 5) {
                D_001DD148_sda = D_001DD148_sda + 1;
            }
            challenge_menu_refresh(self);
            pad_reset_input_us(hero_pad_us);
        }
    } else if (buttons & PAD_CONFIRM) {
        D_L03_001DF594 = 2;
        level_sound_play_us(4, 0, 0);
        vr_course_begin_us(self, st->challenge);
        pad_reset_input_us(hero_pad_us);
        r = 1;
    }
    w = st->next_phase + 0.05f;
    st->next_phase = w;
    if (2.0f < w) {
        st->next_phase = w - 2.0f;
    }
    id = 0x470024 + (D_001DD149_sda - D_001DD148_sda);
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
/* localdecomp:end func_L03_0032F7A0 */
