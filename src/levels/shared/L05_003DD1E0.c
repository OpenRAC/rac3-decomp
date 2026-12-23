#include "common.h"

/* localdecomp:start func_L05_003DD1E0 */
extern s32 func_L01_004561B8(u8 *);
extern s32 func_0038CAD0(u8 *);
extern void func_L05_003DCF78(u8 *);
/* Update for an emitter with a limited number of bursts: entering the state gives it 10, and
   each time its timer runs out while the byte at +0x31 is set it fires the next one. */
void func_L05_003DD1E0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (func_L01_004561B8(moby)) {
        *(s32 *)(pvars + 4) = 10;
    }
    if (func_0038CAD0(pvars) && moby[49] && *(s32 *)(pvars + 4) > 0) {
        func_L05_003DCF78(moby);
    }
}
/* localdecomp:end func_L05_003DD1E0 */
