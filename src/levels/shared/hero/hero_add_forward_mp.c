#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[288]; u8 sub[4020 - 288]; f32 f; } S630;

typedef struct { u8 pad0[0xFB0]; f32 f0FB0; u8 pad1[0x2468 - 0xFB4]; f32 f2468; } HeroMoveSpeedView;

typedef struct {
    u8 pad0[0x474];
    s32 mode;
    s32 kind;
    u8 pad1[0x142F - 0x47C];
    u8 alternate;
    u8 pad2[0x1A07 - 0x1430];
    u8 special;
    u8 pad3[0x2468 - 0x1A08];
    f32 speed;
} HeroTurnView;

/* localdecomp:start func_L39_00632888 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void matrix_from_angles(Vec4 *, Vec4 *);
extern void vec4_transform(Vec4 *out, void *a, void *b);

/* Writes in plus a step of length distance along the hero's facing direction to out. */
void hero_add_forward_mp(u8 *ratchet, Vec4 *out, Vec4 *in, f32 distance) {
    Vec4 matrix[4];
    Vec4 step;

    switch (ratchet[0x1A06]) {
    case 0:
        *out = *in;
        out->f[0] += fast_cos(*(f32 *)(*(u8 **)(ratchet + 0x2524) + 0xF8)) * distance;
        out->f[1] += fast_sin(*(f32 *)(*(u8 **)(ratchet + 0x2524) + 0xF8)) * distance;
        break;
    case 1:
    case 2: {
        f32 zero = 0.0f;
        step.f[0] = fast_cos(zero) * distance;
        step.f[1] = fast_sin(zero) * distance;
        step.f[2] = zero;
        matrix_from_angles(matrix, (Vec4 *)(*(u8 **)(ratchet + 0x2524) + 0xF0));
        vec4_transform(&step, &step, matrix);
        __asm__ __volatile__(
            "lqc2 $vf1, 0(%1)\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out), "r"(in), "m"(step) : "memory");
        break;
    }
    }
}
/* localdecomp:end func_L39_00632888 */

/* localdecomp:start func_L39_00632988 */
#include "vu0.h"

extern void matrix_from_angles(Vec4 *, Vec4 *);
extern void vec4_transform(Vec4 *out, void *a, void *b);

typedef struct {
    u8 pad0[0x1A06];
    u8 mode;
    u8 pad1[0x2524 - 0x1A07];
    u8 *ctx;
} HeroUpVectorView;

/* Writes in plus distance along the hero's up axis to out. */
void hero_add_up_mp(HeroUpVectorView *ratchet, Vec4 *out, Vec4 *in, f32 distance) {
    s32 gravity_mode = ratchet->mode;

    if (gravity_mode == 0) {
        out->q = in->q;
        out->f[2] += distance;
        return;
    }
    if (gravity_mode < 0) {
        return;
    }
    if (gravity_mode < 3) {
        Vec4 matrix[4];
        Vec4 step;
        qzero(&step);
        step.f[2] = distance;
        matrix_from_angles(matrix, (Vec4 *)(ratchet->ctx + 240));
        vec4_transform(&step, &step, matrix);
        __asm__ __volatile__(
            "lqc2 $vf1, 0(%1)\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out), "r"(in), "m"(step) : "memory");
    }
}
/* localdecomp:end func_L39_00632988 */
