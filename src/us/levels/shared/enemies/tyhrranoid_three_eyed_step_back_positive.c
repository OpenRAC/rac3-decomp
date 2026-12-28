#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_step_back_positive` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 0.0004 -> 0.000277778; 0.02 -> 0.0166667; 0.0100531 -> 0.00698132; 0.251327 -> 0.20944;
 * 4 -> 5.
 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 tyhrranoid_three_eyed_target_behind_post(struct Moby *, struct TyhrranoidThreeEyedStepBackVars *);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);
extern f32 tyhrranoid_three_eyed_lean_back_speed_us;
extern f32 tyhrranoid_three_eyed_lean_back_accel_us;

/* localdecomp:start func_L04_00364ED8 */
__asm__(".extern D_L04_001DD718, 4");
__asm__(".extern D_L04_001DD71C, 4");

/* Per-frame walker state like `tyhrranoid_three_eyed_step_back_negative_us` with the animation order swapped and an extra call
 * (`walker_turn_towards`) mid-animation. On animation end moves to state 0xD or 0x12 and returns 2,
 * else 0. */
s32 tyhrranoid_three_eyed_step_back_positive_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedStepBackVars *pv = a0->pvar;
    f32 d;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, tyhrranoid_three_eyed_lean_back_accel_us * 0.000277777785f, tyhrranoid_three_eyed_lean_back_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        pv->unk_A4 = 0.0f;
        if (a0->cur_seq != 0xA) {
            moby_anim_blend_us(a0, 0xA, 0, 5);
        }
        if ((a0->mode_flags & 0x8000) && a0->cur_seq != 0xE) {
            moby_anim_blend_us(a0, 0xE, 0, 5);
        }
    }
    d = moby_anim_frame_number(a0);
    if (12.0f < d && d < 19.0f) {
        walker_step_with_params(a0, &pv->target, 0x10, fast_atan2_us(pv->target - a0->position.x, pv->unk_324 - a0->position.y), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(a0, pv->yaw);
    }
    if (a0->anim_flags & 2) {
        pv->unk_A4 = 0.5f;
        if (0.5f < pv->unk_13C || tyhrranoid_three_eyed_target_behind_post(a0, pv) == 0) {
            moby_set_state(a0, 0xD, -1);
        } else {
            moby_set_state(a0, 0x12, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364ED8 */
