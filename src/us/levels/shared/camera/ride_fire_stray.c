#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"


/* localdecomp:start func_L01_003D1598 */
typedef struct {
    /* 0x000 */ u8 pad[0x30];
    /* 0x030 */ f32 time;
    /* 0x034 */ u8 pad34[0x44-0x34];
    /* 0x044 */ s32 timer;
    /* 0x048 */ u8 pad48[0x110-0x48];
    /* 0x110 */ f32 times[4];
    /* 0x120 */ s32 values[4];
} RideStrayShotVars;
/* Like the hero-aimed volley but with its own timer and keys, and no target: fires stray shots
   and sets the delay to the next from the four progress/interval keys. */
void ride_fire_stray_us(void *obj, struct RideFireRecord *arg) {
    extern s32 timer_tick_us(s32 *);
    extern void ride_fire_shot_us(u8 *, u8 *, void *);
    RideStrayShotVars *state = arg;
    s32 i;
    if (state->timer == 0) {
        if (state->time < state->times[0]) return;
        if (state->time > state->times[3]) return;
    } else {
        if (!timer_tick_us(&state->timer)) return;
    }
    ride_fire_shot_us(obj, (u8 *)state, 0);
    for (i = 1; i < 4; i++) {
        if (state->time < state->times[i]) {
            s32 n = (s32)((f32)(state->values[i] - state->values[i-1]) *
                ((state->time - state->times[i-1]) / (state->times[i] - state->times[i-1]))) + state->values[i-1];
            state->timer = (n);
            break;
        }
    }
}
/* localdecomp:end func_L01_003D1598 */
