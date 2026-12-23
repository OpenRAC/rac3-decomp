#include "common.h"

/* localdecomp:start func_L04_003CFC98 */
void func_L01_004450F0(s32, s32, s32);
void func_L04_003CE760(void *, s32, s32, s32);

/* Orders the ranger into state 13, which waits for its timer before taking off; clears that
   timer and restarts its standing animation. */
void func_L04_003CFC98(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x2F4) = 0;
    func_L01_004450F0((s32) moby, 0xD, 3);
    func_L04_003CE760(moby, 1, 0, 1);
    func_L04_003CE760(moby, 0, 0, 1);
}
/* localdecomp:end func_L04_003CFC98 */

/* localdecomp:start func_L04_003CFCF8 */
s32 func_00382498(s32, s32);
f32 func_003824E0(f32, f32);
f32 func_0038DAB8(f32, f32);

/* Sets up a flight: a short random delay, the heading (arg1, jittered by half a degree), the
   starting circle angle (arg1 + arg2), a random radius of 4 to 6 units and the distance along
   the heading (arg3) past which the ranger may leave. */
void func_L04_003CFCF8(void *moby, f32 heading, f32 circle_offset, f32 leave_distance) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    *(s32 *)(pvars + 0x2F4) = func_00382498(1, 6);
    *(f32 *)(pvars + 0x310) = leave_distance;
    *(f32 *)(pvars + 0x314) = func_0038DAB8(heading, func_003824E0(-0.008726646192371845f, 0.008726646192371845f));
    *(f32 *)(pvars + 0x318) = func_0038DAB8(heading, circle_offset);
    *(f32 *)(pvars + 0x31C) = func_003824E0(4.0f, 6.0f);
}
/* localdecomp:end func_L04_003CFCF8 */

/* localdecomp:start func_L04_003CFDA8 */
typedef int u128_t __attribute__((mode(TI)));

/* Sets the ranger's home position (pvar +0x2D0). */
void func_L04_003CFDA8(u8 *moby, u8 *position) {
    *(u128_t *)(*(u8 **)(moby + 0x68) + 0x2D0) = *(u128_t *)position;
}
/* localdecomp:end func_L04_003CFDA8 */

/* localdecomp:start func_L04_003CFDB8 */
/* Copies the ranger's target-search settings and home position from a source moby, then restarts
   its standing animation. A positive second range replaces the first. */
void func_L04_003CFDB8(u8 *moby, u8 *source) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *settings = *(u8 **)(source + 0x68);
    *(s32 *)(pvars + 0x2E0) = *(s32 *)settings;
    if (*(f32 *)(settings + 4) > 0.0f) {
        *(f32 *)(pvars + 0x2E4) = *(f32 *)(settings + 4);
    }
    *(s32 *)(pvars + 0x2E8) = *(s32 *)(settings + 8);
    if (*(f32 *)(settings + 0xC) > 0.0f) {
        *(f32 *)(pvars + 0x2E4) = *(f32 *)(settings + 0xC);
    }
    *(u128_t *)(pvars + 0x2D0) = *(u128_t *)(source + 0x10);
    func_L04_003CE760(moby, 0, 0, 1);
}
/* localdecomp:end func_L04_003CFDB8 */

/* localdecomp:start func_L04_003CFE28 */
/* Returns 0.75. */
f32 func_L04_003CFE28(void) {
    return 0.75f;
}
/* localdecomp:end func_L04_003CFE28 */
