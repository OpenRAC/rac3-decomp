/* PAL mp_core near miss for src/mp_core/190338.c (the USB keyboard report handler).
 * 136 differing words with the file's SN flags (`-O2 -G8 -fopt-stack
 * -mno-check-zero-division`); 1 with `@ee296 @newas -O2 -G0 -fno-strict-aliasing`,
 * the line of its neighbours 18FB90.c and 190580.c, which its code shows (daddu
 * moves, no $gp, short loops padded by the new assembler; the line is unchanged as
 * it does not match): the empty loop over report->count ends in `bnel` with the
 * `i++` in its slot where retail has `bnez` at 001904A4. A fresh variable for that
 * loop, a while loop and testing against n instead of report->count do not help
 * (27, 1 and 8 words). The key dump only matches as an inline helper with line[]
 * declared before text[]. Callees as declared in 18FB90.c, 11D380.c, 120048.c. */
#include "structs/mp_input.h"

extern InputState D_001EB760;
extern char D_001C2688[];
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);
extern void func_001901A8(Keyboard *keyboard, InputReport *report);
extern s32 func_0018FF80(Keyboard *keyboard, InputReport *report);
extern s32 func_00190098(Keyboard *keyboard, InputReport *report);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00120048(char *, const char *, ...);
extern char *func_001202F4(char *, char *);

static __inline__ void dumpHeld(Keyboard *keyboard)
{
    s32 row;
    s32 bit;
    char line[200];
    char text[100];

    line[0] = 0;
    for (row = 0; row < 32; row++) {
        for (bit = 0; bit < 8; bit++) {
            if ((keyboard->held[row] >> bit) & 1) {
                func_00120048(text, D_001C2688, row * 8 + bit);
                func_001202F4(line, text);
            }
        }
    }
}

s32 func_00190338(InputReport *report)
{
    s32 i;
    s32 n;
    Keyboard *keyboard;

    for (i = 0; i < D_001EB760.keyboardCount; i++) {
        if (D_001EB760.keyboards[i].device.id == report->id) {
            break;
        }
    }
    if (i >= D_001EB760.keyboardCount) {
        return 0x80000000;
    }
    keyboard = &D_001EB760.keyboards[i];
    if (report->error != 0) {
        keyboard->error = report->error;
        return report->error;
    }
    if (report->data[2] == 1) {
        report->count = 0;
        keyboard->error = 0x8000000C;
        return 0x8000000C;
    }
    func_001262A0(D_001EB760.lock);
    func_001901A8(keyboard, report);
    keyboard->leds = report->leds;
    keyboard->modifiers = report->modifiers;
    n = 0;
    for (i = 0; i < 6; i++) {
        if (report->data[i + 2] != 0) {
            report->data[n++] = report->data[i + 2];
        }
    }
    report->count = n;
    for (i = 0; i < report->count; i++) {
    }
    keyboard->error = func_0018FF80(keyboard, report);
    keyboard->error = func_00190098(keyboard, report);
    func_0011D380(keyboard->keys, report->data, report->count);
    keyboard->keyCount = report->count;
    func_00126280(D_001EB760.lock);
    dumpHeld(keyboard);
    return keyboard->error;
}
