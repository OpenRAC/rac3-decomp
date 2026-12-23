#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"

/* localdecomp:start func_L01_003F55D0 */
typedef struct {
    u8 pad[0xD4];
    f32 fD4;
    f32 fD8;
    f32 fDC;
    s32 iE0;
    u8 pad2[0x460 - 0xE4];
} T_1120;
extern T_1120 camera_view_blocks[];

/* If the player's camera has no timed effect running (+0x13C is zero), starts one: stores a1 at
   +0x140 and the rates 1 / first_duration and 1 / second_duration at +0x134 and +0x138 (probably
   the reciprocals of durations in frames). */
void func_L01_003F55D0(s32 player, s32 a1, f32 first_duration, f32 second_duration) {
    T_1120 *effect = &camera_view_blocks[player];
    if (effect->fDC == 0.0f) {
        effect->iE0 = a1;
        effect->fDC = 1.0f;
        effect->fD4 = 1.0f / first_duration;
        effect->fD8 = 1.0f / second_duration;
    }
}
/* localdecomp:end func_L01_003F55D0 */
