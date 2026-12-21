#include "common.h"

/* localdecomp:start func_L39_0069C710 */
extern u8 D_L39_0047D110[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_rules_destroy: (screen, flags) Restore the extra game options method table and call the
 * base destructor with the supplied flags. */
void func_L39_0069C710(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047D110;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_0069C710 */
