#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0068D9B0 */
extern u8 mp_announcements_screen_vtable[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_announcements_screen_destroy(struct MpErrorDialogScreen2 *menu, s32 flags)
{
    menu->unk_60 = mp_announcements_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_0068D9B0 */
