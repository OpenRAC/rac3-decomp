#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/shared_moby_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0044F5E8 */
extern MobyBreakApartParticleTypeTextures D_L01_00221118_0044F5E8;
extern s32 D_L01_001D66B0_0044F5E8[2];
extern struct TargetInfo *moby_target_info(void *);
extern s32 timer_tick_us(void *);
extern f32 rand_range_us(f32, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern s32 moby_shadow_shapes_build_to_us(void *, s32);
extern s32 rand_below_us(s32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);
extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
extern void gravity_up(void *, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);

/* Returns 0 when there is nothing to work on, else 1. */
s32 enemy_infection_update_us(u8 *self, struct DamageRecord *e, u8 *o) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 arr[10];
    struct TargetInfo *p;
    struct EnemyInfectionSpheres *sc;
    struct Particle *r;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    f32 f;

    if (e == 0) {
        return 0;
    }
    if (self == 0) {
        return 0;
    }
    p = moby_target_info(self);
    if (p == 0 && o == 0) {
        return 0;
    }
    if (o != 0) {
        p = o;
    }
    if (e->infected == 0) {
        return 1;
    }
    p->infected_frames = p->infected_frames + 1;
    if (timer_tick_us(&e->infection_timer) != 0) {
        p->infected_frames = 0;
        e->infection_ended = 1;
        e->infected = 0;
    }
    if (p->target != 0 && p->target->oclass != 0 && p->hunt_frames == 0) {
        p->hunt_frames = 1;
    }
    if (p->hunt_frames > 0 || (p->target != 0 && p->target->oclass == 0)) {
        p->hunt_frames = p->hunt_frames + 1;
    }
    if (0.0f < e->health) {
        if (p->target != 0 && p->target->oclass == 0) {
            f = (f32)p->hunt_frames;
            if (rand_range_us(90.0f, 150.0f) < f) {
                damage_info_fill_unpushed(&a, self, 0x10000, 1500.0f);
                damage_queue(self, &a);
            }
        }
        if (e->health <= 1.0f) {
            damage_info_fill_unpushed(&a, self, 0x10000, 1500.0f);
            damage_queue(self, &a);
        }
        if (p->infected_frames >= 0x12D) {
            e->health = e->health - (f32)e->max_health * 0.002f;
        }
    } else {
        damage_info_fill_unpushed(&a, self, 0x10000, 1500.0f);
        damage_queue(self, &a);
    }
    n = moby_shadow_shapes_build_to_us(self, 0);
    if (n != 0) {
        sc = (struct EnemyInfectionSpheres *)0x70000000;
        for (i = 0; i < n; i++, sc++) {
            if (rand_below_us(2) == 0) {
                continue;
            }
            if (sc->unk_10.w == 0.0f) {
                a = *(vu0_v4 *)sc;
                a.w = 1.0f;
                rand_direction_us(&b, 0.0f, sc->unk_0C);
                vec_add_ab(&a, &a, &b);
                r = particle_spawn_smoke_puff(&a, D_L01_001D66B0_0044F5E8, 0x3005A182, 0x5A182, rand_int_us(10, 0x12), 0x4B, 0x78, 1);
                if (r != 0) {
                    r->blend = 0x44;
                    k = rand_below_us(4);
                    if (k == 0) {
                        r->texture = *D_L01_00221118_0044F5E8.ptr[0x5C / 4];
                    } else if (k == 1) {
                        r->texture = *D_L01_00221118_0044F5E8.ptr[0x1A4 / 4];
                    } else {
                        r->texture = *D_L01_00221118_0044F5E8.ptr[0x88 / 4];
                    }
                }
            } else {
                a = *(vu0_v4 *)sc;
                b = sc->unk_10;
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp_us(&c, &a, &b, rand_range_us(0.0f, 1.0f));
                c.x = c.x + rand_range_us(-sc->unk_0C * 0.4f, sc->unk_0C * 0.4f);
                c.y = c.y + rand_range_us(-sc->unk_0C * 0.4f, sc->unk_0C * 0.4f);
                c.z = c.z + rand_range_us(-sc->unk_0C * 0.4f, sc->unk_0C * 0.4f);
                r = particle_spawn_smoke_puff(&c, D_L01_001D66B0_0044F5E8, 0x3005A182, 0x5A182, rand_int_us(10, 0x12), 0x4B, 0x78, 1);
                if (r != 0) {
                    r->blend = 0x44;
                    k = rand_below_us(4);
                    if (k == 0) {
                        r->texture = *D_L01_00221118_0044F5E8.ptr[0x5C / 4];
                    } else if (k == 1) {
                        r->texture = *D_L01_00221118_0044F5E8.ptr[0x1A4 / 4];
                    } else {
                        r->texture = *D_L01_00221118_0044F5E8.ptr[0x88 / 4];
                    }
                }
            }
        }
        return 1;
    }
    n = moby_random_volume_points(self, 10, arr, 0xFFFF, 7.0f);
    if (n != 0) {
        for (j = 0; j < n; j++) {
            gravity_up(self + 0x10, &a);
            vec_scale_us(&a, &a, rand_range_us(-0.05f, 0.05f));
            r = particle_spawn_smoke_puff(&arr[j], &a, 0x3005A182, 0x5A182, rand_int_us(10, 0x19), 0x2D, 0x5A, 1);
            if (r != 0) {
                r->blend = 0x44;
                k = rand_below_us(4);
                if (k == 0) {
                    r->texture = *D_L01_00221118_0044F5E8.ptr[0x5C / 4];
                } else if (k == 1) {
                    r->texture = *D_L01_00221118_0044F5E8.ptr[0x1A4 / 4];
                } else {
                    r->texture = *D_L01_00221118_0044F5E8.ptr[0x88 / 4];
                }
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L01_0044F5E8 */
