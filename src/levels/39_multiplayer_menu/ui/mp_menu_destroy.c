#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00688400 */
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
/* Clears a menu and destroys it as a widget. */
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
