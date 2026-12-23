#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_wobble_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
/* --- end of declarations from other files --- */

typedef int Q_3C1130 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C1130;
typedef struct { f32 v[3]; } WobbleAxisValues;
typedef struct { u8 p0[0x10]; V_3C1130 f10; u8 p20[0x14]; u16 f34; u8 p36[0x8A]; u8 fC0[0x30]; V_3C1130 fF0; } WobbleInitMoby;
typedef struct {
    V_3C1130 f0; V_3C1130 f10; V_3C1130 f20; u8 p30[0x18];
    f32 f48[3]; f32 f54[3]; f32 f60[3]; f32 f6C[3]; f32 f78[3]; f32 f84[3]; f32 f90[3]; f32 f9C[3];
} MobyWobbleInitState;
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
    WobbleInitMoby *moby = moby_arg;
    MobyWobbleInitState *wobble = wobble_arg;
    V_3C1130 *pivot = (V_3C1130 *)pivot_arg;
    V_3C1130 *base_rot = (V_3C1130 *)rot_arg;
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
    moby->f34 |= 0x100;
    if (pivot != 0) {
        vec_rotate_by_matrix(wobble, pivot, moby->fC0);
        __asm__(
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(wobble->f0) : "m"(wobble->f0), "m"(moby->f10) : "vf1", "vf2");
        *(Q_3C1130 *)&wobble->f10 = *(Q_3C1130 *)pivot;
    } else {
        *(Q_3C1130 *)&wobble->f0 = *(Q_3C1130 *)&moby->f10;
    }
    if (base_rot != 0) {
        *(Q_3C1130 *)&wobble->f20 = *(Q_3C1130 *)base_rot;
    } else {
        *(Q_3C1130 *)&wobble->f20 = *(Q_3C1130 *)&moby->fF0;
    }
    if (bob_amp == 0) bob_amp = l50.v;
    if (bob_rate == 0) bob_rate = l60.v;
    if (impact_gain == 0) impact_gain = l30.v;
    if (max_tilt == 0) max_tilt = l40.v;
    if (stiffness == 0) stiffness = l0.v;
    if (damping == 0) damping = l10.v;
    if (load_gain == 0) load_gain = l20.v;
    for (i = 0; i < 3; i++) {
        wobble->f78[i] = impact_gain[i];
        wobble->f48[i] = stiffness[i];
        wobble->f60[i] = max_tilt[i];
        wobble->f54[i] = damping[i];
        wobble->f6C[i] = load_gain[i];
        wobble->f84[i] = rand_angle();
        wobble->f9C[i] = bob_amp[i];
        wobble->f90[i] = bob_rate[i] * 0.017453292f * 0.020000001f;
    }
}
/* localdecomp:end func_003C6A38 */
