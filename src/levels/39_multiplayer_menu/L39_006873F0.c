#include "common.h"

typedef struct { u8 pad0[0xF4]; u8 *p; } O_A;

/* localdecomp:start func_L39_006873F0 */
/*
 * mp_menu_run_invite_screen: Opens screen 17 (game invitation and player search, the object at
 * +0xA8) as a popup: sets it up with a1 and a2 (func_L39_006A5F28), stores val in its byte
 * +0x2B0 and runs it with mp_menu_run_overlay. Returns 1, or 0 when the screen does not exist.
 */
extern void func_L39_006A5F28(void *, s32, s32);
extern void func_L39_00687268(void *, s32);
s32 func_L39_006873F0(u8 *manager, s32 a1, s32 a2, s32 val) {
    u8 *screen = *(u8 **)(manager + 0xA8);
    if (screen != 0) {
        func_L39_006A5F28(screen, a1, a2);
        screen[0x2B0] = val;
        func_L39_00687268(manager, 0x11);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006873F0 */

/* localdecomp:start func_L39_00687450 */
/*
 * mp_menu_text_input: Opens screen 19, the on-screen keyboard (object at +0xB0), and waits for
 * it. a1 is the title (func_L39_006AB6D0), a2 the text buffer that is edited in place
 * (func_L39_006AB700), a4 the buffer size (the longest text is a4 - 1 characters, at most 199)
 * and a5 and a6 two more settings of the keyboard (func_L39_006AB778 and func_L39_006AB6F8).
 * Returns the buffer, or 0 when the keyboard screen does not exist. The port feeds its host
 * keyboard into this screen.
 */
typedef struct { u8 pad[0x394]; int f394; } S_Inner;
typedef struct { u8 pad[0xB0]; S_Inner *fB0; } S_Outer;
extern void func_L39_006AB6D0(S_Inner *, int);
extern void func_L39_006AB700(S_Inner *, int);
extern void func_L39_006AB778(S_Inner *, int);
extern void func_L39_006AB6F8(S_Inner *, int);
extern void func_L39_00687268(void *, s32);
int func_L39_00687450(S_Outer *manager, int a1, int a2, int a3, int a4, int a5, int a6)
{
    S_Inner *keyboard = manager->fB0;
    int t;
    if (keyboard != 0) {
        func_L39_006AB6D0(keyboard, a1);
        func_L39_006AB700(keyboard, a2);
        func_L39_006AB778(keyboard, a5);
        t = a4 - 1; keyboard->f394 = (t < 200) ? t : 199;
        func_L39_006AB6F8(keyboard, a6);
        func_L39_00687268(manager, 0x13);
        return a2;
    }
    return 0;
}
/* localdecomp:end func_L39_00687450 */
