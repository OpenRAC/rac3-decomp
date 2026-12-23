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

/* Draws an additive glow of texture 0x2C at pos, turned to face the camera with a random roll,
   pulled a quarter of the way toward it and sized by scale. The second argument is not read. */
void func_L01_00305D30(f32 scale, s32 unused, f32 *pos, s32 color) {
    S_35A8A0 quad;
    vu0_v4 to_camera;
    f32 flat_distance;

    func_L01_00305C50(&quad);
    quad.x50 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x64 = 0;
    quad.x78 = func_00389598(0x2C);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    quad.x70 = 0;
    quad.rot[3] = 0.0f;
    quad.rot[2] = func_0038D160(D_L01_001E2880[0x140 / 4] - pos[0], D_L01_001E2880[0x144 / 4] - pos[1]);
    flat_distance = func_0038CF38(pos, &D_L01_001E2880[0x140 / 4]);
    quad.rot[1] = -func_0038D160(flat_distance, D_L01_001E2880[0x148 / 4] - pos[2]);
    quad.rot[0] = func_00382538();
    func_0038D328(quad.r[0], quad.rot);
    vec_sub_ba(&to_camera, &D_L01_001E2880[0x140 / 4], pos);
    func_0038CF68(&to_camera, &to_camera, 0.25f);
    quad.r[3][0] = pos[0] + to_camera.x;
    quad.r[3][1] = pos[1] + to_camera.y;
    quad.r[3][2] = pos[2] + to_camera.z;
    quad.r[3][3] = 1.0f;
    func_0038CE20(quad.m[0], quad.m[0], scale);
    func_0038CE20(quad.m[1], quad.m[1], scale);
    func_0038CE20(quad.m[2], quad.m[2], scale);
    func_0038CE20(quad.m[3], quad.m[3], scale);
    func_003D2DA0(&quad, quad.r[0], 0);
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

/* Returns the weapon-table row for item at its current level. */
static inline struct WeaponRow *weapon_row_00305F00(s32 item) {
    return D_L01_002C5600 + D_001425C0[item];
}

/* Draws the Lava Gun's stream as three camera-facing ribbons (core, band and glow) through the
   stream points from the nozzle, narrowing toward the end. */
void func_L01_00305F00(u8 *gun, f32 scale) {
    Trail_00305F00 *pvars = *(Trail_00305F00 **)(gun + 0x68);
    Ribbon_00305F00 core, band, glow;
    vu0_v4 frame[4];
    vu0_v4 half_width, glow_half_width, point, next_point;
    vu0_v4 *points;
    f32 w;
    f32 h;
    s32 idx;
    s32 i;
    s32 older;

    if (pvars->count == 0) {
        return;
    }
    if (weapon_row_00305F00(0x11)->level >= 4) {
        core.x78 = func_00389598(0x45);
    } else {
        core.x78 = func_00389598(10);
    }
    core.x80 = 0xFF9000000260L;
    core.x88 = 0x4000000064L;
    core.x70 = 0;
    core.c[0] = core.c[1] = core.c[2] = core.c[3] = 0x609F9F9F;
    band.x78 = func_00389598(0xE);
    band.x80 = 0xFF9000000260L;
    band.x88 = 0x4000000068L;
    band.x70 = 0;
    band.c[0] = band.c[1] = band.c[2] = band.c[3] = 0x507F7F7F;
    glow.x78 = func_00389598(0x2B);
    glow.x70 = 0;
    glow.x80 = 0xFF9000000260L;
    glow.x88 = 0x5000000068L;
    if (weapon_row_00305F00(0x11)->level >= 4) {
        glow.c[0] = glow.c[1] = glow.c[2] = glow.c[3] = 0x55803010;
    } else {
        glow.c[0] = glow.c[1] = glow.c[2] = glow.c[3] = 0x55103080;
    }
    w = scale * 0.5f;
    *(vu0_q *)&half_width = 0;
    half_width.w = 1.0f;
    h = func_003824E0(w, scale);
    half_width.z = h;
    *(vu0_q *)&glow_half_width = 0;
    glow_half_width.w = 1.0f;
    if (weapon_row_00305F00(0x11)->level >= 4) {
        glow_half_width.z = h * 3.0f;
    } else {
        glow_half_width.z = h * 6.0f;
    }
    func_L01_00305C50((S_35A8A0 *)&core);
    core.uv[0] = pvars->u + 0.0f;
    core.uv[1] = pvars->v + 0.0f;
    core.uv[2] = pvars->u + 0.0f;
    core.uv[3] = pvars->v + 1.0f;
    core.uv[4] = pvars->u + 1.0f;
    core.uv[5] = pvars->v + 0.0f;
    core.uv[6] = pvars->u + 1.0f;
    core.uv[7] = pvars->v + 1.0f;
    band.uv[0] = pvars->u + 0.0f;
    band.uv[1] = 0.0f;
    band.uv[2] = pvars->u + 0.0f;
    band.uv[3] = 1.0f;
    band.uv[4] = pvars->u + 1.0f;
    band.uv[5] = 0.0f;
    band.uv[6] = pvars->u + 1.0f;
    band.uv[7] = 1.0f;
    glow.uv[0] = pvars->u + 0.0f;
    glow.uv[1] = 0.0f;
    glow.uv[2] = pvars->u + 0.0f;
    glow.uv[3] = 1.0f;
    glow.uv[4] = pvars->u + 1.0f;
    glow.uv[5] = 0.0f;
    glow.uv[6] = pvars->u + 1.0f;
    glow.uv[7] = 1.0f;
    points = D_L01_001DC5C4;
    point = pvars->origin;
    idx = pvars->head;
    next_point = points[idx * 4];
    vec_sub_ba(&frame[0], &next_point, &point);
    func_0038CF68(&frame[0], &frame[0], 1.0f);
    vec_sub_ba(&frame[1], &D_L01_001E29C0, &point);
    func_0038CE90(&frame[2], &frame[1], &frame[0]);
    func_0038CF68(&frame[2], &frame[2], 1.0f);
    func_0038CE90(&frame[1], &frame[0], &frame[2]);
    frame[3] = point;
    core.m[0] = half_width;
    func_0038CE20((f32 *)&core.m[1], (f32 *)&core.m[0], -1.0f);
    func_0038D028(&core.m[0], &core.m[0], frame);
    func_0038D028(&core.m[1], &core.m[1], frame);
    band.m[0] = core.m[0];
    band.m[1] = core.m[1];
    glow.m[0] = glow_half_width;
    func_0038CE20((f32 *)&glow.m[1], (f32 *)&glow.m[0], -1.0f);
    func_0038D028(&glow.m[0], &glow.m[0], frame);
    func_0038D028(&glow.m[1], &glow.m[1], frame);
    for (i = 1; i < pvars->count; i++) {
        core.m[2] = half_width;
        scale *= 0.94f;
        func_0038CE20((f32 *)&core.m[3], (f32 *)&core.m[2], -1.0f);
        w *= 0.94f;
        glow.m[2] = glow_half_width;
        func_0038CE20((f32 *)&glow.m[3], (f32 *)&glow.m[2], -1.0f);
        points = D_L01_001DC5C4;
        point = points[idx * 4];
        older = idx - 1;
        if (older < 0) older = 34;
        next_point = points[older * 4];
        vec_sub_ba(&frame[0], &next_point, &point);
        func_0038CF68(&frame[0], &frame[0], 1.0f);
        vec_sub_ba(&frame[1], &D_L01_001E29C0, &point);
        func_0038CE90(&frame[2], &frame[1], &frame[0]);
        func_0038CF68(&frame[2], &frame[2], 1.0f);
        func_0038CE90(&frame[1], &frame[0], &frame[2]);
        frame[3] = point;
        func_0038D028(&core.m[2], &core.m[2], frame);
        func_0038D028(&core.m[3], &core.m[3], frame);
        func_0038D028(&glow.m[2], &glow.m[2], frame);
        func_0038D028(&glow.m[3], &glow.m[3], frame);
        band.m[2] = core.m[2];
        band.m[3] = core.m[3];
        func_003D2DA0((S_35A8A0 *)&core, 0, 0);
        func_003D2DA0((S_35A8A0 *)&band, 0, 0);
        func_003D2DA0((S_35A8A0 *)&glow, 0, 0);
        idx = (idx - 1 >= 0) ? idx - 1 : 34;
        core.m[0] = core.m[2];
        core.m[1] = core.m[3];
        band.m[0] = band.m[2];
        band.m[1] = band.m[3];
        glow.m[0] = glow.m[2];
        glow.m[1] = glow.m[3];
        core.c[0] = core.c[1] = core.c[2];
        band.c[0] = band.c[1] = band.c[2];
        glow.c[0] = glow.c[1] = glow.c[2];
        h = func_003824E0(w, scale);
        half_width.z = h;
        if (weapon_row_00305F00(0x11)->level >= 4) {
            glow_half_width.z = h * 3.0f;
        } else {
            glow_half_width.z = h * 6.0f;
        }
    }
    frame[3] = next_point;
    func_0038D028(&core.m[2], &core.m[2], frame);
    func_0038D028(&core.m[3], &core.m[3], frame);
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

/* Lights a burning pool where the stream hit: takes the first free of 10 pool slots, sets up its
   two flames with random size, position and texture scroll, and stores the surface normal and
   rotation. Does nothing when all are in use; the first argument is not read. */
void func_L01_00306628(s32 gun, f32 *hit_point, s128_00306628 *normal, s128_00306628 *rotation) {
    s32 i;
    s32 j;
    Pool_00306628 *pool;
    f32 *flame;
    s32 flame_offset;
    u8 *base;
    f32 width_scale, height_scale, jitter_x, jitter_y;

    for (i = 0; i < 10; i++) {
        pool = (Pool_00306628 *)(i * sizeof(Pool_00306628) + (u32)D_L01_001DC5C8);
        if (pool->active == 0) {
            base = (u8 *)pool;
            for (j = 0; j < 2; j++) {
                flame_offset = j * 0x90;
                flame = (f32 *)(base + flame_offset);
                func_L01_00305CB8(base + (flame_offset + 0x2A0));
                func_L01_00305CB8(base + (flame_offset + 0x60));
                width_scale = func_003824E0(0.3f, 0.5f);
                flame[0x64 / 4] *= width_scale;
                flame[0x74 / 4] *= width_scale;
                flame[0x84 / 4] *= width_scale;
                flame[0x94 / 4] *= width_scale;
                height_scale = func_003824E0(0.9f, 1.0f);
                flame[0x78 / 4] *= height_scale;
                flame[0x98 / 4] *= height_scale;
                flame[0x74 / 4] *= 0.4f;
                flame[0x94 / 4] *= 0.4f;
                jitter_x = func_003824E0(-0.1f, 0.1f);
                ((f32 *)&pool->flame_pos[j])[0] = hit_point[0] + jitter_x;
                jitter_y = func_003824E0(-0.1f, 0.1f);
                ((f32 *)&pool->flame_pos[j])[1] = hit_point[1] + jitter_y;
                ((f32 *)&pool->flame_pos[j])[2] = hit_point[2];
                ((f32 *)&pool->flame_pos[j])[3] = 1.0f;
                pool->u_speed[j] = func_003824E0(-0.02f, -0.01f);
                pool->u[j] = func_003824E0(-7.99f, 0.0f);
                pool->kind[j] = func_0013D3E0() % 2;
            }
            pool->strength = 0.0f;
            pool->active = 1;
            pool->phase = 0;
            pool->rate = 0.0f;
            pool->q10 = *rotation;
            pool->q0 = *normal;
            return;
        }
    }
}
/* localdecomp:end func_L01_00306628 */
