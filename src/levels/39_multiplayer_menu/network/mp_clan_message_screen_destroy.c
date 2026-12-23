#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00695000 */
/*
 * mp_clan_message_screen_destroy: Destructor of the CLAN MESSAGE screen (screen 7, vtable
 * `mp_clan_message_screen_vtable`): sets its vtable and runs the menu base destructor.
 */
extern u8 mp_clan_message_screen_vtable[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_clan_message_screen_destroy(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = mp_clan_message_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_00695000 */
