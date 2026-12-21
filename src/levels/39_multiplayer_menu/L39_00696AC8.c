#include "common.h"

/* localdecomp:start func_L39_00696AC8 */
/*
 * mp_clan_lobby_screen_destroy: Destructor of the clan lobby screen (screen 9, vtable
 * D_L39_0047CDB0): sets its vtable and runs the menu base destructor.
 */
extern u8 D_L39_0047CDB0[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00696AC8(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = D_L39_0047CDB0;
    func_L39_00688400(menu, flags);
}
/* localdecomp:end func_L39_00696AC8 */
