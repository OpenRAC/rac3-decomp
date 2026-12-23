#include "common.h"

/* localdecomp:start func_L39_0068AEF8 */
/*
 * mp_menu_input: Passes a menu event to a screen's highlighted widget. First re-checks the
 * highlight (func_L39_0068B3C0) and hides the cursor hint, then calls the widget's input method
 * (vtable entry 5, +0x14) with the event. Returns 1 when the widget used it, otherwise 0.
 */
typedef struct {
    s32 pad0[0x18];
    s32 (**vtable)(void *, s32);
} S1_68AEF8;
typedef struct {
    u8 pad0[0x110];
    S1_68AEF8 *widgets[(0x290 - 0x110) / 4];
    s32 highlighted;
} S0_68AEF8;
/* defined later in this file with an S0_68B3C0 * parameter; no prototype here so the types agree */
s32 func_L39_0068B3C0();
extern void func_L39_00689A90(void);

s32 func_L39_0068AEF8(S0_68AEF8 *menu, s32 event) {
    func_L39_0068B3C0(menu);
    func_L39_00689A90();
    if (menu->highlighted >= 0) {
        S1_68AEF8 *widget = menu->widgets[menu->highlighted];
        if (widget->vtable[5](widget, event) == 1) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0068AEF8 */
