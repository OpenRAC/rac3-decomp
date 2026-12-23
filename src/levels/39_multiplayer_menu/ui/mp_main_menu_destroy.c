#include "common.h"

/* localdecomp:start func_L39_006B0998 */
extern u8 D_L39_0047E0A0[];
void func_L39_00688400(void *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_main_menu_destroy: (screen, flags) Restore the multiplayer main menu method table and call
 * the base destructor with the supplied flags. */
void func_L39_006B0998(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047E0A0;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006B0998 */
