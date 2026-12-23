#include "common.h"

/* declared by functions of L33_003BD2E8.c, which this file was cut from */
extern void func_L33_003BD798();
extern void func_L33_003BD7C8(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* localdecomp:start func_L33_003BD6C8 */
__asm__(".extern D_L33_001DF184, 4");
typedef int u128_003BD6C8 __attribute__((mode(TI)));
extern s32 D_L33_001DF184;
extern u8 *func_003C24B0(s32, s32);
extern void func_003C6FB0(u8 *, s32 *, s32 *, s32 *);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Spawns a class 0x1E79 child moby with the parent's position, rotation and color, sets up its
   pvars and puts it in state 4; returns it, or 0 if none is free. */
u8 *func_L33_003BD6C8(u8 *parent) {
    u8 *child;
    s32 *pvars;
    s32 r, g, b;
    s32 duration;

    child = func_003C24B0(0x1E79, 0x20);
    if (child == 0) {
        return 0;
    }
    child[0x30] = 0xFF;
    *(s16 *)(child + 0x32) = 0xFF;
    pvars = *(s32 **)(child + 0x68);
    *(u128_003BD6C8 *)(child + 0x10) = *(u128_003BD6C8 *)(parent + 0x10);
    *(u128_003BD6C8 *)(child + 0xF0) = *(u128_003BD6C8 *)(parent + 0xF0);
    func_003C6FB0(parent, &r, &g, &b);
    func_L01_0043B9E8(child, r, g, b);
    duration = D_L33_001DF184;
    pvars[0] = -1;
    pvars[1] = 0;
    pvars[2] = -1;
    pvars[3] = 1;
    pvars[4] = duration;
    pvars[5] = duration - 1;
    func_L01_004450F0(child, 4, -1);
    return child;
}
/* localdecomp:end func_L33_003BD6C8 */

/* localdecomp:start func_L33_003BD798 */
extern u8 D_00142732[];
extern s32 func_L01_004561B8(void);

/* State 1: on entering the state, sets the byte at D_00142732. */
void func_L33_003BD798(void) {
    if (func_L01_004561B8()) {
        D_00142732[0] = 1;
    }
}
/* localdecomp:end func_L33_003BD798 */

/* localdecomp:start func_L33_003BD7C8 */
extern s32 func_L01_004561B8(void);
extern s32 D_L33_001DF17C;
extern void func_L30_0034DAC0(u8 *);
extern s32 func_0038CAD0(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* State 3: on entry starts the fade timer and resets the emitter; when the timer runs out the
   moby returns to state 1. */
void func_L33_003BD7C8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (((s32 (*)(u8 *))func_L01_004561B8)(moby)) {
        *(s32 *)(pvars + 20) = D_L33_001DF17C;
        func_L30_0034DAC0(pvars + 8);
    }
    if (func_0038CAD0(pvars + 20)) {
        func_L01_004450F0(moby, 1, -1);
    }
}
/* localdecomp:end func_L33_003BD7C8 */
