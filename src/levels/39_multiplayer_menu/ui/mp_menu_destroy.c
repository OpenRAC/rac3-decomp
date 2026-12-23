#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00688400 */
/*
 * mp_menu_destroy: Destructor of the menu screen base class (vtable `mp_menu_vtable`: up to 96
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
} MpMenuBase;
extern void mp_widget_destroy(u8 *, s32);
extern u8 mp_menu_vtable[];
void mp_menu_destroy(MpMenuBase *menu, s32 flags) {
    s32 i;
    menu->widget_count = 0;
    menu->vtable = mp_menu_vtable;
    for (i = 0x5F; i >= 0; i--) {
        menu->widgets[i] = 0;
    }
    menu->highlighted = -1;
    mp_widget_destroy((u8 *)menu, flags);
}
/* localdecomp:end func_L39_00688400 */
