#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    Vec4 v;
    u8 *o;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} S34BD48;

/* localdecomp:start func_L30_0034CB68 */
extern void func_L30_0034CC28(S34BD48 *s, u8 *o, Vec4 *pos, s32 a3, s32 a4, f32 f);
extern void func_003C2F58(u8 *a0, s32 a1, u128_t *a2);
extern s32 func_003D4D00(u128_t *a0, s32 a1, u8 *a2, s32 a3, f32 f12);
extern void func_L30_004E70A8(u8 *a0, u128_t *a1, u8 *a2, s32 a3);
/* Builds a damage record for the attacker and applies ball damage at the given joint, or at the
   given position (the moby's own when none), then reports any hits. */
void func_L30_0034CB68(u8 *attacker, s32 push, s32 kind_flag, s32 joint, u128_t *position, s32 kind, f32 damage, f32 radius) {
    u128_t record[3];
    u128_t center;
    s32 hit_count;
    ((void (*)(u128_t *attacker, u8 *push, s32 kind_flag, s32 joint, s32 position, f32 damage))func_L30_0034CC28)(record, attacker, push, kind_flag, kind, damage);
    if (joint < 0) {
        if (position != 0) {
            center = *position;
        } else {
            center = *(u128_t *)(attacker + 16);
        }
    } else {
        func_003C2F58(attacker, joint, &center);
    }
    hit_count = func_003D4D00(&center, 0, attacker, 0, radius);
    if (hit_count != 0) {
        func_L30_004E70A8(attacker, record, attacker + 16, hit_count);
    }
}
/* localdecomp:end func_L30_0034CB68 */

/* localdecomp:start func_L30_0034CC28 */


extern void func_0038CF68(S34BD48 *, S34BD48 *, f32);

/* Fills a damage record: attacker, hit flags chosen by the two kind arguments, amount,
   normalized push direction and the attacker's class. */
void func_L30_0034CC28(S34BD48 *record, u8 *attacker, Vec4 *push, s32 kind, s32 kind_flag, f32 amount) {
    record->o = attacker;
    if (kind != 0) {
        record->flags = 0x1000001;
        if (kind_flag != 0) {
            record->flags = 0x1020001;
        }
    } else {
        record->flags = 0x1010000;
    }
    record->f1C = amount;
    record->i20 = 1;
    record->v.q = push->q;
    func_0038CF68(record, record, 1.0f);
    record->v.f[3] = 5627.9248046875f;
    record->b18 = 3;
    record->b19 = 2;
    record->h1A = *(u16 *)(attacker + 170);
}
/* localdecomp:end func_L30_0034CC28 */

/* localdecomp:start func_L30_0034CCD0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0034CCD0;

extern void func_0038D000(void *, void *, void *);

/* Gives the x and z limits of a cuboid from its two opposite corners transformed by its matrix
   and position. Any output pointer may be 0. */
void func_L30_0034CCD0(u8 *cuboid, f32 *x_min, f32 *x_max, f32 *z_min, f32 *z_max) {
    V_0034CCD0 hi, lo, pos;

    if (cuboid != 0) {
        hi.x = 1.0f;
        hi.y = 1.0f;
        hi.z = 1.0f;
        lo.x = -1.0f;
        lo.y = -1.0f;
        lo.z = -1.0f;
        func_0038D000(&hi, &hi, cuboid);
        func_0038D000(&lo, &lo, cuboid);
        __asm__ __volatile__(
            "lqc2 $vf1, %3\n"
            "lqc2 $vf2, %1\n"
            "sqc2 $vf1, %2\n"
            "vadd.xyz $vf2, $vf2, $vf1\n"
            "sqc2 $vf2, %1\n"
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(hi), "+m"(lo), "=m"(pos)
            : "m"(*(V_0034CCD0 *)(cuboid + 0x30)));
        if (x_min != 0) {
            *x_min = lo.x;
        }
        if (x_max != 0) {
            *x_max = hi.x;
        }
        if (z_min != 0) {
            *z_min = lo.z;
        }
        if (z_max != 0) {
            *z_max = hi.z;
        }
    }
}
/* localdecomp:end func_L30_0034CCD0 */

/* localdecomp:start func_L30_0034CDC0 */
typedef struct {
    u8 pad0[0x140];
    f32 x;
    f32 y;
    f32 z;
} S_0034CDC0;

extern S_0034CDC0 D_L30_001E2100;
extern f32 D_001A4C64 __attribute__((section(".data")));
extern f32 D_L30_001E6EB0 __attribute__((section(".data")));
extern f32 D_L30_001E6EB4 __attribute__((section(".data")));

/* Gives the left, right, bottom and top edges of the vid-comic camera's view at the hero's
   depth, scaled by s. Any output pointer may be 0. */
void func_L30_0034CDC0(f32 scale, f32 *left, f32 *right, f32 *bottom, f32 *top) {
    f32 depth = D_001A4C64 - D_L30_001E2100.y;

    if (left != 0) {
        *left = D_L30_001E2100.x - scale * D_L30_001E6EB0 * depth;
    }
    if (right != 0) {
        *right = D_L30_001E2100.x + scale * D_L30_001E6EB0 * depth;
    }
    if (bottom != 0) {
        *bottom = D_L30_001E2100.z - scale * D_L30_001E6EB4 * depth;
    }
    if (top != 0) {
        *top = D_L30_001E2100.z + scale * D_L30_001E6EB4 * depth;
    }
}
/* localdecomp:end func_L30_0034CDC0 */
