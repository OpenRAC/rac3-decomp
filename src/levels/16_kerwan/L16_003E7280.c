#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L16_003E6C48.c, which this file was cut from */
extern void func_L01_004450F0(void *, s32, s32);

/* localdecomp:start func_L16_003E7280 */
extern f32 func_0038CEA8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 D_L16_001DFC40;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 D_L16_001DF4D8;

/* Launches the held energy ball: stores its velocity, drift, speed, target moby and the frame at
   which it starts to fade, and switches it to the flying state. */
void func_L16_003E7280(u8 *ball, u128_t *velocity, u128_t *drift, s32 target_moby) {
    u8 *pvars = *(u8 **)(ball + 0x68);
    *(s32 *)(pvars + 8) = D_L16_001DFC40 + D_L16_001DF4D8;
    *(u128_t *)(pvars + 0x20) = *velocity;
    *(u128_t *)(pvars + 0x30) = *drift;
    *(f32 *)(pvars + 0xC) = func_0038CEA8(velocity);
    *(s32 *)(pvars + 0x10) = target_moby;
    func_L01_004450F0(ball, 1, -1);
}
/* localdecomp:end func_L16_003E7280 */

/* localdecomp:start func_L16_003E7300 */
/* Keeps a held energy ball in the thrower's hands: sets its size, sets its velocity to reach the
   hand point next update and copies the drift. */
void func_L16_003E7300(u8 *ball, u128_t *hand_pos, u128_t *drift, f32 size) {
    u8 *pvars = *(u8 **)(ball + 0x68);
    if (1.0f < size) { *(f32 *)pvars = size; } else { *(f32 *)pvars = size; }
    vec_sub_ab(pvars + 0x20, hand_pos, ball + 0x10);
    *(u128_t *)(pvars + 0x30) = *drift;
}
/* localdecomp:end func_L16_003E7300 */
