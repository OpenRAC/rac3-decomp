#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_003CFC98 */
void moby_set_state(s32, s32, s32);
void galactic_ranger_solo_set_sequence(void *, s32, s32, s32);

/* Orders the ranger into state 13, which waits for its timer before taking off; clears that
   timer and restarts its standing animation. */
void galactic_ranger_solo_order_takeoff(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x2F4) = 0;
    moby_set_state((s32) moby, 0xD, 3);
    galactic_ranger_solo_set_sequence(moby, 1, 0, 1);
    galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
}
/* localdecomp:end func_L04_003CFC98 */

/* localdecomp:start func_L04_003CFCF8 */
s32 rand_int(s32, s32);
f32 rand_range(f32, f32);
f32 angle_add(f32, f32);

/* Sets up a flight: a short random delay, the heading (arg1, jittered by half a degree), the
   starting circle angle (arg1 + arg2), a random radius of 4 to 6 units and the distance along
   the heading (arg3) past which the ranger may leave. */
void galactic_ranger_solo_set_flight(void *moby, f32 heading, f32 circle_offset, f32 leave_distance) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    *(s32 *)(pvars + 0x2F4) = rand_int(1, 6);
    *(f32 *)(pvars + 0x310) = leave_distance;
    *(f32 *)(pvars + 0x314) = angle_add(heading, rand_range(-0.008726646192371845f, 0.008726646192371845f));
    *(f32 *)(pvars + 0x318) = angle_add(heading, circle_offset);
    *(f32 *)(pvars + 0x31C) = rand_range(4.0f, 6.0f);
}
/* localdecomp:end func_L04_003CFCF8 */

/* localdecomp:start func_L04_003CFDA8 */
typedef int u128_t __attribute__((mode(TI)));

/* Sets the ranger's home position (pvar +0x2D0). */
void galactic_ranger_solo_set_home(u8 *moby, u8 *position) {
    *(u128_t *)(*(u8 **)(moby + 0x68) + 0x2D0) = *(u128_t *)position;
}
/* localdecomp:end func_L04_003CFDA8 */

/* localdecomp:start func_L04_003CFDB8 */
/* Copies the ranger's target-search settings and home position from a source moby, then restarts
   its standing animation. A positive second range replaces the first. */
void galactic_ranger_solo_copy_settings(u8 *moby, u8 *source) {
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
    galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
}
/* localdecomp:end func_L04_003CFDB8 */

/* localdecomp:start func_L04_003CFE28 */
/* Returns 0.75. */
f32 func_L04_003CFE28(void) {
    return 0.75f;
}
/* localdecomp:end func_L04_003CFE28 */
