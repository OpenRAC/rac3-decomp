#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_keyboard_input.h"

/* localdecomp:start func_L39_006AAA08 */
typedef struct {
    u8 pad[0x110];
    void *items[0x40];
} KeyboardData;
typedef struct {
    u8 pad[0x60];
    struct {
        u8 pad[0x30];
        void (*getPosition)(void *, f32 *, f32 *);
        void (*getSize)(void *, f32 *, f32 *);
    } *methods;
} KeyboardWidget;

extern void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_keyboard_set_modifiers(void *, s32, s32);
extern void mp_keyboard_update_labels(void *);
extern void mp_keyboard_delete(void *);
extern void mp_keyboard_append(void *, s32);
extern s32 mp_keyboard_has_character(s32);
extern s32 mp_keyboard_glyph(s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_keyboard_move(void *, s32, s32);
extern void mp_keyboard_refresh_text(void *);
extern void mp_menu_highlight_set(void *, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void *mp_keyboard_trim(void *);
extern void *mp_strcpy(void *, void *);
extern s32 mp_first_card_type __attribute__((section(".data")));
extern u8 *mp_menu_manager;

extern s32 mp_keyboard_event_count;
extern s32 mp_keyboard_events[] __attribute__((section(".sdata")));

/* the menu manager's next state (`mp_menu_manager`->f284 in L39_006992D8.c) */
/* setMenuState_006AAA08: (id) Request the next menu screen. */
static __inline__ void setMenuState_006AAA08(s32 id) {
    *(s32 *)(mp_menu_manager + 0x284) = id;
}

/* mp_keyboard_input: (screen, event) Process USB keys and controller commands. Commit trimmed
 * text on Done or dismiss without copying on cancel. Return 1 for a handled event, 0 otherwise. */
s32 mp_keyboard_input(u8 *screen, s32 event) {
    s32 i;
    s32 keyCode;
    s32 pages;
    s32 page;
    s32 glyph;
    s32 lo;
    u8 hi;
    s32 focus;
    u8 *keyData;
    KeyboardWidget *widget;
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    (*(s32 *)(screen + 0x398))++;
    if (mp_menu_input(screen, event)) {
        return 1;
    }
    /* Profile entry can be cancelled if the memory card stops being ready. */
    if (screen[0x3BC] != 0 && mp_first_card_type != 2) {
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if (mp_keyboard_event_count != 0) {
        for (i = 0; i < mp_keyboard_event_count; i++) {
            keyCode = mp_keyboard_events[i];
            /* The high bit marks a special USB key. Ordinary keys carry character codes. */
            if (keyCode == (s32)0x80000039) {
                mp_keyboard_set_modifiers(screen, screen[0x2A9], screen[0x2A8] ^ 1);
            } else if (keyCode == (s32)0x800000E1) {
                mp_keyboard_set_modifiers(screen, screen[0x2A9] ^ 1, screen[0x2A8]);
            } else if (keyCode == (s32)0x800000E2) {
                pages = *(s32 *)(screen + 0x2B4);
                if (pages >= 3) {
                    page = *(s32 *)(screen + 0x2B0);
                    if (page < 2) {
                        *(s32 *)(screen + 0x2B0) = 2;
                    } else {
                        *(s32 *)(screen + 0x2B0) = page + 1;
                        if (page + 1 >= pages) {
                            *(s32 *)(screen + 0x2B0) = 0;
                        }
                    }
                }
                mp_keyboard_update_labels(screen);
            } else if (keyCode == 8) {
                mp_keyboard_delete(screen);
            } else if (keyCode == 0x1B) {
                setMenuState_006AAA08(0x2C);
            } else if (keyCode == 9) {
                mp_keyboard_append(screen, 0x20);
                mp_keyboard_append(screen, 0x20);
            } else if (keyCode == 10) {
                *(s16 *)(screen + 0x2B8) = 1;
                mp_strcpy(*(void **)(screen + 0x2C4), mp_keyboard_trim(screen));
                setMenuState_006AAA08(0x2C);
                return 1;
            } else if (keyCode >= 0) {
                if ((u32)(keyCode - 0x20) < 0xE1) {
                    if (mp_keyboard_has_character(keyCode) || mp_keyboard_events[i] == 0x20) {
                        glyph = mp_keyboard_glyph(*(s16 *)&mp_keyboard_events[i]);
                        lo = glyph & 0xFF;
                        glyph >>= 8;
                        hi = glyph;
                        if (hi & 0x80) {
                            mp_keyboard_append(screen, hi);
                        }
                        mp_keyboard_append(screen, lo);
                    }
                }
            }
        }
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x2F) || event == 0xB) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_set_modifiers(screen, screen[0x2A9] ^ 1, 0);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x30) || event == 0xC) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_set_modifiers(screen, 0, screen[0x2A8] ^ 1);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x31) || event == 0xE) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_append(screen, 0x20);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x32) || event == 6) {
        level_sound_play_now(3, 0, 0);
        *(s16 *)(screen + 0x2B8) = 1;
        mp_strcpy(*(void **)(screen + 0x2C4), mp_keyboard_trim(screen));
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x33) || event == 8) {
        level_sound_play_now(5, 0, 0);
        mp_keyboard_delete(screen);
        return 1;
    }
    if (event == 7) {
        if (*(s32 *)(screen + 0x290) >= 2) {
            if (*(s32 *)(screen + 0x290) < 0x2F) {
                level_sound_play_now(4, 0, 0);
                keyData = ((KeyboardData *)screen)->items[*(s32 *)(screen + 0x290)];
                {
                    s32 leadByte = keyData[0x14];
                    s32 trailByte = keyData[0x15];
                    mp_keyboard_append(screen, leadByte);
                    if (leadByte & 0x80) {
                        mp_keyboard_append(screen, trailByte);
                    }
                }
                return 1;
            }
        }
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x34) || event == 5) {
        if (event == 7) {
            level_sound_play_now(4, 0, 0);
        } else {
            level_sound_play_now(0x17, 0, 0);
        }
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x35) || event == 0xF) {
        level_sound_play_now(3, 0, 0);
        return 1;
    }
    if (event == 3) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_move(screen, 0, -1);
        return 1;
    }
    if (event == 4) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_move(screen, 0, 1);
        return 1;
    }
    if (event == 1) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_move(screen, -1, 0);
        return 1;
    }
    if (event == 2) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_move(screen, 1, 0);
        return 1;
    }
    mp_keyboard_refresh_text(screen);
    focus = *(s32 *)(screen + 0x290);
    if ((u32)(focus - 2) < 0x32) {
        widget = ((KeyboardData *)screen)->items[focus];
        widget->methods->getPosition(widget, &x, &y);
        widget = ((KeyboardData *)screen)->items[*(s32 *)(screen + 0x290)];
        widget->methods->getSize(widget, &width, &height);
        mp_menu_highlight_set(screen, x, y, width, height, 0.026f, 0.25f, 0, 3, 3);
    } else {
        mp_menu_highlight_set(screen, 2.0f, 2.0f, 0.0f, 0.0f, 0.026f, 0.25f, 0, 3, 3);
    }
    return 0;
}
/* localdecomp:end func_L39_006AAA08 */
