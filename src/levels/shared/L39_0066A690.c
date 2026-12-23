#include "common.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
typedef struct { s32 a, b, c, d, e, f, g; } S_00668C90;
extern S_00668C90 D_L39_0033AB08[];
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
extern s32 func_L39_0061BF68(void *);

/* localdecomp:start func_L39_0066A690 */
typedef struct Hd_0066A690 { u8 pad0[0x14]; f32 f14; } Hd_0066A690;
typedef struct Slf_0066A690 {
    u8 pad0[0x20];
    u8 v20[0x10];
    u8 pad30[0xB0 - 0x30];
    u8 vB0[0x10];
    u8 padC0[0x110 - 0xC0];
    Hd_0066A690 *p110;
    u8 pad114[0x120 - 0x114];
    Vec4 q120;
    u8 pad130[0x1F0 - 0x130];
    Vec4 q1F0;
    Vec4 q200;
    u8 pad210[0x230 - 0x210];
    Vec4 q230;
    Vec4 q240;
    u8 pad250[0x2D0 - 0x250];
    void *moby;
    u8 pad2D4[4];
    void *driver;
    u8 pad2DC[4];
    s32 last_send_time;
    u8 pad2E4[0x2F8 - 0x2E4];
    s32 flags;
    s16 type;
    u8 pad2FE[2];
    u8 b300;
    u8 pad301[0x310 - 0x301];
    f32 f310;
} Slf_0066A690;
typedef void (*Fn_0066A690)(void *);
typedef struct { s32 a; Fn_0066A690 b; s32 c, d, e, f, g; } Ent_0066A690;
extern void func_L39_0061ECE0(void *, void *, s32);
extern void func_L39_0061F3F0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern void func_L39_006670C0(void *, s32, s32, s32, s32);
extern void func_L39_0061FBC8(void *, void *, s32);
extern void func_L39_0066A490(void *);

/* Per-frame movement of a vehicle: when this console drives it, runs the class's drive callback,
   updates the motion tracker and sends the state when it has moved or turned far enough or a
   correction is due. Otherwise a remotely driven vehicle (flag 0x20) follows the received state. */
void func_L39_0066A690(Slf_0066A690 *vehicle, s32 time) {
    s32 send = 0;
    s32 local_index;

    if (vehicle->flags & 8) {
        return;
    }
    local_index = func_L39_0061BF68(vehicle->driver);
    if ((*(unsigned long *)&vehicle->flags & 6) == 6 || local_index >= 0) {
        if (D_L39_0033AB08[vehicle->type].b != 0) {
            ((Ent_0066A690 *)D_L39_0033AB08)[vehicle->type].b(vehicle->moby);
        }
        if ((*(unsigned long *)&vehicle->flags & 0x802) == 0x802 && vehicle->f310 == 0.0f && vehicle->b300 == 0) {
            vehicle->flags &= 0xFFFFF7F9;
            func_L39_0061ECE0(vehicle->v20, &vehicle->q230, time);
            send = 1;
            vehicle->flags |= 8;
        } else {
            vehicle->q120 = vehicle->q230;
            func_L39_0061F3F0(vehicle->v20);
        }
        if (time >= vehicle->last_send_time + 0x43) {
            f32 d = func_L01_0040E548(vehicle->vB0, &vehicle->q230);
            if (vehicle->p110->f14 < d) {
                send = 1;
            }
            if (func_0038DBA0(vehicle->q200.f[0], vehicle->q240.f[0]) > 0.1f ||
                func_0038DBA0(vehicle->q200.f[1], vehicle->q240.f[1]) > 0.1f ||
                func_0038DBA0(vehicle->q200.f[2], vehicle->q240.f[2]) > 0.1f) {
                send = 1;
            }
        }
        if (send != 0) {
            func_L39_006670C0(vehicle, time, 0, (vehicle->flags >> 3) & 1, 0);
            vehicle->q1F0 = vehicle->q230;
            vehicle->last_send_time = time;
            vehicle->q200 = vehicle->q240;
            func_L39_0061FBC8(vehicle->v20, &vehicle->q1F0, time);
        }
    } else if (vehicle->flags & 0x20) {
        func_L39_0066A490(vehicle);
    }
}
/* localdecomp:end func_L39_0066A690 */

/* localdecomp:start func_L39_0066A8C8 */
#include "vu0.h"
typedef union {
    u128_t q;
    f32 f[4];
} V_0066A8C8;
extern s32 D_001A5DF8[];
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern u8 *func_L01_004669B0(f32, f32, f32, f32, void *, s32, void *, u32, s32);

/* from the shape of func_L01_0040D510 */
void func_L39_0066A8C8(u8 *vehicle, u8 *moby) {
    V_0066A8C8 velocity;
    V_0066A8C8 pos;
    u8 *particle;
    u8 *data;
    s32 size;

    if (moby[0xBC] == 9 && *(s32 *)(vehicle + 0x2E8) - 100 >= D_001A5DF8[0]) {
        pos.q = *(u128_t *)(moby + 0x10);
        qzero(&velocity);
        pos.f[2] += 0.75f;
        velocity.f[2] += (func_L39_005B4410(0.0f, 1.25f) + 0.25f) * 0.020000001f;
        particle = func_L01_004669B0(0.0f, 1.0f, 1.01f, 210000.0f, &pos, 1, &velocity, 0x101010, 0);
        if (particle != 0) {
            particle[3] = 0x44;
            *(s16 *)(particle + 0xA) = (func_L39_005B43C8(0x3C, 0xA0) * 5 + 2) / 6;
            particle[9] = 100;
            data = particle + 0x20;
            size = func_L39_005B43C8(1, 10);
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            *(f32 *)(data + 0x1C) = (size * 5 + 2) / 6;
            data[0xB] = particle[0xA];
        }
    }
}
/* localdecomp:end func_L39_0066A8C8 */

/* localdecomp:start func_L39_0066AA50 */
typedef struct Slf_0066AA50 { u8 pad0[0x2E8]; s32 w2E8; } Slf_0066AA50;
typedef struct Obj_0066AA50 { u8 pad0[0xBC]; u8 bBC; } Obj_0066AA50;
extern s32 D_001A5DF8[];
extern f32 D_001DAB08_sda;
extern f32 D_001DAB00_sda;
extern f32 D_001DAB04_sda;
__asm__(".extern D_001DAB08_sda, 4");
__asm__(".extern D_001DAB00_sda, 4");
__asm__(".extern D_001DAB04_sda, 4");
extern s32 func_L39_005B4398(s32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_003D8E60(void *, void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* While the moby is in state 9 with at least 100 frames left, emits particles at three of its
   points (ids in arg3), and picks a point for a small extra explosion: none when rand_below(15)
   is nonzero, else rand_below(arg2). */
void func_L39_0066AA50(Slf_0066AA50 *vehicle, Obj_0066AA50 *moby, s32 burst_choices, s32 *point_ids) {
    s32 i;
    s32 burst_index;
    f32 point[4];
    Vec4 velocity;
    Vec4 b;
    f32 size;

    if (moby->bBC != 9) {
        return;
    }
    if (vehicle->w2E8 - 100 < D_001A5DF8[0]) {
        return;
    }
    burst_index = func_L39_005B4398(15) ? -1 : func_L39_005B4398(burst_choices);
    b.q = 0;
    b.f[2] = D_001DAB08_sda * 0.020000001f;
    velocity.q = b.q;
    for (i = 0; i < 3; i++) {
        size = func_L39_005B4410(D_001DAB00_sda, D_001DAB00_sda + 0.3f);
        func_003C2F58(moby, point_ids[i], point);
        func_L01_003D8E60(point, &velocity, -100000.0f, size, D_001DAB04_sda, 10, 2, 0, 2, 0x40, 0);
        func_L01_003D8E60(point, &velocity, -100000.0f, size, D_001DAB04_sda, 20, 2, 0, 2, 0x40, 0);
        if (burst_index == i) {
            func_L01_003303B8(point, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
}
/* localdecomp:end func_L39_0066AA50 */

/* localdecomp:start func_L39_0066ACA8 */
typedef struct { u8 r, g, b; } RGB_0066ACA8;
typedef struct {
    u8 pad0[0x2D0];
    u8 *w2D0;
    u8 pad2D4[0x2FC - 0x2D4];
    s16 h2FC;
} S_0066ACA8;
extern RGB_0066ACA8 D_L39_002462A8[1];
extern void func_L01_0043B9E8(void *, s32, s32, s32);
/* Tints the vehicle moby for a team: blue or red (teams 0 and 1), or the team color table entry
   for the others. Type 0 takes the packed color at moby +0x78, other types use moby_set_colour. */
void func_L39_0066ACA8(S_0066ACA8 *vehicle, s32 team) {
    s32 r, g, b;
    if (team == 0) {
        if (vehicle->h2FC == 0) {
            r = 10; g = 10; b = 250;
        } else {
            r = 60; g = 60; b = 100;
        }
    } else if (team == 1) {
        if (vehicle->h2FC == team) {
            r = 120; g = 15; b = 0;
        } else if (vehicle->h2FC == 0) {
            r = 250; g = 10; b = 10;
        } else {
            r = 100; g = 60; b = 60;
        }
    } else {
        r = D_L39_002462A8[team].r;
        g = D_L39_002462A8[team].g;
        b = D_L39_002462A8[team].b;
    }
    if (vehicle->h2FC == 0) {
        *(s32 *)(vehicle->w2D0 + 0x78) = (b << 16) | (g << 8) | r;
    } else {
        func_L01_0043B9E8(vehicle->w2D0, r, g, b);
    }
}
/* localdecomp:end func_L39_0066ACA8 */
