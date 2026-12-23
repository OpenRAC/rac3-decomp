#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BE330 */
extern s32 func_0038CB00(void *);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C3FC0(void *, void *);
extern void func_0038D750(void *, s32, f32);

/* Eases the boss into its aiming pose over 50 ticks, moving a joint layer down by up to 6 units
   (probably crouching) and turning another towards the given angles. Returns 1 once the pose is
   reached. */
s32 func_L09_003BE330(u8 *boss, void *angles) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    if (pvars[0xD41] == 0) {
        pvars[0xD41] = 2;
        *(s16 *)(pvars + 0xD3A) = 50;
        *(f32 *)(pvars + 0xD3C) = 0.02f;
    }
    if (func_0038CB00(pvars + 0xD3A) != 0 || pvars[0xD41] == 1) {
        pvars[0xD41] = 1;
        return 1;
    }
    if (pvars[0xD41] == 2) {
        *(f32 *)(pvars + 0xC30) = func_003C3BE8(-(*(f32 *)(boss + 0x18) - 332.0f + -2.0f), 0.0f,
                                            (f32)*(s16 *)(pvars + 0xD3A) * *(f32 *)(pvars + 0xD3C));
        func_0038CE20(pvars + 0xC30, pvars + 0xC30, 1024.0f);
        if (angles != 0)
            func_003C3FC0(pvars + 0xC50, angles);
        else
            func_0038D750(pvars + 0xC50, 1, -0.017453292f);
    }
    return 0;
}
/* localdecomp:end func_L09_003BE330 */
