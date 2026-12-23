#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L16_003E6C48.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L16_003E7280 */
extern f32 vec_length(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 frame_counter;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 kerwan_energy_ball_fade_delay;

/* Launches the held energy ball: stores its velocity, drift, speed, target moby and the frame at
   which it starts to fade, and switches it to the flying state. */
void kerwan_energy_ball_launch(u8 *ball, u128_t *velocity, u128_t *drift, s32 target_moby) {
    u8 *pvars = *(u8 **)(ball + 0x68);
    *(s32 *)(pvars + 8) = frame_counter + kerwan_energy_ball_fade_delay;
    *(u128_t *)(pvars + 0x20) = *velocity;
    *(u128_t *)(pvars + 0x30) = *drift;
    *(f32 *)(pvars + 0xC) = vec_length(velocity);
    *(s32 *)(pvars + 0x10) = target_moby;
    moby_set_state(ball, 1, -1);
}
/* localdecomp:end func_L16_003E7280 */

/* localdecomp:start func_L16_003E7300 */
/* Keeps a held energy ball in the thrower's hands: sets its size, sets its velocity to reach the
   hand point next update and copies the drift. */
void kerwan_energy_ball_hold(u8 *ball, u128_t *hand_pos, u128_t *drift, f32 size) {
    u8 *pvars = *(u8 **)(ball + 0x68);
    if (1.0f < size) { *(f32 *)pvars = size; } else { *(f32 *)pvars = size; }
    vec_sub_ab(pvars + 0x20, hand_pos, ball + 0x10);
    *(u128_t *)(pvars + 0x30) = *drift;
}
/* localdecomp:end func_L16_003E7300 */
