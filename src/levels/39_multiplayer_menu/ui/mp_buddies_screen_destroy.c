#include "common.h"

/* localdecomp:start func_L39_00690868 */
/*
 * mp_buddies_screen_destroy: Destructor of the BUDDIES screen (screen 4, vtable
 * D_L39_0047C820): sets its vtable and runs the menu base destructor.
 */
extern u8 D_L39_0047C820[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00690868(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = D_L39_0047C820;
    func_L39_00688400(menu, flags);
}
/* localdecomp:end func_L39_00690868 */
