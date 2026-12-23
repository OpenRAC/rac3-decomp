#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00473AC8 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"

typedef int s128_00470258 __attribute__((mode(TI)));
typedef struct {
    s128_00470258 v;
    s32 f10;
    s32 f14;
    s16 f18;
    u8 f1A;
} LandingSparkData;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    s128_00470258 f10;
    LandingSparkData sub;
} LandingSparkParticle;

/* localdecomp:start func_L01_00470348 */
typedef int Q_00473AC8 __attribute__((mode(TI)));
extern u8 *hero_moby[];
extern Q_00473AC8 coll_hit_point_us_l01[];
extern s32 level_custom_gravity_us;
extern vu0_v4 D_001A4EC0_00470348;
void particle_update_landing_spark(LandingSparkParticle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 func_003CE740(void *, void *, s32, u8 *, s32);
    extern s32 func_003894A0(s32, s32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E1D8(s32);
    extern f32 rand_range_signed(f32, f32);
    extern void particle_spawn_ripple(void *, f32, f32, s32, s32);
    extern void func_003886E8(void *, void *, f32);
    extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern void func_003BFC18(void *, void *, s32);
    extern s32 func_003883C8(void *);
    extern void func_003C7CE0(u8 *);
    vu0_v4 next, at, velocity;
    LandingSparkData *s;
    u8 *p = (u8 *)particle;
    s32 hit;

    if (particle == 0) return;
    s = &particle->sub;
    vec_copy_unless_flag(&particle->f10, &particle->f10);
    particle->fC += -100.0f;
    vec_add_ba(&next, &particle->f10, &s->v);
    hit = func_003CE740(&particle->f10, &next, 2, hero_moby[0], 0) != 0;
    particle->f4 = func_003894A0(s->f10, s->f14, 1.0f - (f32)particle->fA / (f32)s->f18);
    if (((f32 *)&s->v)[0] != 0.0f || ((f32 *)&s->v)[1] != 0.0f || ((f32 *)&s->v)[2] != 0.0f) {
        if (hit) {
            u8 r, g, b;
            u32 alpha;
            u8 max;
            f32 scale;
            s32 color;
            particle->f10 = coll_hit_point_us_l01[0];
            qzero(&s->v);
            color = particle->f4;
            particle->fC += particle->fC;
            g = color >> 8;
            alpha = (u32)color >> 24;
            b = color >> 16;
            r = p[4];
            if (g < r) {
                max = b < r ? r : b;
            } else {
                max = b < g ? g : b;
            }
            scale = 255.0f / (f32)max;
            s->f10 = (alpha << 24) | ((s32)((f32)(s32)b * scale) << 16) | ((s32)((f32)(s32)g * scale) << 8) |
                     (s32)((f32)(s32)r * scale);
            s->f18 = particle->fA;
            switch (s->f1A) {
            case 0: break;
            case 1: {
                vu0_v4 *pos = &at;
                f32 size;
                at.x = ((f32 *)&particle->f10)[0];
                at.y = ((f32 *)&particle->f10)[1];
                at.z = ((f32 *)&particle->f10)[2] + 0.01f;
                size = func_0037E250(0.01f, 0.15f);
                particle_spawn_ripple(pos, size, 5250.0f, 0, ((func_0037E1D8(6) + 20) << 24) | 0xFF8040);
                break;
            }
            case 2: {
                vu0_v4 *pos = &at;
                vu0_v4 *vel = &velocity;
                s32 i, spin;
                u8 *created;
                f32 speed, size;
                at.x = ((f32 *)&particle->f10)[0];
                at.y = ((f32 *)&particle->f10)[1];
                at.z = ((f32 *)&particle->f10)[2] + 0.02f;
                for (i = 0; i < 5; i++) {
                    speed = func_0037E250(0.1f, 0.2f) * 0.0166666675f;
                    func_003886E8(vel, &D_001A4EC0_00470348, -speed);
                    spin = (s32)rand_range_signed(1.0f, 2.0f);
                    size = func_0037E250(0.15f, 0.25f) * 210000.0f;
                    created = particle_spawn_smoke_us(pos, 0.0f, 1.0f, 1.01f, size, spin, vel, 0x7F202020, 0);
                    if (created) {
                        u8 *extra = created + 0x20;
                        created[3] = 0x44;
                        *(s16 *)(created + 10) = 90;
                        created[9] = 0x44;
                        *(f32 *)(extra + 0x1C) = 5.0f;
                        *(s32 *)(extra + 4) = 3;
                        extra[10] = 48;
                        extra[11] = created[10];
                    }
                }
                break;
            }
            }
        } else {
            particle->f10 = *(Q_00473AC8 *)&next;
            if (level_custom_gravity_us) {
                f32 accel;
                func_003BFC18(&particle->f10, &at, 0);
                accel = ((f32 *)&s->v)[3];
                if (accel != 0.0f) {
                    func_003886E8(&at, &at, -accel);
                    vec_add_ab(&s->v, &s->v, &at);
                } else {
                    func_003886E8(&at, &at, 0.00630000001f);
                    vec_add_ab(&s->v, &s->v, &at);
                }
            } else {
                f32 accel = ((f32 *)&s->v)[3];
                if (accel != 0.0f) {
                    ((f32 *)&s->v)[2] += accel;
                } else {
                    ((f32 *)&s->v)[2] += -0.00630000001f;
                }
            }
        }
    }
    if (func_003883C8(&particle->fA) || particle->fC < 0.0f || next.x < 0.01f || next.y < 0.01f || next.z < 0.01f) {
        func_003C7CE0(p);
    } else {
        particle->f8--;
    }
}
/* localdecomp:end func_L01_00470348 */
