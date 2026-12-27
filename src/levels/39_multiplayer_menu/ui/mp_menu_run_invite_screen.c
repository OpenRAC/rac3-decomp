#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L39_006873F0 */
extern void func_L39_006A5F28(void *, s32, s32);
extern void mp_menu_run_overlay(void *, s32);
/*
 * Opens the invitations. Returns 1 if they were opened. Returns 1, or 0 when the screen does not
 * exist.
 */
s32 mp_menu_run_invite_screen(struct MpMenuManager *manager, s32 a1, s32 a2, s32 flag) {
    u8 *screen = manager->screens[17];
    if (screen != 0) {
        func_L39_006A5F28(screen, a1, a2);
        screen[0x2B0] = flag;
        mp_menu_run_overlay(manager, 0x11);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006873F0 */

/* localdecomp:start func_L39_00687450 */
typedef struct {
    /* 0x000 */ u8 pad[0x394];
    /* 0x394 */ int max_length;
} S_Inner;
typedef struct {
    /* 0x00 */ u8 pad[0xB0];
    /* 0xB0 */ S_Inner *keyboard;
} S_Outer;
extern void mp_keyboard_set_title(S_Inner *, int);
extern void mp_keyboard_bind(S_Inner *, int);
extern void mp_keyboard_restrict_layout(S_Inner *, int);
extern void mp_keyboard_watch_card(S_Inner *, int);
/*
 * Opens the keyboard for a text. Returns 1 if the text was accepted. Opens screen 19, the
 * on-screen keyboard (object), and waits for it. a1 is the title (`mp_keyboard_set_title`), a2 the
 * text buffer that is edited in place (`mp_keyboard_bind`), a4 the buffer size (the longest text
 * is a4 - 1 characters, at most 199) and a5 and a6 two more settings of the keyboard
 * (`mp_keyboard_restrict_layout` and `mp_keyboard_watch_card`).
 */
int mp_menu_text_input(S_Outer *manager, int title, int buffer, int a3, int size, int layout, int watch_card)
{
    S_Inner *keyboard = manager->keyboard;
    int max_length;
    if (keyboard != 0) {
        mp_keyboard_set_title(keyboard, title);
        mp_keyboard_bind(keyboard, buffer);
        mp_keyboard_restrict_layout(keyboard, layout);
        max_length = size - 1; keyboard->max_length = (max_length < 200) ? max_length : 199;
        mp_keyboard_watch_card(keyboard, watch_card);
        mp_menu_run_overlay(manager, 0x13);
        return buffer;
    }
    return 0;
}
/* localdecomp:end func_L39_00687450 */
