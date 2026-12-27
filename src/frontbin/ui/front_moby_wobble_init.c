#include "common.h"
#include "names/frontbin.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
/* --- end of declarations from other files --- */

extern const WobbleAxisValues moby_wobble_default_stiffness;
extern const WobbleAxisValues moby_wobble_default_damping;
extern const WobbleAxisValues moby_wobble_default_push_gain;
extern const WobbleAxisValues moby_wobble_default_kick_scale;
extern const WobbleAxisValues moby_wobble_default_limits;
extern const WobbleAxisValues moby_wobble_default_rate;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_angle(void);
/* localdecomp:start func_003C6680 */
/* Initializes the state of a swaying moby: the pivot (given in the moby's space), the rest
   angles and per-axis spring, damping, push, limit and wobble values, with defaults for any that
   are null. Wobble rates are given in degrees per second. */
void front_moby_wobble_init(void *o_, void *c_, s32 pos_, s32 dir_, void *amp_, void *rate_, void *k48_, void *k54_, void *k6C_, void *k60_, void *k78_) {
    struct Moby *moby = o_;
    MobyWobbleInitState *sway = c_;
    vu0_v4 *pivot = (vu0_v4 *)pos_;
    vu0_v4 *angles = (vu0_v4 *)dir_;
    f32 *wobble_amp = amp_, *wobble_rate = rate_, *stiffness = k48_, *damping = k54_, *push_gain = k6C_, *limits = k60_, *kick_scale = k78_;
    WobbleAxisValues default_stiffness, default_damping, default_push_gain, default_kick_scale, default_limits, default_wobble_amp, default_wobble_rate;
    s32 i;
    default_stiffness = moby_wobble_default_stiffness;
    default_damping = moby_wobble_default_damping;
    default_push_gain = moby_wobble_default_push_gain;
    default_kick_scale = moby_wobble_default_kick_scale;
    default_limits = moby_wobble_default_limits;
    default_wobble_amp = moby_wobble_default_kick_scale;
    default_wobble_rate = moby_wobble_default_rate;
    moby->mode_flags |= 0x100;
    if (pivot != 0) {
        vec_rotate_by_matrix(sway, pivot, moby->matrix);
        __asm__(
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(sway->position) : "m"(sway->position), "m"(moby->position) : "vf1", "vf2");
        sway->unk_10 = *pivot;
    } else {
        sway->position = moby->position;
    }
    if (angles != 0) {
        sway->rotation = *angles;
    } else {
        sway->rotation = moby->rotation;
    }
    if (wobble_amp == 0) wobble_amp = default_wobble_amp.v;
    if (wobble_rate == 0) wobble_rate = default_wobble_rate.v;
    if (kick_scale == 0) kick_scale = default_kick_scale.v;
    if (limits == 0) limits = default_limits.v;
    if (stiffness == 0) stiffness = default_stiffness.v;
    if (damping == 0) damping = default_damping.v;
    if (push_gain == 0) push_gain = default_push_gain.v;
    for (i = 0; i < 3; i++) {
        sway->unk_78[i] = kick_scale[i];
        sway->unk_48[i] = stiffness[i];
        sway->unk_60[i] = limits[i];
        sway->unk_54[i] = damping[i];
        sway->unk_6C[i] = push_gain[i];
        sway->unk_84[i] = rand_angle();
        sway->unk_9C[i] = wobble_amp[i];
        sway->unk_90[i] = wobble_rate[i] * 0.017453292f * 0.020000001f;
    }
}
/* localdecomp:end func_003C6680 */
