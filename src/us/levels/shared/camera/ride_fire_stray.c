#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D2F58 (src/levels/shared/L01_003D0D48.c). */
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
typedef struct { u8 pad[0x30]; f32 time; u8 pad34[0x44-0x34]; s32 timer; u8 pad48[0x110-0x48]; f32 times[4]; s32 values[4]; } RideStrayShotVars;
void ride_fire_stray(void *obj, void *arg) {
    extern s32 func_00388398(s32 *);
    extern void ride_fire_shot(u8 *, u8 *, void *);
    RideStrayShotVars *state = arg;
    s32 i;
    if (state->timer == 0) {
        if (state->time < state->times[0]) return;
        if (state->time > state->times[3]) return;
    } else {
        if (!func_00388398(&state->timer)) return;
    }
    ride_fire_shot(obj, (u8 *)state, 0);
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
