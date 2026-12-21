#include "common.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void func_L39_00688400(void *, s32);

/* localdecomp:start func_L39_006B15A8 */
void func_L39_00688400(void *, s32);
void func_L39_006CC158(void *, s32);
extern u8 D_L39_0047E210[];

/* mp_online_destroy: (screen, flags) Restore the Online Play method table and release the
 * settings buffer before calling the base destructor with the supplied flags. */
void func_L39_006B15A8(void *screen, s32 flags) {
    *(void **)((u8 *)screen + 0x60) = D_L39_0047E210;
    func_L39_006CC158(screen + 0x2B8, 2);
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006B15A8 */
