#include "common.h"

/* localdecomp:start func_L39_00688400 */
/*
 * mp_menu_destroy: Destructor of the menu screen base class (vtable D_L39_0047C2F8: up to 96
 * widgets at +0x110, their count at +0x10C, the highlighted widget at +0x290, the widget arena
 * at +0x2A4): resets the widget count and slots and the highlighted widget, then runs the base
 * destructor.
 */
typedef struct {
    u8 pad0[0x60];
    u8 *vtable;
    u8 pad64[0x10C - 0x64];
    s32 widget_count;
    s32 widgets[0x60];
    s32 highlighted;
} S_00688400;
extern void func_L39_0067EEC8(u8 *, s32);
extern u8 D_L39_0047C2F8[];
void func_L39_00688400(S_00688400 *menu, s32 flags) {
    s32 i;
    menu->widget_count = 0;
    menu->vtable = D_L39_0047C2F8;
    for (i = 0x5F; i >= 0; i--) {
        menu->widgets[i] = 0;
    }
    menu->highlighted = -1;
    func_L39_0067EEC8((u8 *)menu, flags);
}
/* localdecomp:end func_L39_00688400 */
