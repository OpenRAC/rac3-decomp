#include "common.h"
#include "names/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
/* --- end of declarations from other files --- */

extern const WobbleAxisValues wobble_default_stiffness;
extern const WobbleAxisValues wobble_default_damping;
extern const WobbleAxisValues wobble_default_load_gain;
extern const WobbleAxisValues wobble_default_bob_amplitude;
extern const WobbleAxisValues wobble_default_max_tilt;
extern const WobbleAxisValues wobble_default_bob_rate;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_angle(void);
/* localdecomp:start func_003C6A38 */
/* Initializes the state of a moby that bobs and tilts on a spring: pivot, base rotation, and
   per-axis bob amplitude and rate, stiffness, damping, load response, tilt limits and impact
   response. Any null argument takes a default; each axis gets a random bob phase. */
void front_moby_wobble_init(void *moby_arg, void *wobble_arg, s32 pivot_arg, s32 rot_arg, void *amp_arg, void *rate_arg, void *stiffness_arg, void *damping_arg, void *load_gain_arg, void *max_tilt_arg, void *impact_gain_arg) {
    struct Moby *moby = moby_arg;
    MobyWobbleInitState *wobble = wobble_arg;
    vu0_v4 *pivot = (vu0_v4 *)pivot_arg;
    vu0_v4 *base_rot = (vu0_v4 *)rot_arg;
    f32 *bob_amp = amp_arg, *bob_rate = rate_arg, *stiffness = stiffness_arg, *damping = damping_arg, *load_gain = load_gain_arg, *max_tilt = max_tilt_arg, *impact_gain = impact_gain_arg;
    WobbleAxisValues l0, l10, l20, l30, l40, l50, l60;
    s32 i;
    l0 = wobble_default_stiffness;
    l10 = wobble_default_damping;
    l20 = wobble_default_load_gain;
    l30 = wobble_default_bob_amplitude;
    l40 = wobble_default_max_tilt;
    l50 = wobble_default_bob_amplitude;
    l60 = wobble_default_bob_rate;
    moby->mode_flags |= 0x100;
    if (pivot != 0) {
        vec_rotate_by_matrix(wobble, pivot, moby->matrix);
        __asm__(
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(wobble->position) : "m"(wobble->position), "m"(moby->position) : "vf1", "vf2");
        wobble->unk_10 = *pivot;
    } else {
        wobble->position = moby->position;
    }
    if (base_rot != 0) {
        wobble->rotation = *base_rot;
    } else {
        wobble->rotation = moby->rotation;
    }
    if (bob_amp == 0) bob_amp = l50.v;
    if (bob_rate == 0) bob_rate = l60.v;
    if (impact_gain == 0) impact_gain = l30.v;
    if (max_tilt == 0) max_tilt = l40.v;
    if (stiffness == 0) stiffness = l0.v;
    if (damping == 0) damping = l10.v;
    if (load_gain == 0) load_gain = l20.v;
    for (i = 0; i < 3; i++) {
        wobble->unk_78[i] = impact_gain[i];
        wobble->unk_48[i] = stiffness[i];
        wobble->unk_60[i] = max_tilt[i];
        wobble->unk_54[i] = damping[i];
        wobble->unk_6C[i] = load_gain[i];
        wobble->unk_84[i] = rand_angle();
        wobble->unk_9C[i] = bob_amp[i];
        wobble->unk_90[i] = bob_rate[i] * 0.017453292f * 0.020000001f;
    }
}
/* localdecomp:end func_003C6A38 */
