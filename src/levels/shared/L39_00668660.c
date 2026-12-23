#include "common.h"

/* localdecomp:start func_L39_00668660 */
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } V_00668660;
typedef struct { u8 p0[0x10]; V_00668660 v10; u8 p20[0xF8 - 0x20]; f32 fF8; } P_00668660;
typedef struct { u8 p0[0x1E0]; f32 f1E0; f32 f1E4; u8 p1E8[0xC]; f32 f1F4; u8 p1F8[0x2544 - 0x1F8]; s32 w2544; } Q_00668660;
typedef struct {
    u8 p0[0x2D0]; P_00668660 *moby; u8 p2D4[4]; Q_00668660 *driver; Q_00668660 *gunner;
    u8 p2E0[0x1C]; s16 type; u8 p2FE[8]; s16 exit_counter; u8 p308[0xC]; f32 ride_height;
} E_00668660;
typedef struct { u8 p0[0xAA]; s16 hAA; } M_00668660;
typedef struct { u8 p0[0x18]; M_00668660 *p18; } G_00668660;
extern V_00668660 D_L39_0025F760_00668660[];
extern G_00668660 D_L39_0025F740;
__asm__(".extern D_001DAAF8_sda, 4");
__asm__(".extern D_001DAAFC_sda, 4");
extern f32 D_001DAAF8_sda;
extern f32 D_001DAAFC_sda;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00446E38(void *, void *, f32, s32, void *);
extern s32 func_L01_003FC480(void *, f32, f32, s32, void *);
extern s32 func_003D3CB0_00668660(void *, void *, s32, void *, s32);

/* Finds where to put a rider who leaves the vehicle and writes it to out: tries up to 12
   directions around the vehicle, sweeping the rider's collision sphere out, then down to the
   ground, and checking that the hero fits there. driver selects which seat's player supplies the
   size. */
void func_L39_00668660(E_00668660 *vehicle, V_00668660 *out_pos, s32 driver) {
    V_00668660 c;
    V_00668660 t;
    V_00668660 d;
    V_00668660 best_pos;
    V_00668660 start_pos;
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
        angle = func_0038DAB8(angle, 0.12217305f);
    } else if (vehicle->exit_counter == 2) {
        angle = func_0038DAB8(angle, 0.24434610f);
    } else if (vehicle->exit_counter == 1) {
        angle = func_0038DAB8(angle, 0.36651915f);
    }
    angle = func_0038DAB8(angle, step);
    start_pos.q = vehicle->moby->v10.q;
    start_pos.f[2] += 1.5f;
    best_pos.q = start_pos.q;
    do {
        c.q = start_pos.q;
        hit = 0;
        f = func_0038DAB8(angle, vehicle->moby->fF8);
        d.f[0] = func_0038D098(f) * distance;
        d.f[1] = func_0038D0B0(f) * distance;
        d.f[2] = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&d));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&t) : "j"(q1));
        f = func_L01_00446E38(&c, &t, radius, 0x84, vehicle->moby);
        if (f > 0.9f) {
            func_0038CE20(&d, &d, f);
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&d));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&t) : "j"(q2));
            c.q = t.q;
            c.f[2] -= 2.5f;
            if (vehicle->type == 1 || func_003D3CB0_00668660(&t, &c, 4, 0, 0)) {
                f = func_L01_00446E38(&t, &c, radius, 0x84, 0);
                if (f > 0.0f) {
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&t));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&d) : "j"(q2));
                    func_0038CE20(&d, &d, f);
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&t));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&d));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&c) : "j"(q1));
                    if (f >= 1.0f) {
                        best_pos.q = c.q;
                    } else {
                        if (height < 0.05f) height = 0.05f;
                        if (func_L01_003FC480(&c, radius, height, 4, 0)) {
                            M_00668660 *m = D_L39_0025F740.p18;
                            V_00668660 *n;
                            if (m == 0 || m->hAA == 0x1981) hit = 1;
                            n = &D_L39_0025F760_00668660[1];
                            best_pos.q = n->q;
                            if (vehicle->type != 1) {
                                c.q = n->q;
                                t.q = n->q;
                                c.f[2] -= radius + 0.05f;
                                if (!func_003D3CB0_00668660(&t, &c, 4, 0, 0)) goto next;
                                if (hit) searching = 0;
                                out_pos->q = best_pos.q = D_L39_0025F760_00668660[0].q;
                            } else {
                                if (hit) searching = 0;
                                out_pos->q = D_L39_0025F760_00668660[0].q;
                            }
                        } else {
                            out_pos->q = best_pos.q = c.q;
                        }
                        if (vehicle->type == 1) {
                            P_00668660 *p = vehicle->moby;
                            if (p->v10.f[2] < out_pos->f[2]) {
                                out_pos->f[2] = vehicle->moby->v10.f[2] - vehicle->ride_height - 0.5f;
                            }
                            if (func_003D3CB0_00668660(&vehicle->moby->v10, out_pos, 4, vehicle->moby, 0)) {
                                __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&D_L39_0025F760_00668660[0]));
                                __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&vehicle->moby->v10));
                                __asm__("vsub.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&d) : "j"(q1));
                                func_0038CF68(&d, &d, 0.05f);
                                __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&d));
                                __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&D_L39_0025F760_00668660[0]));
                                __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&c) : "j"(q1));
                                if (func_L01_003FC480(&c, radius, height, 4, vehicle->moby)) {
                                    out_pos->q = D_L39_0025F760_00668660[1].q;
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
            angle = func_0038DB00(angle, D_001DAAFC_sda);
        } else {
            angle = func_0038DAB8(angle, D_001DAAFC_sda);
        }
    } while (searching);
}
/* localdecomp:end func_L39_00668660 */
