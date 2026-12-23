#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"

/* NTSC-U counter update. The timer and animation steps use the 60 Hz values. */
/* localdecomp:start func_U_00393C50 */
typedef struct {
    s16 f0;
    u8 b2;
    u8 p3[9];
    s32 fC;
} AnimationState;

typedef struct {
    u8 pad0[8];
    s32 limit;
    s32 *value;
    u8 pad10[0x30];
    AnimationState animation;
    u8 pad50[0x1C];
    s32 f6C;
    u8 b70[4];
    s32 current;
    s32 target;
    s32 timer;
} CounterState;

extern s32 hud_anim_frame_boot_us(AnimationState *state);
extern int abs(int);

void hud_counter_update_boot_us(CounterState *state)
{
    u8 *anim = state->b70;
    s32 difference;
    s32 step;

    if (state->value != 0) {
        s32 initial = *state->value;
        if (initial < 0)
            initial = 0;
        state->target = initial;
        if (state->limit < initial)
            state->target = state->limit;
    }
    if (state->current != state->target) {
        state->timer = 180;
        if (state->f6C >= 24) {
            difference = abs(state->current - state->target);
            if (difference != 0) {
                s32 fifth;
                step = (s32)(sqrt_asm((f32)difference / 25.0f) * 5.0f);
                fifth = difference / 5;
                if (fifth > step)
                    step = fifth;
                if (step > 121)
                    step = 121;
                else if (step < 1)
                    step = 1;
                anim[3] += step;
                if (anim[3] >= 3) {
                    u32 accum = anim[3];
                    s32 current = state->current;
                    step = accum >> 1;
                    if (state->target < current)
                        state->current = current - step;
                    else
                        state->current = current + step;
                    anim[3] -= step * 2;
                }
            }
        }
    }
    if (state->timer >= 5) {
        if (anim[0] < 8)
            anim[0]++;
        else if (anim[1] < 8)
            anim[1]++;
    } else {
        if (anim[1] != 0 || anim[0] != 0)
            state->f6C = 1;
        if (anim[1] != 0)
            anim[1]--;
        else if (anim[0] != 0)
            anim[0]--;
    }
    hud_anim_frame_boot_us(&state->animation);
}
/* localdecomp:end func_U_00393C50 */
