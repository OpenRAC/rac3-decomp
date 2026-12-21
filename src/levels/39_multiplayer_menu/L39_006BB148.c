#include "common.h"

/* localdecomp:start func_L39_006BB148 */
void func_L39_00688400(void *, s32);
void func_L39_006CC158(void *, s32);
extern u8 D_L39_0047E880[];

/* mp_city_destroy: (screen, flags) Restore the city lobby method table and release the settings
 * buffer before calling the base destructor with the supplied flags. */
void func_L39_006BB148(void *screen, s32 flags) {
    *(void **)((u8 *)screen + 0x60) = D_L39_0047E880;
    func_L39_006CC158(screen + 0x8590, 2);
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006BB148 */
