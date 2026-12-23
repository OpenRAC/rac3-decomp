#include "common.h"

/* localdecomp:start func_L39_00637D38 */
typedef int u128_00637D38 __attribute__((mode(TI)));

extern s32 func_0038CB00(void *);
extern void func_L39_00637E10(void *);

/* Saves the previous move vector and angle, ticks the two strafe timers (+0x3F8, +0x3FA), scales
   the hero's speed by the result for the current strafe side (+0x3E7), turns him towards the
   camera's yaw (func_L39_00637E10) and clears the turn rate and error. The integer divisions
   make the scale 0 while the other side's timer is running. */
void func_L39_00637D38(u8 *hero) {
    s32 side;
    s32 right_timer;
    f32 speed_scale;

    *(u128_00637D38 *)(hero + 0x3D0) = *(u128_00637D38 *)(hero + 0xFC0);
    *(f32 *)(hero + 0x3E8) = *(f32 *)(hero + 0xFD0);
    func_0038CB00(hero + 0x3F8);
    func_0038CB00(hero + 0x3FA);
    side = hero[0x3E7];
    speed_scale = 1.0f;
    if (side == 0) {
        *(s16 *)(hero + 0x3FA) = 3;
        if (*(s16 *)(hero + 0x3F8) != 0) {
            speed_scale = (f32)(side / 3);
        }
    } else if (side == 1) {
        *(s16 *)(hero + 0x3F8) = 3;
        right_timer = *(s16 *)(hero + 0x3FA);
        if (right_timer != 0) {
            speed_scale = (f32)((3 - right_timer) / 3);
        }
    }
    *(f32 *)(hero + 0xFB4) *= speed_scale;
    func_L39_00637E10(hero);
    *(s32 *)(hero + 0xFD8) = 0;
    *(s32 *)(hero + 0xFD4) = 0;
}
/* localdecomp:end func_L39_00637D38 */
