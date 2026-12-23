#include "common.h"

/* localdecomp:start func_L08_003A0888 */
extern s32 func_L08_003A0AC0(void *);
extern void func_L08_003A0D40(void *);
extern void *func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern u8 func_L01_0044CE88(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L08_003A0E90(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the small splitting enemy: initialization, taking hits (which also alerts
   its group), infection and target search. Returns 1 when it has died. */
s32 func_L08_003A0888(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;

    if (moby[0x20] == 0 && func_L08_003A0AC0(moby) != 0) return 1;
    if (pvars[0x3E] == 2) goto done;
    hit = (u8 *)func_L01_00447490(moby, 0x10000, 0);
    if (func_0038CB00(pvars + 0x36) == 0) hit = 0;
    if (hit != 0 && moby[0x95] != 5) {
        pvars[0x47] = func_L01_0044CE88(*(void **)(hit + 0x20));
        *(f32 *)(pvars + 0x30) -= *(f32 *)(hit + 0x2C);
        func_L01_004450F0(moby, 12, 3);
        func_L08_003A0E90(moby);
    }
    moby[0xA8] = 0xFF;
    if (moby[0x95] != 5) func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
done:
        func_L08_003A0D40(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 5);
        if (moby[0x95] == 0) func_L01_00456C98(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x184), 10.0f, 1.0f);
        else func_L01_00456C98(moby, *(s32 *)(pvars + 0x188), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x18C), 10.0f, 1.0f);
    } else {
        if (moby[0x95] == 2) func_L01_00456BD0(moby, 3);
        if (moby[0x95] == 0) func_L01_00456C98(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x184), 10.0f, 1.0f);
        else func_L01_00456C98(moby, *(s32 *)(pvars + 0x188), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x18C), 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L08_003A0888 */
