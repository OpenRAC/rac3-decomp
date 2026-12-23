#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 D_L31_001DD018;
extern float D_L31_001DD09C;
extern float D_L31_001DD0A0;
extern u8 D_L31_001D66B0[8];
extern void func_L30_0034CB68(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034B688 */
#include "vu0.h"

extern s32 D_L31_001E12B0;
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB48(f32);

/* Returns the wrapped heading from one point to another in the x-z plane, measured with the
   orientation flipped according to the direction of the current path (D_L31_001E12B0). */
f32 func_L31_0034B688(void *from, void *to) {
    vu0_v4 delta;
    f32 z_sign;
    f32 angle_offset;

    z_sign = 1.0f;
    if (D_L31_001E12B0 != 0) {
        z_sign = -1.0f;
    }
    angle_offset = 3.1415927f;
    if (D_L31_001E12B0 != 0) {
        angle_offset = 0.0f;
    }
    vec_sub_ab(&delta, to, from);
    return func_0038DB48(angle_offset + func_0038D160(delta.x, z_sign * delta.z));
}
/* localdecomp:end func_L31_0034B688 */

/* localdecomp:start func_L31_0034B700 */
extern float D_L31_001E12B4;
extern float D_L31_001DD1A8;
extern s32 D_L31_001DD210;
extern float func_0038CF00(void *, void *);
extern void func_L31_0034BB58(void *, void *, float);
__asm__(".extern D_L31_001DD1A8, 4");
__asm__(".extern D_L31_001DD210, 4");
__asm__(".extern D_L31_001E12B4, 16");
/* Finds the path point lying a given distance from a reference point, for placing a body segment
   behind the one before it. It starts from the path fraction base minus distance / path length
   and refines it over a few shrinking steps, writing the fraction to *out_t and the point to
   out. */
void func_L31_0034B700(void *moby, void *out, float *out_t, void *from, float from_t, float distance) {
    float gain;
    s32 i;
    *out_t = from_t - distance / D_L31_001E12B4;
    gain = 1.0f / D_L31_001DD1A8;
    for (i = 0; i < D_L31_001DD210; i++) {
        if (*out_t > 1.0f) {
            *out_t = 1.0f;
        } else if (*out_t < 0.0f) {
            *out_t = 0.0f;
        }
        gain *= D_L31_001DD1A8;
        func_L31_0034BB58(moby, out, *out_t);
        if (i != D_L31_001DD210 - 1) {
            *out_t += gain * ((func_0038CF00(out, from) - distance) / D_L31_001E12B4);
        }
    }
}
/* localdecomp:end func_L31_0034B700 */
