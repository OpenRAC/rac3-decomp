#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"
#include "structs/ui_types.h"

/* NTSC-U counter update. The timer and animation steps use the 60 Hz values. */
/* localdecomp:start func_U_00393C50 */


extern s32 hud_anim_frame_boot_us(AnimationState *state);
extern int abs(int);

/* Updates a number counter: moves the shown number toward the current value in steps that grow
   with the difference (counted in halves), keeps the widget up for 180 frames after a change,
   winds its two opening steps up or down and advances its animation. */
void hud_counter_update_boot_us(CounterState *state)
{
    u8 *anim = state->anim;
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
        if (state->unk_6C >= 24) {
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
            state->unk_6C = 1;
        if (anim[1] != 0)
            anim[1]--;
        else if (anim[0] != 0)
            anim[0]--;
    }
    hud_anim_frame_boot_us(&state->animation);
}
/* localdecomp:end func_U_00393C50 */
