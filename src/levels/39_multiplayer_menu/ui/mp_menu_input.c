#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0068AEF8 */
/*
 * mp_menu_input: Passes a menu event to a screen's highlighted widget. First re-checks the
 * highlight (`mp_menu_fix_highlight`) and hides the cursor hint, then calls the widget's input method
 * (vtable entry 5, +0x14) with the event. Returns 1 when the widget used it, otherwise 0.
 */
typedef struct {
    s32 pad0[0x18];
    s32 (**vtable)(void *, s32);
} MpInputWidget;
typedef struct {
    u8 pad0[0x110];
    MpInputWidget *widgets[(0x290 - 0x110) / 4];
    s32 highlighted;
} MpInputMenu;
/* defined later in this file with an S0_68B3C0 * parameter; no prototype here so the types agree */
s32 mp_menu_fix_highlight();
extern void mp_menu_status_line_tick(void);

s32 mp_menu_input(MpInputMenu *menu, s32 event) {
    mp_menu_fix_highlight(menu);
    mp_menu_status_line_tick();
    if (menu->highlighted >= 0) {
        MpInputWidget *widget = menu->widgets[menu->highlighted];
        if (widget->vtable[5](widget, event) == 1) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0068AEF8 */
