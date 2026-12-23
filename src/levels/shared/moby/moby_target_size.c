#include "common.h"

typedef struct {
    u8 pad[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} S_1A4BE0_0034CE78;

/* localdecomp:start func_L30_0034CE78 */
extern S_1A4BE0_0034CE78 D_1A4BE0;
extern f32 D_L30_001DD4AC;
extern f32 D_L30_001DD4B0;
extern s32 func_L30_0034CF00(u8 *obj);

/* Returns a moby's target height or size: a fixed value for the hero (a different one in hero
   state 0xA3), the value at +0x10 of its target record when it has one, else its bounding radius
   scaled down, and 0.5 for no moby. */
f32 func_L30_0034CE78(u8 *moby) {
    s32 record;

    if (moby == 0) {
        return 0.5f;
    }
    if (moby == D_1A4BE0.p25C0) {
        if (D_1A4BE0.w25C4 == 0xA3) {
            return D_L30_001DD4B0;
        }
        return D_L30_001DD4AC;
    }
    record = func_L30_0034CF00(moby);
    if (record != 0) {
        return *(f32 *)(record + 0x10);
    }
    return *(f32 *)(moby + 0xC) * 0.00048828125f;
}
/* localdecomp:end func_L30_0034CE78 */

/* localdecomp:start func_L30_0034CF00 */
/* Returns the pointer in the first word of the moby's pvars when mode bit 0x20 is set, else 0. */
s32 func_L30_0034CF00(u8 *moby) {
    s32 *p;
    if (!(*(u16 *)(moby + 52) & 0x20)) {
        return 0;
    }
    p = *(s32 **)(moby + 104);
    return *p;
}
/* localdecomp:end func_L30_0034CF00 */
