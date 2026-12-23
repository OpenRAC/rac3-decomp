#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0068D9B0 */
/*
 * mp_announcements_screen_destroy: Destructor of the ANNOUNCEMENTS screen (screen 2, vtable
 * `mp_announcements_screen_vtable`): sets its vtable and runs the menu base destructor.
 */
extern u8 mp_announcements_screen_vtable[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_announcements_screen_destroy(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = mp_announcements_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_0068D9B0 */
