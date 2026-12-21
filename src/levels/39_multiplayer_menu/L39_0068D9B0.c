#include "common.h"

/* localdecomp:start func_L39_0068D9B0 */
/*
 * mp_announcements_screen_destroy: Destructor of the ANNOUNCEMENTS screen (screen 2, vtable
 * D_L39_0047C620): sets its vtable and runs the menu base destructor.
 */
extern u8 D_L39_0047C620[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_0068D9B0(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = D_L39_0047C620;
    func_L39_00688400(menu, flags);
}
/* localdecomp:end func_L39_0068D9B0 */
