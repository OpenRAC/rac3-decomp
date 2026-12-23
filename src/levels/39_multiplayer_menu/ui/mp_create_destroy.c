#include "common.h"

/* localdecomp:start func_L39_0069A120 */
void func_L39_00688400(void *, s32);
void func_L39_006CC158(void *, s32);
extern u8 D_L39_0047CFD8[];

/* mp_create_destroy: (screen, flags) Restore the Create Game method table and release the
 * settings buffer before calling the base destructor with the supplied flags. */
void func_L39_0069A120(void *screen, s32 flags) {
    *(void **)((u8 *)screen + 0x60) = D_L39_0047CFD8;
    func_L39_006CC158(screen + 0x384, 2);
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_0069A120 */
