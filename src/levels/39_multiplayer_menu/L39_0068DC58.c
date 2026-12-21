#include "common.h"

/* localdecomp:start func_L39_0068DC58 */
/*
 * mp_announcements_screen_input: Handles one menu event for the ANNOUNCEMENTS screen (screen 2,
 * vtable D_L39_0047C620) and returns 1 when used. Triangle (5) plays the back sound and closes
 * the screen (func_L39_0068E110 and func_L39_0068E0E8) with the request 0. Cross (7) asks for
 * screen 25 (the Online Play hub). Up (1) and R1 (14) scroll the text up, Down (2) and R2 (15)
 * scroll it down, easing the scroll value (+0x770) toward 0 or -range (+0x774) and passing it
 * to the list (vtable +0xD8).
 */
typedef struct V_0068DC58 V_0068DC58;
typedef struct O_0068DC58 {
    char _p0[0x60];
    V_0068DC58 *f60;
} O_0068DC58;
struct V_0068DC58 {
    char _p0[0xD8];
    void (*fD8)(O_0068DC58 *, f32, f32);
};
typedef struct {
    char _p0[0x114];
    O_0068DC58 *f114;
    char _p118[0x770 - 0x118];
    f32 f770;
    f32 f774;
} S_0068DC58;
typedef struct {
    char _p0[0x284];
    s32 f284;
} G_0068DC58;

__asm__(".extern D_L39_00247914, 16");
extern G_0068DC58 *D_L39_00247914;
void func_L39_0068DDC8(S_0068DC58 *);
s32 func_L39_00688340(s32, s32, s32);
void func_L39_0068E110(S_0068DC58 *);
void func_L39_0068E0E8(S_0068DC58 *);
s32 func_L39_0068AEF8(S_0068DC58 *, s32);
void func_003C4138(f32 *, f32, f32);

s32 func_L39_0068DC58(S_0068DC58 *menu, s32 event) {
    O_0068DC58 *list;

    func_L39_0068DDC8(menu);
    if (event == 5) {
        func_L39_00688340(0x17, 0, 0);
        func_L39_0068E110(menu);
        func_L39_0068E0E8(menu);
        D_L39_00247914->f284 = 0;
        return 1;
    }
    if (func_L39_0068AEF8(menu, event) != 0) {
        return 1;
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        D_L39_00247914->f284 = 0x19;
        return 1;
    }
    if (event == 1 || event == 0xE) {
        func_003C4138(&menu->f770, 0.0f, 0.03f);
        list = menu->f114;
        list->f60->fD8(list, 0.0f, menu->f770);
        return 1;
    }
    if (event == 2 || event == 0xF) {
        func_003C4138(&menu->f770, -menu->f774, 0.03f);
        list = menu->f114;
        list->f60->fD8(list, 0.0f, menu->f770);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0068DC58 */
