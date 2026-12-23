#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C6680(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
/* --- end of declarations from other files --- */

typedef int Q_3C1130 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C1130;
typedef struct { f32 v[3]; } F3_3C1130;
typedef struct { u8 p0[0x10]; V_3C1130 f10; u8 p20[0x14]; u16 f34; u8 p36[0x8A]; u8 fC0[0x30]; V_3C1130 fF0; } O_3C1130;
typedef struct {
    V_3C1130 f0; V_3C1130 f10; V_3C1130 f20; u8 p30[0x18];
    f32 f48[3]; f32 f54[3]; f32 f60[3]; f32 f6C[3]; f32 f78[3]; f32 f84[3]; f32 f90[3]; f32 f9C[3];
} C_3C1130;
extern const F3_3C1130 D_001D91F0;
extern const F3_3C1130 D_001D9200;
extern const F3_3C1130 D_001D9210;
extern const F3_3C1130 D_001D9220;
extern const F3_3C1130 D_001D9230;
extern const F3_3C1130 D_001D9240;
extern void func_0038D000(void *, void *, void *);
extern f32 func_00382538(void);
/* localdecomp:start func_003C6680 */
/* Initializes the state of a swaying moby: the pivot (given in the moby's space), the rest
   angles and per-axis spring, damping, push, limit and wobble values, with defaults for any that
   are null. Wobble rates are given in degrees per second. */
void func_003C6680(void *o_, void *c_, s32 pos_, s32 dir_, void *amp_, void *rate_, void *k48_, void *k54_, void *k6C_, void *k60_, void *k78_) {
    O_3C1130 *moby = o_;
    C_3C1130 *sway = c_;
    V_3C1130 *pivot = (V_3C1130 *)pos_;
    V_3C1130 *angles = (V_3C1130 *)dir_;
    f32 *wobble_amp = amp_, *wobble_rate = rate_, *stiffness = k48_, *damping = k54_, *push_gain = k6C_, *limits = k60_, *kick_scale = k78_;
    F3_3C1130 default_stiffness, default_damping, default_push_gain, default_kick_scale, default_limits, default_wobble_amp, default_wobble_rate;
    s32 i;
    default_stiffness = D_001D91F0;
    default_damping = D_001D9200;
    default_push_gain = D_001D9210;
    default_kick_scale = D_001D9220;
    default_limits = D_001D9230;
    default_wobble_amp = D_001D9220;
    default_wobble_rate = D_001D9240;
    moby->f34 |= 0x100;
    if (pivot != 0) {
        func_0038D000(sway, pivot, moby->fC0);
        __asm__(
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(sway->f0) : "m"(sway->f0), "m"(moby->f10) : "vf1", "vf2");
        *(Q_3C1130 *)&sway->f10 = *(Q_3C1130 *)pivot;
    } else {
        *(Q_3C1130 *)&sway->f0 = *(Q_3C1130 *)&moby->f10;
    }
    if (angles != 0) {
        *(Q_3C1130 *)&sway->f20 = *(Q_3C1130 *)angles;
    } else {
        *(Q_3C1130 *)&sway->f20 = *(Q_3C1130 *)&moby->fF0;
    }
    if (wobble_amp == 0) wobble_amp = default_wobble_amp.v;
    if (wobble_rate == 0) wobble_rate = default_wobble_rate.v;
    if (kick_scale == 0) kick_scale = default_kick_scale.v;
    if (limits == 0) limits = default_limits.v;
    if (stiffness == 0) stiffness = default_stiffness.v;
    if (damping == 0) damping = default_damping.v;
    if (push_gain == 0) push_gain = default_push_gain.v;
    for (i = 0; i < 3; i++) {
        sway->f78[i] = kick_scale[i];
        sway->f48[i] = stiffness[i];
        sway->f60[i] = limits[i];
        sway->f54[i] = damping[i];
        sway->f6C[i] = push_gain[i];
        sway->f84[i] = func_00382538();
        sway->f9C[i] = wobble_amp[i];
        sway->f90[i] = wobble_rate[i] * 0.017453292f * 0.020000001f;
    }
}
/* localdecomp:end func_003C6680 */
