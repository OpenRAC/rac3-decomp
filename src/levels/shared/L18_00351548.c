#include "common.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct Obj_3543C8 {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} Obj_3543C8;
typedef struct Vars_3543C8 {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} Vars_3543C8;

/* declared by functions of L18_003514B8.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern void func_0038CF68(void *, void *, f32);

/* localdecomp:start func_L18_00351548 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) V_00351548;

extern s32 func_L01_0041A4F0(void);
extern void func_L01_0043A430(void *, s32, void *);
extern void func_0038D278(void *);
extern void *func_L01_0043B548(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L18_003514B8(u8 *);
extern s32 D_001D545C;
extern s32 D_001D545C_00351548;
__asm__(".extern D_001D545C_00351548, 16");
extern u8 D_0014275B[];
extern f32 D_L18_001DA8F8;
extern f32 D_L18_002F1F30[];
extern u128_t D_L18_001D9A60 __attribute__((section(".sdata")));
extern s32 D_L18_001D678C;
extern V_00351548 D_L18_001DFD50 __attribute__((section(".sdata")));

/* Initializes the vehicle: clears its motion, sets health by level (scaled in challenge mode),
   sets up its joints and, on round worlds, its up direction from the planet's center. */
void func_L18_00351548(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 health_scale;
    s32 level_id;
    s32 level_id2;
    s32 i;
    V_00351548 up;

    health_scale = 1.0f;
    (*(u8 **)(moby + 0x24))[0x46] = 13;
    *(s32 *)(pvars + 0x350) = 0;
    qzero(pvars + 0x290);
    *(s32 *)(pvars + 0x354) = 0;
    qzero(pvars + 0x2A0);
    qzero(pvars + 0x2B0);
    qzero(pvars + 0x3F0);
    if (func_L01_0041A4F0() != 0) {
        level_id = D_001D545C;
        health_scale = level_id == 7 && D_0014275B[0] ? D_L18_001DA8F8 : D_L18_002F1F30[level_id];
    }
    level_id2 = D_001D545C_00351548;
    if (level_id2 == 0x12) {
        s32 n = health_scale * 400.0f;
        *(s16 *)(pvars + 0x34) = n;
        *(f32 *)(pvars + 0x30) = n;
    } else if (level_id2 == 0x14) {
        *(s16 *)(pvars + 0x34) = 400;
        *(f32 *)(pvars + 0x30) = 400.0f;
    } else if (level_id2 == 0x1A) {
        s32 n = health_scale * 300.0f;
        *(s16 *)(pvars + 0x34) = n;
        *(f32 *)(pvars + 0x30) = n;
    } else if (level_id2 == 0x1D) {
        s32 n = health_scale * 100.0f;
        *(s16 *)(pvars + 0x34) = n;
        *(f32 *)(pvars + 0x30) = n;
    } else {
        s32 n = health_scale * 150.0f;
        *(s16 *)(pvars + 0x34) = n;
        *(f32 *)(pvars + 0x30) = n;
    }
    pvars[0x3E] = 3;
    pvars[0x38] = 1;
    pvars[0x58] = 30;
    pvars[0x5A] = 32;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.8f;
    *(f32 *)(pvars + 0x368) = *(f32 *)(moby + 0x18);
    qzero(pvars + 0x2C0);
    *(f32 *)(pvars + 0x390) = 0.05235988f;
    *(s32 *)(pvars + 0x3AC) = -1;
    *(s32 *)(pvars + 0x3D4) = 8;
    *(s32 *)(pvars + 0x3D8) = 21;
    *(s32 *)(pvars + 0x3DC) = 5;
    *(s32 *)(pvars + 0x3E0) = 50;
    *(f32 *)(pvars + 0x388) = 0.0f;
    *(f32 *)(pvars + 0x38C) = 0.0f;
    *(f32 *)(pvars + 0x394) = 0.0f;
    *(f32 *)(pvars + 0x39C) = 0.0f;
    *(f32 *)(pvars + 0x398) = 0.0f;
    *(f32 *)(pvars + 0x3A0) = 0.0f;
    *(f32 *)(pvars + 0x360) = 0.0f;
    *(f32 *)(pvars + 0x364) = 0.0f;
    *(f32 *)(pvars + 0x3A4) = 0.0f;
    *(f32 *)(pvars + 0x3A8) = 0.0f;
    pvars[0x380] = 0;
    pvars[0x381] = 0;
    *(s32 *)(pvars + 0x3B8) = 0;
    *(s16 *)(pvars + 0x37E) = 0;
    *(s32 *)(pvars + 0x374) = 0;
    *(s32 *)(pvars + 0x378) = 0;
    *(s16 *)(pvars + 0x37C) = 0;
    *(s32 *)(pvars + 0x3E4) = 0;
    *(s32 *)(pvars + 0x3E8) = 0;
    for (i = 0; i < 2; i++) {
        if (pvars[0x91 + i * 0x40] == 0) {
            func_L01_0043A430(moby, i + 4, pvars + 0x90 + i * 0x40);
        }
        if (pvars[0x111 + i * 0x40] == 0) {
            func_L01_0043A430(moby, i + 2, pvars + 0x110 + i * 0x40);
        }
        if (pvars[0x191 + i * 0x40] == 0) {
            func_L01_0043A430(moby, i + 9, pvars + 0x190 + i * 0x40);
        }
    }
    func_0038D278(pvars + 0x2D0);
    *(u128_t *)(pvars + 0x3C0) = D_L18_001D9A60;
    *(s32 *)(pvars + 0x3BC) = D_L18_001D678C == 0;
    if (*(s32 *)(pvars + 0x3BC) == 0) {
        vec_sub_ab(&up, moby + 0x10, &D_L18_001DFD50);
        func_0038CF68(&up, &up, 1.0f);
        *(u128_t *)(pvars + 0x3C0) = *(u128_t *)&up;
        func_L18_003514B8(moby);
    }
    if (*(f32 *)(pvars + 0x444) <= 0.0f) {
        *(f32 *)(pvars + 0x444) = 3.0f;
    }
    if (*(s32 *)(pvars + 0x80) > 0) {
        void *vtable = func_L01_0043B548(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x80) = -1;
        pvars[0x8E] = 1;
        pvars[0x8F] = 9;
        ((void (*)(void *))(*(void **)vtable))(moby);
    } else {
        func_L01_004450F0(moby, 0, 1);
    }
    *(u128_t *)(pvars + 0x420) = *(u128_t *)(moby + 0x10);
    *(u128_t *)(pvars + 0x2D0) = *(u128_t *)(moby + 0xC0);
    *(u128_t *)(pvars + 0x2E0) = *(u128_t *)(moby + 0xD0);
    *(u128_t *)(pvars + 0x2F0) = *(u128_t *)(moby + 0xE0);
}
/* localdecomp:end func_L18_00351548 */

/* localdecomp:start func_L18_00351908 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00351908;
typedef struct {
    V_00351908 r[3];
} M3_00351908;
typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *list;
    u8 pad24[0xC];
} Path_00351908;
typedef struct {
    u8 pad0[0x20];
    Path_00351908 paths[1];
} Paths_00351908;
typedef struct {
    u8 pad0[4];
    void (*begin)(void);
    void (*end)(void);
} Timer_00351908;

extern u8 *D_001A71A0[];
typedef struct {
    u8 pad0[0x24];
    u8 *cls;
    u8 pad28[0x70];
    s32 x98;
    u8 pad9C[0x64];
} Moby_00351908;
extern Moby_00351908 *D_L18_001E009C;
__asm__(".extern D_L18_001E009C, 16");
extern u8 *D_L18_001E0180;
__asm__(".extern D_L18_001E0180, 16");
extern Paths_00351908 *D_L18_001DFD4C;
__asm__(".extern D_L18_001DFD4C, 16");
extern V_00351908 D_L18_001EAAB0;
extern V_00351908 D_L18_001EAAC0;
typedef struct {
    u8 pad0[0x19E0];
    void *x19E0;
    u8 pad19E4[0xBE0];
    s32 x25C4;
} G_00351908;
extern G_00351908 D_001A4BE0_00351908;

extern Timer_00351908 *func_L01_0043B568(s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L18_003514B8(u8 *);
extern void func_L18_00353110(u8 *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L01_004464C8(void *, void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C3DA0(void *, void *, s32, void *, f32);
extern f32 func_L01_00446E38(void *, void *, s32, f32, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern s32 func_L01_003FDCA0(void *, s32, f32);

/* Moves the vehicle by its velocity: applies wind or boundary pushes, limits height (or distance
   from the planet's center), sweeps a sphere for collisions and slides along what it hits, then
   clamps it inside the world. Returns 1 if it struck something. */
s32 func_L18_00351908(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_00351908 destination;
    V_00351908 t10;
    V_00351908 tmp;
    V_00351908 hit_normal;
    V_00351908 movement;
    V_00351908 prev_normal;
    V_00351908 t60;
    V_00351908 radial;
    V_00351908 t80;
    V_00351908 t90;
    s32 ret = 0;
    s32 second_pass = 0;
    s32 bounce_count = 0;
    s32 rider_blocked = 0;
    Timer_00351908 *hooks;
    vu0_q start;
    s32 *part_ids;
    s32 i = 0;
    s32 k = 0;
    f32 distance = 0.0f;
    f32 hit_fraction = 0.0f;
    f32 into_wall = 0.0f;
    s32 j = 0;

    if (moby[0x20] != 5) {
        u8 *p = D_001A71A0[0];
        if (*(s32 *)(p + 0x9C) != 0 || *(s32 *)(p + 0x98) != 0) {
            rider_blocked = 1;
            *(s32 *)(p + 0x9C) = -1;
        }
    }
    hooks = func_L01_0043B568(0x1E6F, 0, 12);
    if (hooks != 0) {
        hooks->begin();
    }
    part_ids = (s32 *)(pvars + 0x308);
    func_L18_00353110(moby);
    for (k = 0; k < 18; k++) {
        if (part_ids[k] != -1) {
            Moby_00351908 *m = &D_L18_001E009C[part_ids[k]];
            m->x98 = *(s32 *)(m->cls + 0x10);
        }
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        if (*(s32 *)(pvars + 0x3EC) != -1 && func_00382380(moby + 0x10, *(s32 *)(pvars + 0x3EC), 0) == 0) {
            vec_sub_ba(&tmp, D_L18_001E0180 + ((*(s32 *)(pvars + 0x3EC) << 7) + 0x30), moby + 0x10);
            tmp.z = 0.0f;
            func_0038CF68(&tmp, &tmp, 0.0003f);
            vec_add_ab(pvars + 0x3F0, pvars + 0x3F0, &tmp);
        } else if (*(s32 *)(pvars + 0x43C) != -1 && func_L01_00456500(moby + 0x10, *(s32 *)(pvars + 0x43C)) == 0) {
            Path_00351908 *e = &D_L18_001DFD4C->paths[*(s32 *)(pvars + 0x43C)];
            s32 best = -1;
            s32 second = -1;
            f32 d1 = 999999.0f;
            f32 d2 = 999999.0f;
            for (i = 0; i < e->count; i++) {
                f32 dist = func_L01_0040E570(D_L18_001E0180 + (e->list[i] << 7) + 0x30, moby + 0x10);
                if (dist < d1) {
                    second = best;
                    d2 = d1;
                    d1 = dist;
                    best = i;
                } else if (dist < d2) {
                    d2 = dist;
                    second = i;
                }
            }
            func_L01_004464C8(&t90, D_L18_001E0180 + (best << 7) + 0x30, D_L18_001E0180 + (second << 7) + 0x30, moby + 0x10);
            vec_sub_ba(&tmp, &t90, moby + 0x10);
            tmp.z = 0.0f;
            func_0038CF68(&tmp, &tmp, 0.0003f);
            vec_add_ab(pvars + 0x3F0, pvars + 0x3F0, &tmp);
        } else {
            *(f32 *)(pvars + 0x3F0) = *(f32 *)(pvars + 0x3F0) - *(f32 *)(pvars + 0x3F0) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F0)) < 0.01f) {
                *(f32 *)(pvars + 0x3F0) = 0.0f;
            }
            *(f32 *)(pvars + 0x3F4) = *(f32 *)(pvars + 0x3F4) - *(f32 *)(pvars + 0x3F4) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F4)) < 0.01f) {
                *(f32 *)(pvars + 0x3F4) = 0.0f;
            }
            *(f32 *)(pvars + 0x3F8) = *(f32 *)(pvars + 0x3F8) - *(f32 *)(pvars + 0x3F8) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F8)) < 0.01f) {
                *(f32 *)(pvars + 0x3F8) = 0.0f;
            }
        }
        vec_add_ab(pvars + 0x290, pvars + 0x290, pvars + 0x3F0);
        if (*(f32 *)(moby + 0x18) > *(f32 *)(pvars + 0x300)) {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x300);
            if (0.0f < *(f32 *)(pvars + 0x298)) {
                *(f32 *)(pvars + 0x298) = 0.0f;
            }
        } else if (*(f32 *)(moby + 0x18) < *(f32 *)(pvars + 0x304)) {
            if (D_001A4BE0_00351908.x25C4 == 0x31 && D_001A4BE0_00351908.x19E0 == moby) {
                *(f32 *)(pvars + 0x298) += 0.024f;
            }
        }
    } else {
        vec_sub_ab(&tmp, moby + 0x10, &D_L18_001DFD50);
        distance = func_0038CEA8(&tmp);
        func_0038CE20(&radial, &tmp, 1.0f / distance);
        if (distance < *(f32 *)(pvars + 0x304)) {
            func_0038CE20(&t60, &radial, *(f32 *)(pvars + 0x304));
            vec_add_ab(moby + 0x10, &D_L18_001DFD50, &t60);
        } else if (*(f32 *)(pvars + 0x300) < distance) {
            func_0038CE20(&t60, &radial, *(f32 *)(pvars + 0x300));
            vec_add_ab(moby + 0x10, &D_L18_001DFD50, &t60);
        }
        func_003C3DA0(&t60, moby + 0x10, 0, moby, 3.0f);
        func_0038CE20(&tmp, &radial, 1.9f);
        vec_add_ab(&t60, &t60, &tmp);
        *(V_00351908 *)(pvars + 0x3C0) = radial;
        func_L18_003514B8(moby);
        *(M3_00351908 *)(moby + 0xC0) = *(M3_00351908 *)(pvars + 0x2D0);
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        tmp = *(V_00351908 *)(pvars + 0x290);
    } else {
        func_0038D000(&tmp, pvars + 0x290, pvars + 0x2D0);
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0x18) += 0.5f;
    } else {
        func_0038CE20(&t80, &radial, 0.5f);
        vec_add_ab(moby + 0x10, moby + 0x10, &t80);
    }
    {
        vu0_q qv, qp, qt, qa, qr;
        __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(tmp));
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "j"(qp), "j"(qv));
        __asm__("lqc2 %0, %1" : "=j"(start) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("sqc2 %1, %0" : "=m"(destination) : "j"(qt));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(destination));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(start));
        __asm__("sqc2 %1, %0" : "=m"(movement) : "j"(qr));
    }
/* Sweep the sphere towards the destination; on a hit, remove the velocity into the surface. */
retry:
    hit_fraction = func_L01_00446E38(moby + 0x10, &destination, 0x84, 2.5f, moby);
    if (0.0f <= hit_fraction && hit_fraction < 1.0f) {
    collide:
        func_0038CF68(&hit_normal, &D_L18_001EAAC0, 1.0f);
        func_0038CE20(&t90, &hit_normal, 0.008f);
        vec_add_ab(moby + 0x10, moby + 0x10, &t90);
        if (hit_fraction == 0.0f) {
            if (bounce_count == 0 || (bounce_count < 3 && 0.0f < func_0038CE68(&prev_normal, &hit_normal))) {
                bounce_count++;
                second_pass = 0;
                prev_normal = hit_normal;
                goto retry;
            }
        }
        into_wall = func_0038CE68(&movement, &hit_normal);
        func_0038CE20(&tmp, &hit_normal, into_wall * -1.01f);
        vec_add_ba(pvars + 0x290, pvars + 0x290, &tmp);
        func_0038CE20(&t10, &movement, hit_fraction);
        vec_add_ab(moby + 0x10, moby + 0x10, &t10);
        ret = 1;
        if (*(f32 *)(pvars + 0x298) < 0.0f) {
            *(f32 *)(pvars + 0x298) = 0.0f;
        }
        if (second_pass == 0) {
            func_0038CE20(&movement, pvars + 0x290, 1.0f - hit_fraction);
            vec_add_ba(&t90, moby + 0x10, &movement);
            hit_fraction = func_L01_00446E38(moby + 0x10, &t90, 0x84, 2.5f, moby);
            if (hit_fraction < 1.0f) {
                if (0.0f <= hit_fraction) {
                    second_pass = 1;
                    goto collide;
                }
            } else {
                vec_add_ab(moby + 0x10, moby + 0x10, &movement);
            }
        }
    } else {
        vec_add_ab(moby + 0x10, moby + 0x10, &movement);
    }
    for (j = 0; j < 4; j++) {
        s32 hit = 0;
        if (func_L01_003FB640(moby + 0x10, 4, moby, 2.5f)) {
            *(V_00351908 *)(moby + 0x10) = D_L18_001EAAB0;
            hit = 1;
        }
        if (func_L01_003FDCA0(moby + 0x10, 0, 2.5f)) {
            *(V_00351908 *)(moby + 0x10) = D_L18_001EAAB0;
            hit = 1;
        }
        if (!hit) {
            break;
        }
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0x18) -= 0.5f;
    } else {
        vec_sub_ab(moby + 0x10, moby + 0x10, &t80);
    }
    if (*(f32 *)(moby + 0x10) < 10.0f) {
        *(f32 *)(moby + 0x10) = 10.0f;
    }
    if (1013.0f < *(f32 *)(moby + 0x10)) {
        *(f32 *)(moby + 0x10) = 1013.0f;
    }
    if (*(f32 *)(moby + 0x14) < 10.0f) {
        *(f32 *)(moby + 0x14) = 10.0f;
    }
    if (1013.0f < *(f32 *)(moby + 0x14)) {
        *(f32 *)(moby + 0x14) = 1013.0f;
    }
    if (*(f32 *)(moby + 0x18) < 10.0f) {
        *(f32 *)(moby + 0x18) = 10.0f;
    }
    if (1013.0f < *(f32 *)(moby + 0x18)) {
        *(f32 *)(moby + 0x18) = 1013.0f;
    }
    for (k = 0; k < 18; k++) {
        if (part_ids[k] != -1) {
            Moby_00351908 *m = &D_L18_001E009C[part_ids[k]];
            m->x98 = 0;
        }
    }
    if (rider_blocked != 0 && moby[0x20] != 5) {
        *(s32 *)(D_001A71A0[0] + 0x9C) = 0;
    }
    if (hooks != 0) {
        hooks->end();
    }
    *(f32 *)(pvars + 0x368) = *(f32 *)(moby + 0x18);
    *(V_00351908 *)(pvars + 0x420) = *(V_00351908 *)(moby + 0x10);
    return ret;
}
/* localdecomp:end func_L18_00351908 */
