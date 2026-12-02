#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00305D30 */
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    f32 r[4][4];
    f32 rot[4];
} S_35A8A0;
extern void func_L01_00305C50(S_35A8A0 *);
extern long func_00389598(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_00382538(void);
extern void func_0038D328(f32 *, f32 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(f32 *, f32 *, f32);
extern void func_003D2DA0(S_35A8A0 *, f32 *, s32);
extern f32 D_L01_001E2880[];

void func_L01_00305D30(f32 scale, s32 unused, f32 *pos, s32 color) {
    S_35A8A0 s;
    vu0_v4 d;
    f32 dist;

    func_L01_00305C50(&s);
    s.x50 = 0;
    s.x5C = 1.0f;
    s.x60 = 1.0f;
    s.x68 = 1.0f;
    s.x6C = 1.0f;
    s.x54 = 0;
    s.x58 = 0;
    s.x64 = 0;
    s.x78 = func_00389598(0x2C);
    s.x80 = 0xFF9000000260L;
    s.x88 = 0x8000000048L;
    s.c4C = color;
    s.c48 = color;
    s.c44 = color;
    s.c40 = color;
    s.x70 = 0;
    s.rot[3] = 0.0f;
    s.rot[2] = func_0038D160(D_L01_001E2880[0x140 / 4] - pos[0], D_L01_001E2880[0x144 / 4] - pos[1]);
    dist = func_0038CF38(pos, &D_L01_001E2880[0x140 / 4]);
    s.rot[1] = -func_0038D160(dist, D_L01_001E2880[0x148 / 4] - pos[2]);
    s.rot[0] = func_00382538();
    func_0038D328(s.r[0], s.rot);
    vec_sub_ba(&d, &D_L01_001E2880[0x140 / 4], pos);
    func_0038CF68(&d, &d, 0.25f);
    s.r[3][0] = pos[0] + d.x;
    s.r[3][1] = pos[1] + d.y;
    s.r[3][2] = pos[2] + d.z;
    s.r[3][3] = 1.0f;
    func_0038CE20(s.m[0], s.m[0], scale);
    func_0038CE20(s.m[1], s.m[1], scale);
    func_0038CE20(s.m[2], s.m[2], scale);
    func_0038CE20(s.m[3], s.m[3], scale);
    func_003D2DA0(&s, s.r[0], 0);
}
/* localdecomp:end func_L01_00305D30 */

/* localdecomp:start func_L01_00305F00 */
#include "structs/weapon.h"
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} Ribbon_00305F00;
typedef struct {
    vu0_v4 origin;
    u8 pad10[0x44 - 0x10];
    s32 count;
    s32 head;
    u8 pad4C[0x58 - 0x4C];
    f32 u;
    f32 v;
} Trail_00305F00;
extern u8 D_001425C0[];
extern struct WeaponRow D_L01_002C5600[];
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 *D_L01_001DC5C4;
__asm__(".extern D_L01_001DC5C4, 4");
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_003824E0(f32, f32);

static inline struct WeaponRow *weapon_row_00305F00(s32 item) {
    return D_L01_002C5600 + D_001425C0[item];
}

void func_L01_00305F00(u8 *obj, f32 scale) {
    Trail_00305F00 *t = *(Trail_00305F00 **)(obj + 0x68);
    Ribbon_00305F00 s0, s1, s2;
    vu0_v4 mat[4];
    vu0_v4 v1F0, v200, cur, other;
    vu0_v4 *g;
    f32 w;
    f32 h;
    s32 idx;
    s32 i;
    s32 next;

    if (t->count == 0) {
        return;
    }
    if (weapon_row_00305F00(0x11)->level >= 4) {
        s0.x78 = func_00389598(0x45);
    } else {
        s0.x78 = func_00389598(10);
    }
    s0.x80 = 0xFF9000000260L;
    s0.x88 = 0x4000000064L;
    s0.x70 = 0;
    s0.c[0] = s0.c[1] = s0.c[2] = s0.c[3] = 0x609F9F9F;
    s1.x78 = func_00389598(0xE);
    s1.x80 = 0xFF9000000260L;
    s1.x88 = 0x4000000068L;
    s1.x70 = 0;
    s1.c[0] = s1.c[1] = s1.c[2] = s1.c[3] = 0x507F7F7F;
    s2.x78 = func_00389598(0x2B);
    s2.x70 = 0;
    s2.x80 = 0xFF9000000260L;
    s2.x88 = 0x5000000068L;
    if (weapon_row_00305F00(0x11)->level >= 4) {
        s2.c[0] = s2.c[1] = s2.c[2] = s2.c[3] = 0x55803010;
    } else {
        s2.c[0] = s2.c[1] = s2.c[2] = s2.c[3] = 0x55103080;
    }
    w = scale * 0.5f;
    *(vu0_q *)&v1F0 = 0;
    v1F0.w = 1.0f;
    h = func_003824E0(w, scale);
    v1F0.z = h;
    *(vu0_q *)&v200 = 0;
    v200.w = 1.0f;
    if (weapon_row_00305F00(0x11)->level >= 4) {
        v200.z = h * 3.0f;
    } else {
        v200.z = h * 6.0f;
    }
    func_L01_00305C50((S_35A8A0 *)&s0);
    s0.uv[0] = t->u + 0.0f;
    s0.uv[1] = t->v + 0.0f;
    s0.uv[2] = t->u + 0.0f;
    s0.uv[3] = t->v + 1.0f;
    s0.uv[4] = t->u + 1.0f;
    s0.uv[5] = t->v + 0.0f;
    s0.uv[6] = t->u + 1.0f;
    s0.uv[7] = t->v + 1.0f;
    s1.uv[0] = t->u + 0.0f;
    s1.uv[1] = 0.0f;
    s1.uv[2] = t->u + 0.0f;
    s1.uv[3] = 1.0f;
    s1.uv[4] = t->u + 1.0f;
    s1.uv[5] = 0.0f;
    s1.uv[6] = t->u + 1.0f;
    s1.uv[7] = 1.0f;
    s2.uv[0] = t->u + 0.0f;
    s2.uv[1] = 0.0f;
    s2.uv[2] = t->u + 0.0f;
    s2.uv[3] = 1.0f;
    s2.uv[4] = t->u + 1.0f;
    s2.uv[5] = 0.0f;
    s2.uv[6] = t->u + 1.0f;
    s2.uv[7] = 1.0f;
    g = D_L01_001DC5C4;
    cur = t->origin;
    idx = t->head;
    other = g[idx * 4];
    vec_sub_ba(&mat[0], &other, &cur);
    func_0038CF68(&mat[0], &mat[0], 1.0f);
    vec_sub_ba(&mat[1], &D_L01_001E29C0, &cur);
    func_0038CE90(&mat[2], &mat[1], &mat[0]);
    func_0038CF68(&mat[2], &mat[2], 1.0f);
    func_0038CE90(&mat[1], &mat[0], &mat[2]);
    mat[3] = cur;
    s0.m[0] = v1F0;
    func_0038CE20((f32 *)&s0.m[1], (f32 *)&s0.m[0], -1.0f);
    func_0038D028(&s0.m[0], &s0.m[0], mat);
    func_0038D028(&s0.m[1], &s0.m[1], mat);
    s1.m[0] = s0.m[0];
    s1.m[1] = s0.m[1];
    s2.m[0] = v200;
    func_0038CE20((f32 *)&s2.m[1], (f32 *)&s2.m[0], -1.0f);
    func_0038D028(&s2.m[0], &s2.m[0], mat);
    func_0038D028(&s2.m[1], &s2.m[1], mat);
    for (i = 1; i < t->count; i++) {
        s0.m[2] = v1F0;
        scale *= 0.94f;
        func_0038CE20((f32 *)&s0.m[3], (f32 *)&s0.m[2], -1.0f);
        w *= 0.94f;
        s2.m[2] = v200;
        func_0038CE20((f32 *)&s2.m[3], (f32 *)&s2.m[2], -1.0f);
        g = D_L01_001DC5C4;
        cur = g[idx * 4];
        next = idx - 1;
        if (next < 0) next = 34;
        other = g[next * 4];
        vec_sub_ba(&mat[0], &other, &cur);
        func_0038CF68(&mat[0], &mat[0], 1.0f);
        vec_sub_ba(&mat[1], &D_L01_001E29C0, &cur);
        func_0038CE90(&mat[2], &mat[1], &mat[0]);
        func_0038CF68(&mat[2], &mat[2], 1.0f);
        func_0038CE90(&mat[1], &mat[0], &mat[2]);
        mat[3] = cur;
        func_0038D028(&s0.m[2], &s0.m[2], mat);
        func_0038D028(&s0.m[3], &s0.m[3], mat);
        func_0038D028(&s2.m[2], &s2.m[2], mat);
        func_0038D028(&s2.m[3], &s2.m[3], mat);
        s1.m[2] = s0.m[2];
        s1.m[3] = s0.m[3];
        func_003D2DA0((S_35A8A0 *)&s0, 0, 0);
        func_003D2DA0((S_35A8A0 *)&s1, 0, 0);
        func_003D2DA0((S_35A8A0 *)&s2, 0, 0);
        idx = (idx - 1 >= 0) ? idx - 1 : 34;
        s0.m[0] = s0.m[2];
        s0.m[1] = s0.m[3];
        s1.m[0] = s1.m[2];
        s1.m[1] = s1.m[3];
        s2.m[0] = s2.m[2];
        s2.m[1] = s2.m[3];
        s0.c[0] = s0.c[1] = s0.c[2];
        s1.c[0] = s1.c[1] = s1.c[2];
        s2.c[0] = s2.c[1] = s2.c[2];
        h = func_003824E0(w, scale);
        v1F0.z = h;
        if (weapon_row_00305F00(0x11)->level >= 4) {
            v200.z = h * 3.0f;
        } else {
            v200.z = h * 6.0f;
        }
    }
    mat[3] = other;
    func_0038D028(&s0.m[2], &s0.m[2], mat);
    func_0038D028(&s0.m[3], &s0.m[3], mat);
}
/* localdecomp:end func_L01_00305F00 */

/* localdecomp:start func_L01_00306628 */
typedef int s128_00306628 __attribute__((mode(TI)));
typedef struct {
    s128_00306628 q0;
    s128_00306628 q10;
    s128_00306628 flame_pos[2];
    u8 pad40[0x4E0 - 0x40];
    s32 kind[2];
    u8 pad4E8[0x4F0 - 0x4E8];
    f32 u_speed[4];
    f32 u[4];
    f32 strength;
    s32 active;
    s32 phase;
    f32 rate;
    s32 hold;
    u8 pad524[0x530 - 0x524];
} Pool_00306628;

__asm__(".extern D_L01_001DC5C8, 4");
extern Pool_00306628 *D_L01_001DC5C8;
extern void func_L01_00305CB8(void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_0013D3E0(void);

void func_L01_00306628(s32 unused, f32 *pos, s128_00306628 *a, s128_00306628 *b) {
    s32 i;
    s32 j;
    Pool_00306628 *pool;
    f32 *e;
    s32 o;
    u8 *base;
    f32 r, r2, r3, r4;

    for (i = 0; i < 10; i++) {
        pool = (Pool_00306628 *)(i * sizeof(Pool_00306628) + (u32)D_L01_001DC5C8);
        if (pool->active == 0) {
            base = (u8 *)pool;
            for (j = 0; j < 2; j++) {
                o = j * 0x90;
                e = (f32 *)(base + o);
                func_L01_00305CB8(base + (o + 0x2A0));
                func_L01_00305CB8(base + (o + 0x60));
                r = func_003824E0(0.3f, 0.5f);
                e[0x64 / 4] *= r;
                e[0x74 / 4] *= r;
                e[0x84 / 4] *= r;
                e[0x94 / 4] *= r;
                r2 = func_003824E0(0.9f, 1.0f);
                e[0x78 / 4] *= r2;
                e[0x98 / 4] *= r2;
                e[0x74 / 4] *= 0.4f;
                e[0x94 / 4] *= 0.4f;
                r3 = func_003824E0(-0.1f, 0.1f);
                ((f32 *)&pool->flame_pos[j])[0] = pos[0] + r3;
                r4 = func_003824E0(-0.1f, 0.1f);
                ((f32 *)&pool->flame_pos[j])[1] = pos[1] + r4;
                ((f32 *)&pool->flame_pos[j])[2] = pos[2];
                ((f32 *)&pool->flame_pos[j])[3] = 1.0f;
                pool->u_speed[j] = func_003824E0(-0.02f, -0.01f);
                pool->u[j] = func_003824E0(-7.99f, 0.0f);
                pool->kind[j] = func_0013D3E0() % 2;
            }
            pool->strength = 0.0f;
            pool->active = 1;
            pool->phase = 0;
            pool->rate = 0.0f;
            pool->q10 = *b;
            pool->q0 = *a;
            return;
        }
    }
}
/* localdecomp:end func_L01_00306628 */
