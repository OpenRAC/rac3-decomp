#include "common.h"

/*
 * The two button codes of the Asian versions' pause menu, each for one more skin, and the message
 * that shows the new skin's name.
 */

extern s32 gui_container_create(s32 id);
extern s32 gui_text_create(s32 id, char *text, u32 colour, f32 x, f32 y, f32 scale, f32 depth);
extern s32 gui_element_set_shadow_enabled(s32 id, s32 on);
extern s32 gui_container_add(s32 container, s32 element);
extern s32 gui_slot_assign(s32 slot, s32 element);
extern s32 gui_slot_release(s32 slot);
extern s32 gui_element_set_visible(s32 id, s32 on);
extern s32 gui_element_set_text(s32 id, char *text);
extern s32 gui_element_set_colour(s32 id, u32 colour);
extern s32 gui_screen_init(s32 *screen, void *enter, void *leave, void *update, s32 pre_draw, s32 post_draw);
extern s32 gui_screen_open(s32 *screen);
extern void gui_screen_set_stopped(s32 *screen);
extern void level_sound_play(s32 sound, s32 arg1, s32 arg2);
extern void skin_unlock_forward(s32 skin);
extern char *text_get(s32 id);

void cheat_popup_enter(void);
void cheat_popup_leave(s32 *screen);
void cheat_popup_update(void);

extern s32 cheat_popup_screen[2];
__asm__(".extern cheat_popup_screen, 8");
extern s32 cheat_popup_screen_ready;
__asm__(".extern cheat_popup_screen_ready, 4");
extern s32 cheat_popup_frames; /* how long each phase takes */
extern s32 cheat_popup_timer;
extern s32 cheat_popup_phase; /* 0: closed, 1: shown and blinking, 2: waiting to close */
__asm__(".extern cheat_popup_phase, 4");

/* Makes the message's box and text, both without content. */
void cheat_popup_enter(void) {
    cheat_popup_frames = 0;
    gui_container_create(0x560000);
    gui_text_create(0x560001, 0, 0x8066CCFF, 0.5f, 0.5f, 0.9f, 2.5f);
    gui_element_set_shadow_enabled(0x560001, 1);
    gui_container_add(0x560000, 0x560001);
    gui_slot_assign(0x1A, 0x560000);
}

/* Counts the message down. The text changes its colour every 8 of 15 frames, with a sound in each frame of the
   darker colour. */
void cheat_popup_update(void) {
    if (cheat_popup_phase != 0) {
        if (--cheat_popup_timer < 0) {
            cheat_popup_timer = 0;
        }
        if (cheat_popup_timer <= 0) {
            cheat_popup_timer = cheat_popup_frames;
            if (++cheat_popup_phase >= 3) {
                cheat_popup_phase = 0;
                gui_element_set_visible(0x560000, 0);
                gui_element_set_text(0x560001, 0);
            }
        }
        if (cheat_popup_phase == 1) {
            gui_element_set_colour(0x560001, cheat_popup_timer % 15 >= 8 ? 0x8040D0F0 : 0x80F0F0F0);
            if (cheat_popup_timer % 15 >= 8) {
                level_sound_play(3, 0, 0);
            }
        }
    }
}

/* Releases the message's slot. */
void cheat_popup_leave(s32 *screen) {
    gui_slot_release(0x1A);
    gui_screen_set_stopped(screen);
}

/* Returns the message's screen record. The first call makes it. */
s32 *cheat_popup_get_screen(void) {
    if (cheat_popup_screen_ready == 0) {
        gui_screen_init(cheat_popup_screen, cheat_popup_enter, cheat_popup_leave, cheat_popup_update, 0, 0);
        cheat_popup_screen_ready = 1;
    }
    return cheat_popup_screen;
}

/* Shows TEXT for two times 60 frames. */
void cheat_popup_show(char *text) {
    gui_screen_open(cheat_popup_get_screen());
    cheat_popup_phase = 1;
    cheat_popup_frames = 60;
    cheat_popup_timer = 60;
    gui_element_set_visible(0x560000, 1);
    gui_element_set_text(0x560001, text);
}

typedef struct {
    s32 buttons[8]; /* -1 ends the list */
} CheatFirstCode;

typedef struct {
    s32 buttons[12]; /* -1 ends the list */
} CheatSecondCode;

typedef struct {
    /* 0x000 */ u8 unk_000[0x1C4];
    /* 0x1C4 */ s32 pressed;
} CheatPad;

extern CheatPad *cheat_pad;
__asm__(".extern cheat_pad, 16");
extern CheatFirstCode cheat_first_code;
__asm__(".extern cheat_first_code, 32");
extern CheatSecondCode cheat_second_code;
__asm__(".extern cheat_second_code, 48");
extern s32 cheat_first_step;
__asm__(".extern cheat_first_step, 4");
extern s32 cheat_second_step;
__asm__(".extern cheat_second_step, 4");
extern u8 cheat_first_done;
extern u8 cheat_second_done;

/* Compares the pressed buttons with the first code (up, down, up, down, square three times). The whole code
   unlocks skin 0x10 and shows its name. A wrong button starts again, at the second step when it is the code's
   first button. */
void cheat_skin_first_check(void) {
    CheatFirstCode code = cheat_first_code;
    s32 pressed = cheat_pad->pressed;

    if (pressed & 0xF080) {
        if (pressed == code.buttons[cheat_first_step]) {
            cheat_first_step++;
            if (code.buttons[cheat_first_step] == -1) {
                cheat_first_done = 1;
                cheat_popup_show(text_get(0x1FD2));
                skin_unlock_forward(0x10);
                level_sound_play(4, 0, 0);
                cheat_first_step = 0;
            }
        } else {
            cheat_first_step = 0;
            if (pressed == code.buttons[0]) {
                cheat_first_step = 1;
            }
        }
    }
}

/* The same for the second code (up twice, down twice, left twice, right twice, square three times) and skin 0x11. */
void cheat_skin_second_check(void) {
    CheatSecondCode code = cheat_second_code;
    s32 pressed = cheat_pad->pressed;

    if (pressed & 0xF080) {
        if (pressed == code.buttons[cheat_second_step]) {
            cheat_second_step++;
            if (code.buttons[cheat_second_step] == -1) {
                cheat_second_done = 1;
                cheat_popup_show(text_get(0x1FD3));
                skin_unlock_forward(0x11);
                level_sound_play(4, 0, 0);
                cheat_second_step = 0;
            }
        } else {
            cheat_second_step = 0;
            if (pressed == code.buttons[0]) {
                cheat_second_step = 1;
            }
        }
    }
}
