#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E3938 (src/levels/shared/L01_003E3930.c). */
#include "common.h"
typedef int u128_t __attribute__((mode(TI)));


/* localdecomp:start func_L01_003E1B68 */
#include "vu0.h"
typedef struct { vu0_v4 velocity, anchor; s32 timer; u8 pad24[8]; s32 x2C; u8 *owner; } StickingBeaconVars;
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 position; vu0_v4 spare; vu0_v4 normal; } StickingBeaconCollResult;
typedef struct { u8 pad[0xD4]; u8 *pD4; } StickingBeaconTextureView;
extern StickingBeaconCollResult coll_result_us[1];
extern StickingBeaconTextureView particle_type_textures_us[1];
typedef struct { u8 pad[0x25C0]; u8 *hero; } StickingBeaconHeroRef;
extern StickingBeaconHeroRef hero_us;
__asm__(".extern D_001A4BE0, 16");
extern f32 sticking_beacon_spin_degrees_us;
extern u32 D_L01_001DF68C, D_L01_001DF690;
__asm__(".extern D_L01_001DF688, 4");
__asm__(".extern D_L01_001DF68C, 4");
__asm__(".extern D_L01_001DF690, 4");
void moby_sticking_beacon_update_us(u8 *m) {
    extern s32 func_00388398(void *);
    extern void func_003BE418(void *, s32, s32);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern f32 func_00389380(f32, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 func_003D00C0(void);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern f32 func_0037E2A8(void);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern void particle_spawn_falling_us(void *, void *, s32, s32);
    extern void func_L01_0034FBD8(void);
    extern void func_003886E8(void *, void *, f32);
    extern void func_00388830(f32 *, f32 *, f32);
    extern void func_00388758(f32 *, f32 *, f32 *);
    extern void func_003BF360(void *, void *);
    extern f32 rand_range_signed(f32, f32);
    extern void func_003BDA38(void *, s32, void *);
    extern void func_003886C0(void *, void *, void *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_003BE4F0(void *, s32, s32, s32);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void moby_sticking_beacon_draw_beam(u8 *);
    vu0_v4 temp, vector, a, b, c, normal;
    StickingBeaconVars *v = *(StickingBeaconVars **)(m + 0x68);
    u8 *hero, *p;
    s32 state, i, j, life, angleStep, joint, next, size;
    f32 angle, speed;
    if (m[0x20] == 0) {
        if (func_00388398(&v->timer)) {
            func_L01_0034FBD8();
            return;
        }
        func_003BE418(m, 0, 0);
        *(u128_t *)&temp = *(u128_t *)(m + 0x10);
        projectile_curve_update(v->x2C, v, 0);
        projectile_gravity(m + 0x10, v, 0.00305555575f);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(m + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(v)));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(m + 0x10)) : "j"(qa));
        }
        *(f32 *)(m + 0xF8) = func_00389380(*(f32 *)(m + 0xF8), sticking_beacon_spin_degrees_us * 0.017453292f);
        *(s32 *)(hero_us.hero + 0x98) = 0;

        if (coll_sphere_push(m + 0x10, 0, m, 0.2f)) {
            u8 *h = hero_us.hero;
            *(s32 *)(h + 0x98) = *(s32 *)(*(u8 **)(h + 0x24) + 0x10);
            state = func_003D00C0();
            if (((u32)state < 2 || state == 11) && v->velocity.z < 0.0f) {
                qzero(&v->velocity);
                v->velocity.z = -0.0250000022f;
                vector.x = *(f32 *)(m + 0x10);
                vector.y = *(f32 *)(m + 0x14);
                vector.z = coll_result_us[0].position.z;
                {
                    u8 *q = fx_ring_spawn_level(&vector, 3, 2.0f, 1.025f);
                    if (q != 0) q[0x23] = 0x70;
                }
                for (i = 0; i < 16; i++) {
                    angle = func_0037E2A8();
                    speed = func_0037E250(0.0f, 0.0500000045f);
                    a.x = func_00388960(angle) * speed;
                    a.y = func_00388978(angle) * speed;
                    a.z = func_0037E250(0.0500000045f, 0.108333342f);
                    life = func_0037E208(90, 120);
                    particle_spawn_falling_us(&vector, &a, func_0037E1D8(2), life);
                }
                func_L01_0034FBD8();
                return;
            }
            if (coll_result_us[0].hit != 0) {
                v->owner = coll_result_us[0].hit;
                *(u128_t *)&v->anchor = *(u128_t *)(v->owner + 0x10);
            }
            {
            f32 *pn = (f32 *)&normal;
            f32 *pb = (f32 *)&b;
            *(u128_t *)(m + 0x10) = *(u128_t *)&coll_result_us[0].position;
            func_003886E8(pn, (f32 *)&coll_result_us[0].normal, 0.0009765625f);
            func_00388830(pn, pn, 1.0f);
            func_00388758((f32 *)&c, (f32 *)(m + 0xC0), pn);
            func_00388830((f32 *)&c, (f32 *)&c, 1.0f);
            func_00388758(pb, pn, (f32 *)&c);
            func_003BF360(pb, m + 0xF0);
            }
            m[0x20] = 1;
        }
        hero = hero_us.hero;
        *(s32 *)(hero + 0x98) = *(s32 *)(*(u8 **)(hero + 0x24) + 0x10);
    }
    for (j = 0; j < 1; j++) {
        angleStep = rand_range_signed(2.0f, 5.0f);
        joint = func_0037E208(1, 3);
        next = joint + 1;
        if (joint == 3) next = 1;
        func_003BDA38(m, joint, &a);
        func_003BDA38(m, next, &b);
        func_003886C0(&temp, &a, &b, func_0037E250(0.0f, 1.0f));
        *(u128_t *)&c = *(u128_t *)&temp;
        c.z += 1.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(&vector)) : "m"(*(vu0_v4 *)(&c)), "m"(*(vu0_v4 *)(&temp)) : "vf1", "vf2");
        func_00388830((f32 *)&vector, (f32 *)&vector, func_0037E250(1.5f, 2.0f) * 0.0166666675f);
        size = (func_0037E208(10, 15));
        particle_spawn_sprite(&temp, &vector, size, D_L01_001DF68C, angleStep, 0x7F, 0x7F, 46200.0f, 4200.0f, -0.000833333354f, 1);
        angleStep = -(angleStep * 2);
        size = (func_0037E208(10, 15));
        p = particle_spawn_sprite(&temp, &vector, size, D_L01_001DF690, angleStep, 0x30, 0x30, 184800.0f, 8400.0f, -0.000833333354f, 0);
        if (p != 0) p[2] = particle_type_textures_us[0].pD4[0];
    }
    if (m[0x20] == 1) {
        *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * 1.6f;
        if (m[0x43] != 0) func_003BE4F0(m, 0, 0, 10);
        if (m[0x60] & 2) *(s32 *)(m + 0x48) = 0;
        if (v->owner != 0) {
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(&temp)) : "m"(*(vu0_v4 *)(v->owner + 0x10)), "m"(*(vu0_v4 *)(&v->anchor)) : "vf1", "vf2");
            *(u128_t *)&v->anchor = *(u128_t *)(v->owner + 0x10);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(m + 0x10)) : "m"(*(vu0_v4 *)(m + 0x10)), "m"(*(vu0_v4 *)(&temp)) : "vf1", "vf2");
        }
        draw_callback_add(moby_sticking_beacon_draw_beam, m);
    }
}
/* localdecomp:end func_L01_003E1B68 */
