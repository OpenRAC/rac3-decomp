#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_003BE5A0 (src/levels/shared/L01_003BE598.c): 60 Hz constants (1/3600, 0.7/60) */
/* localdecomp:start func_L01_003BCD58 */
typedef int s128_003BCD58 __attribute__((mode(TI)));
typedef union { s128_003BCD58 q; f32 f[4]; } V_003BCD58;
typedef struct {
    u8 pad[0x38];
    f32 f38;
    u8 pad3C[0x180 - 0x3C];
    s128_003BCD58 v180;
    s128_003BCD58 v190;
    s128_003BCD58 v1A0;
    u8 pad1B0[0x1D0 - 0x1B0];
    s32 w1D0;
} P_003BCD58;
typedef struct {
    u8 pad[0x10];
    s128_003BCD58 pos;
    u8 pad20[0x68 - 0x20];
    P_003BCD58 *p68;
} LooseObjectMobyUs;
typedef int u128_t __attribute__((mode(TI)));
extern f32 loose_object_gravity_scale_us;
extern f32 loose_object_fade_frames_us;
__asm__(".extern D_L01_001DEBC0, 4");
__asm__(".extern D_L01_001DEBC4, 4");
extern s32 hero_moby[];
typedef struct { u128_t position, normal; } CollPointNormalUs;
extern CollPointNormalUs coll_resolved_position_us;
extern vu0_v4 coll_hit_point_us_l01;
extern f32 func_00389380(f32, f32);
extern void func_003BFD10(void *, void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, s32, f32);
extern f32 func_00388730(void *, void *);
extern void vec_reflect(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, LooseObjectMobyUs *, s32);
extern f32 func_00388770(void *);
extern s32 func_00388398(void *);
extern s32 moby_state_entered(u8 *);
extern void moby_carry_pose(u8 *, LooseObjectMobyUs *, void *, void *, void *, void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 func_L01_00444F38_003BCD58(s32, s32, f32);
extern void func_003BD360(u8 *);
void loose_object_update_us(u8 *m) {
    V_003BCD58 a, b;
    u8 *p = *(u8 **)(m + 0x68);
    f32 *velocity;
    u8 *pos;
    u8 *ground_pos;
    u8 *normal;
    f32 fade;
    s32 one = 1;
    u8 *hit;
    LooseObjectMobyUs *object;
    switch (m[0x20]) {
    case 0:
        pos = m + 0x10;
        a.q = *(u128_t *)pos;
        velocity = (f32 *)(p + 0x20);
        *(f32 *)(m + 0xF8) = func_00389380(*(f32 *)(m + 0xF8), *(f32 *)(p + 8));
        vec_add_ab(pos, pos, velocity);
        func_003BFD10(pos, velocity, velocity, loose_object_gravity_scale_us * 0.00027777778f);
        if (coll_sphere_push(pos, 4, hero_moby[0], 0.07f)) {
            *(u128_t *)pos = coll_resolved_position_us.position;
            normal = (u8 *)&coll_resolved_position_us.normal;
            if (func_00388730(velocity, normal) < 0.0f) {
                vec_reflect(velocity, velocity, normal);
                func_003886E8(velocity, velocity, 0.15f);
            }
            goto speed_check;
        } else if (func_003CE740(&a, pos, 2, 0, 0)) {
            *(u128_t *)pos = *(u128_t *)&coll_hit_point_us_l01;
            vec_reflect(velocity, velocity, (u8 *)&coll_hit_point_us_l01 + 0x20);
            func_003886E8(velocity, velocity, 0.15f);
speed_check:
            if (func_00388770(velocity) < 0.011666667f) {
                m[0x20] = one;
                break;
            }
        }
        if (func_00388398(p) || *(f32 *)(m + 0x10) < 2.0f || *(f32 *)(m + 0x10) > 1021.0f ||
            *(f32 *)(m + 0x14) < 2.0f || *(f32 *)(m + 0x14) > 1021.0f ||
            *(f32 *)(m + 0x18) < 2.0f) goto destroy;
        if (!(*(f32 *)(m + 0x18) > 1021.0f)) break;
        goto destroy;
    case 1:
        if (moby_state_entered(m)) {
            a.q = *(u128_t *)(m + 0x10);
            a.f[2] += 1.0f;
            b.q = a.q;
            b.f[2] = 0.0f;
            if (func_003CE740(&a, &b, 0, (LooseObjectMobyUs *)m, 0)) *(f32 *)(m + 0x18) = coll_hit_point_us_l01.z + 0.057f;
        } else {
            ground_pos = m + 0x10;
            a.q = *(u128_t *)ground_pos;
            a.f[2] += 1.0f;
            b.q = a.q;
            b.f[2] = 0.0f;
            if (func_003CE740(&a, &b, 0, (LooseObjectMobyUs *)m, 0)) {
                /* The collision record starts 0x20 bytes before its position vector. */
                hit = (u8 *)&coll_hit_point_us_l01 - 0x20;
                object = *(LooseObjectMobyUs **)(hit + 0x18);
                if (object != 0) moby_carry_pose(m, object, ground_pos, m + 0xF0, ground_pos, m + 0xF0);
                else *(f32 *)(m + 0x18) = *(f32 *)(hit + 0x28) + 0.057f;
            }
        }
        if (m[0x95] == 1) moby_set_state(m, 2, -1);
        break;
    case 2:
        if (moby_state_entered(m)) *(u16 *)(m + 0x34) |= 0x2800;
        ground_pos = m + 0x10;
        a.q = *(u128_t *)ground_pos;
        a.f[2] += 1.0f;
        b.q = a.q;
        b.f[2] = 0.0f;
        if (func_003CE740(&a, &b, 0, (LooseObjectMobyUs *)m, 0)) {
            hit = (u8 *)&coll_hit_point_us_l01 - 0x20;
            object = *(LooseObjectMobyUs **)(hit + 0x18);
            if (object != 0) moby_carry_pose(m, object, ground_pos, m + 0xF0, ground_pos, m + 0xF0);
            else *(f32 *)(m + 0x18) = *(f32 *)(hit + 0x28) + 0.057f;
        }
        fade = (f32)*(u16 *)(m + 0x96) / loose_object_fade_frames_us;
        fade = 1.0f < fade ? 1.0f : fade;
        m[0x23] = func_L01_00444F38_003BCD58(128, 0, fade);
        if (m[0x23] < 2) {
destroy:
            func_003BD360(m);
            return;
        }
        break;
    }
    (*(u16 *)(m + 0x96))++;
}
/* localdecomp:end func_L01_003BCD58 */
