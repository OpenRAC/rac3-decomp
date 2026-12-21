#include "common.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C8250 */
extern u8 D_L39_0047EBA0[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_city_select_destroy: (screen, flags) Restore the City Select method table and call the
 * base destructor with the supplied flags. */
void func_L39_006C8250(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047EBA0;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006C8250 */
