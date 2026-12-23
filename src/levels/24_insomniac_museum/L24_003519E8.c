#include "common.h"

/* localdecomp:start func_L24_003519E8 */
#include "vu0.h"

typedef struct {
    vu0_v4 vel;
    vu0_v4 heading;
    void *owner;
    f32 size;
    f32 gravity;
    u8 p2C[4];
    f32 damage;
    f32 push_scale;
    u8 x38;
    u8 p39[3];
    u8 x3C;
} S_003519E8;

/* the hit record func_L01_00446760 fills (inlined here) */
typedef struct {
    vu0_v4 v;
    void *obj;
    s32 flags;
    u8 b8;
    u8 b9;
    u16 hA;
    f32 fC;
    s32 one;
} Q_003519E8;

extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_00451388(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, f32, s32, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_0044AF78(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern void func_003C2880(void *);
extern vu0_v4 D_001D9A20;
__asm__(".extern D_001D52FC, 16");
extern u8 *D_001D52FC;
__asm__(".extern D_L24_001DD508, 4");
__asm__(".extern D_L24_001DD50C, 4");
__asm__(".extern D_L24_001DD510, 4");
__asm__(".extern D_L24_001DD514, 4");
extern f32 D_L24_001DD508;
extern f32 D_L24_001DD50C;
extern f32 D_L24_001DD510;
extern f32 D_L24_001DD514;

/* Update of a rocket steered with the sticks: its horizontal velocity eases toward the direction
   at pvars+0x10, bent sideways and stretched by the stick input; it leaves a smoke trail, and it
   explodes with area damage when it hits something; it is removed outside the level bounds. */
void func_L24_003519E8(u8 *moby) {
    S_003519E8 *pvars;
    struct {
        vu0_v4 start[1];
        vu0_v4 from[1];
        union {
            struct {
                vu0_v4 off;
                vu0_v4 vel;
                vu0_v4 dir;
                vu0_v4 last;
                vu0_v4 dest;
            } v;
            Q_003519E8 hit;
        } u;
    } L;

    L.start[0] = *(vu0_v4 *)(moby + 0x10);
    pvars = *(S_003519E8 **)(moby + 0x68);
    L.from[0] = L.start[0];
    if (moby[0x20] == 0) {
        f32 z;
        vu0_q qa, qb;

        *(vu0_q *)&L.u.v.dir = 0;
        L.u.v.dir.x = func_003824E0(-1.0f, 1.0f);
        L.u.v.dir.y = func_003824E0(-1.0f, 1.0f);
        L.u.v.dir.z = func_003824E0(-1.0f, 1.0f);
        L.u.v.vel = L.u.v.dir;
        func_0038CF68(&L.u.v.vel, &L.u.v.vel, func_003824E0(0.1f, 0.2f) * 0.020000001f);
        func_0038CF68(&L.u.v.off, pvars, -func_003824E0(0.002f, 0.020000001f));
        vec_add_ba(&L.u.v.vel, &L.u.v.vel, &L.u.v.off);
        func_0038CE20(&L.u.v.off, pvars, func_003824E0(0.0f, 1.0f));
        vec_add_ab(&L.u.v.off, &L.u.v.off, moby + 0x10);
        func_L01_004637C8(&L.u.v.off, &L.u.v.vel, 0x6F00AFFF, 0x100000FF, (func_00382498(0x1C, 0x28) * 5 + 2) / 6, 0x28,
                          func_00382498(0x28, 0x46), 1);
        func_0038CE90(&L.u.v.off, &pvars->heading, &D_001D9A20);
        {
            f32 t;
            f32 w;

            t = -(*(f32 *)(D_001D52FC + 0x10C) + *(f32 *)(D_001D52FC + 0x104));
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < -1.0f) {
                t = -1.0f;
            }
            w = -(*(f32 *)(D_001D52FC + 0x108) + *(f32 *)(D_001D52FC + 0x100));
            if (w > 1.0f) {
                w = 1.0f;
            } else if (w < -1.0f) {
                w = -1.0f;
            }
            func_0038CF68(&L.u.v.off, &L.u.v.off, w * (D_L24_001DD508 * 0.020000001f));
            if (t > 0.0f) {
                func_0038CF68(&L.u.v.vel, &pvars->heading, t * (D_L24_001DD50C * 0.020000001f));
            } else {
                func_0038CF68(&L.u.v.vel, &pvars->heading, t * (D_L24_001DD510 * 0.020000001f));
            }
        }
        vec_add_ba(&L.u.v.dest, &pvars->heading, &L.u.v.vel);
        L.u.v.dir = L.u.v.dest;
        L.u.v.last = L.u.v.dest;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(L.u.v.off));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(L.u.v.dir));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qa));
        __asm__("sqc2 %1, %0" : "=m"(L.u.v.dir) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(L.u.v.last) : "j"(qb));
        L.u.v.dir.z = 0.0f;
        z = pvars->vel.z;
        pvars->vel.z = 0.0f;
        func_0038CE20(pvars, pvars, 1.0f - D_L24_001DD514 * 1.2f);
        func_0038CE20(&L.u.v.dir, &L.u.v.dir, D_L24_001DD514 * 1.2f);
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(L.u.v.dir));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->vel));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pvars->vel) : "j"(qa));
        __asm__("sqc2 %1, %0" : "=m"(L.u.v.last) : "j"(qa));
        pvars->vel.z = z;
        vec_add_ba(moby + 0x10, moby + 0x10, pvars);
        *(f32 *)(moby + 0xF8) = func_0038D160(pvars->vel.x, pvars->vel.y);
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(pvars), pvars->vel.z);
        func_L01_00451388(moby, pvars, pvars, pvars->gravity);
        L.u.hit.obj = moby;
        L.u.hit.flags = 0x10001;
        L.u.hit.fC = pvars->damage;
        L.u.hit.one = 1;
        L.u.hit.v = pvars->vel;
        func_0038CF68(&L.u.hit.v, &L.u.hit.v, pvars->push_scale);
        L.u.hit.v.w = 5627.925f;
        L.u.hit.b8 = pvars->x38;
        L.u.hit.b9 = pvars->x3C;
        L.u.hit.hA = *(u16 *)(moby + 0xAA);
        if (func_003D3CB0(L.from, moby + 0x10, 0, pvars->owner, (s32)&L.u.hit) != 0
            || func_L01_003FB640(moby + 0x10, 0.2f, 0, pvars->owner) != 0) {
            func_003A52A0(0, 0, moby);
            func_L01_0044AF78(moby, pvars, 0, (s32)(pvars->size * 5.0f), (s32)(pvars->size * 4.0f), (s32)(pvars->size * 10.0f), -1, 1, 1, -1, 0,
                              0x1010001, 0.0f, 0.0f, pvars->size * 4.0f, pvars->size + pvars->size, 9.0f, pvars->size, pvars->size * 15.0f);
            func_003D4D00(moby + 0x10, 0x10, pvars->owner, &L.u.hit, pvars->size * 4.0f);
            func_003C2880(moby);
            return;
        }
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f
        || *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f
        || *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L24_003519E8 */
