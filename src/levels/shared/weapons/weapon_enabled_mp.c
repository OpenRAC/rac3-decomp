#include "common.h"

/* localdecomp:start func_L39_0067A748 */
extern u8 *D_L39_00241640[];
extern s32 func_L39_0067A6D0(void);

/* Returns 1 if the weapon is enabled in the match settings (mask byte at +0x199), or if there
   are no settings. The weapon id passed in goes straight to func_L39_0067A6D0. */
s32 func_L39_0067A748(void) {
    u8 *settings = D_L39_00241640[0];
    s32 enabled = 1;
    if (settings != 0) {
        s32 mask = settings[409];
        enabled = (mask >> func_L39_0067A6D0()) & 1;
    }
    return enabled;
}
/* localdecomp:end func_L39_0067A748 */
