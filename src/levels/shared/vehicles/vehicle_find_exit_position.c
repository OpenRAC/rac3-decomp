#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/vehicles/vehicle_find_exit_position.h"

/* localdecomp:start func_L39_00668660 */
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } VehicleExitVec;
typedef struct { u8 p0[0x10]; VehicleExitVec v10; u8 p20[0xF8 - 0x20]; f32 fF8; } VehicleExitMoby;
typedef struct { u8 p0[0x1E0]; f32 f1E0; f32 f1E4; u8 p1E8[0xC]; f32 f1F4; u8 p1F8[0x2544 - 0x1F8]; s32 w2544; } VehicleExitRider;
typedef struct {
    u8 p0[0x2D0]; VehicleExitMoby *moby; u8 p2D4[4]; VehicleExitRider *driver; VehicleExitRider *gunner;
    u8 p2E0[0x1C]; s16 type; u8 p2FE[8]; s16 exit_counter; u8 p308[0xC]; f32 ride_height;
} VehicleExitRecord;
typedef struct { u8 p0[0xAA]; s16 hAA; } VehicleExitHitMoby;
typedef struct { u8 p0[0x18]; VehicleExitHitMoby *p18; } VehicleExitCollResult;
extern VehicleExitVec coll_hit_point_mp[];
extern VehicleExitCollResult coll_result;
__asm__(".extern D_001DAAF8_sda, 4");
__asm__(".extern D_001DAAFC_sda, 4");
extern f32 D_001DAAF8_sda;
extern f32 D_001DAAFC_sda;
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 hero_probe_capsule(void *, f32, f32, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Finds where to put a rider who leaves the vehicle and writes it to out: tries up to 12
   directions around the vehicle, sweeping the rider's collision sphere out, then down to the
   ground, and checking that the hero fits there. driver selects which seat's player supplies the
   size. */
void vehicle_find_exit_position(VehicleExitRecord *vehicle, VehicleExitVec *out_pos, s32 driver) {
    VehicleExitVec c;
    VehicleExitVec t;
    VehicleExitVec d;
    VehicleExitVec best_pos;
    VehicleExitVec start_pos;
    s32 i;
    s32 searching;
    s32 hit;
    f32 radius;
    f32 height;
    f32 bot;
    f32 top;
    f32 step;
    f32 angle;
    f32 distance;
    f32 f;
    vu0_q q1, q2;

    radius = driver ? vehicle->driver->f1F4 : vehicle->gunner->f1F4;
    top = driver ? vehicle->driver->f1E0 : vehicle->gunner->f1E0;
    bot = driver ? vehicle->driver->f1E4 : vehicle->gunner->f1E4;
    height = top - bot;
    step = (f32)(driver ? vehicle->driver->w2544 : vehicle->gunner->w2544) * -2.0f * 0.017453292f;
    searching = 1;
    i = 0;
    angle = -1.5707964f;
    if (driver) angle = 1.5707964f;
    distance = (vehicle->type == 2) ? D_001DAAF8_sda : 3.5f;
    if (vehicle->type == 2) {
        angle = 3.1415927f;
    }
    if (vehicle->exit_counter == 3) {
        angle = angle_add(angle, 0.12217305f);
    } else if (vehicle->exit_counter == 2) {
        angle = angle_add(angle, 0.24434610f);
    } else if (vehicle->exit_counter == 1) {
        angle = angle_add(angle, 0.36651915f);
    }
    angle = angle_add(angle, step);
    start_pos.q = vehicle->moby->v10.q;
    start_pos.f[2] += 1.5f;
    best_pos.q = start_pos.q;
    do {
        c.q = start_pos.q;
        hit = 0;
        f = angle_add(angle, vehicle->moby->fF8);
        d.f[0] = fast_cos(f) * distance;
        d.f[1] = fast_sin(f) * distance;
        d.f[2] = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&d));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&t) : "j"(q1));
        f = coll_sphere_cast(&c, &t, radius, 0x84, vehicle->moby);
        if (f > 0.9f) {
            vec_scale(&d, &d, f);
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&d));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&t) : "j"(q2));
            c.q = t.q;
            c.f[2] -= 2.5f;
            if (vehicle->type == 1 || coll_line(&t, &c, 4, 0, 0)) {
                f = coll_sphere_cast(&t, &c, radius, 0x84, 0);
                if (f > 0.0f) {
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&t));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&d) : "j"(q2));
                    vec_scale(&d, &d, f);
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&t));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&d));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&c) : "j"(q1));
                    if (f >= 1.0f) {
                        best_pos.q = c.q;
                    } else {
                        if (height < 0.05f) height = 0.05f;
                        if (hero_probe_capsule(&c, radius, height, 4, 0)) {
                            VehicleExitHitMoby *m = coll_result.p18;
                            VehicleExitVec *n;
                            if (m == 0 || m->hAA == 0x1981) hit = 1;
                            n = &coll_hit_point_mp[1];
                            best_pos.q = n->q;
                            if (vehicle->type != 1) {
                                c.q = n->q;
                                t.q = n->q;
                                c.f[2] -= radius + 0.05f;
                                if (!coll_line(&t, &c, 4, 0, 0)) goto next;
                                if (hit) searching = 0;
                                out_pos->q = best_pos.q = coll_hit_point_mp[0].q;
                            } else {
                                if (hit) searching = 0;
                                out_pos->q = coll_hit_point_mp[0].q;
                            }
                        } else {
                            out_pos->q = best_pos.q = c.q;
                        }
                        if (vehicle->type == 1) {
                            VehicleExitMoby *p = vehicle->moby;
                            if (p->v10.f[2] < out_pos->f[2]) {
                                out_pos->f[2] = vehicle->moby->v10.f[2] - vehicle->ride_height - 0.5f;
                            }
                            if (coll_line(&vehicle->moby->v10, out_pos, 4, vehicle->moby, 0)) {
                                __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&coll_hit_point_mp[0]));
                                __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&vehicle->moby->v10));
                                __asm__("vsub.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&d) : "j"(q1));
                                vec_set_length(&d, &d, 0.05f);
                                __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&d));
                                __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&coll_hit_point_mp[0]));
                                __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&c) : "j"(q1));
                                if (hero_probe_capsule(&c, radius, height, 4, vehicle->moby)) {
                                    out_pos->q = coll_hit_point_mp[1].q;
                                }
                            }
                        }
                    }
                }
            }
        }
    next:
        if (++i >= 12) {
            out_pos->q = best_pos.q;
            searching = 0;
        }
        if (driver) {
            angle = angle_sub(angle, D_001DAAFC_sda);
        } else {
            angle = angle_add(angle, D_001DAAFC_sda);
        }
    } while (searching);
}
/* localdecomp:end func_L39_00668660 */
