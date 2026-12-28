#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00630918 */
typedef struct {
    u8 reserved0[0xFB0];
    f32 elapsed;
    u8 reservedFB4[0x2468 - 0xFB4];
    f32 speed;
} State;

extern void hero_stick_move_mp(State *, s32, f32);

/* Calls `hero_stick_move_mp` with 1.0, then if the state's elapsed time is above 0 resets it from a
 * global tick value times 1/60 times the state's speed. */
void hero_stick_move_scaled_mp_us(State *state) {
    hero_stick_move_mp(state, 0, 1.0f);
    if (0.0f < state->elapsed) {
        state->elapsed = *(f32 *)BY_VERSION(0x00246190, 0x0024C5D0, 0x0028C910) * NTSC_FRAME_TIME * state->speed;
    }
}
/* localdecomp:end func_L39_00630918 */
