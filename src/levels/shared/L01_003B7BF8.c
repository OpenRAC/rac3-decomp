#include "common.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} Moby_003B3CC0;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} S_3B4CC0b;
typedef struct {
    u8 pad0[0x68];
    S_3B4CC0b *p68;
} S_3B4CC0;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } C_3B5048;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } V_3B5048;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; C_3B5048 *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; V_3B5048 *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} M_3B5048;
typedef struct { f32 f0; s16 h4; } A_3B5048;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } B_3B5048;
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
typedef struct Obj_003B51A0 {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct Obj_003B51A0 *);
} Obj_003B51A0;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void func_L01_004450F0(s32, s32, s32);
extern u8 *D_L01_001E001C;
extern void func_L01_003B3368(u8 *a0);
extern u8 *func_L01_003B3430(u8 *a0);
extern u8 *D_L01_001E0100[];
extern void func_L01_004F50C8(u8 *, u8 *, s32, s32);
extern void func_L01_003EE650(s32);
extern s32 func_L01_003B3548(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void func_L01_004450F0(s32, s32, s32);

/* localdecomp:start func_L01_003B7BF8 */
extern void **func_L01_0043B568(s32 a0, s32 a1, s32 a2);
/* Returns the value that the spawned class's kind-6 interface gives for the first spawned moby
   (+0x11C), or 0 with none. Probably that moby's health for the HUD. */
f32 func_L01_003B7BF8(u8 *self) {
    u8 *spawner = *(u8 **)(self + 104);
    void **iface = func_L01_0043B568(*(s32 *)spawner, 6, 4);
    s32 tracked = *(s32 *)(spawner + 284);
    if (tracked == 0) {
        return 0.0f;
    }
    return ((f32 (*)(s32))*iface)(tracked);
}
/* localdecomp:end func_L01_003B7BF8 */

/* localdecomp:start func_L01_003B7C48 */
extern void func_L01_003B7C98(s32 a0);
/* Update of an inactive controller moby: sets it up in state 0 and sets mode bit 1 while in
   state 1. */
void func_L01_003B7C48(u8 *self) {
    u8 *vars = *(u8 **)(self + 104);
    if (self[32] == 0) {
        ((void (*)(u8 *self, u8 *a1))func_L01_003B7C98)(self, vars);
    }
    if (self[32] == 1) {
        *(u16 *)(self + 52) |= 2;
    }
}
/* localdecomp:end func_L01_003B7C48 */

/* localdecomp:start func_L01_003B7C98 */
extern void func_L01_004450F0(s32, s32, s32);
/* Setup for the controller above: enters state 1. */
void func_L01_003B7C98(s32 self) {
    func_L01_004450F0(self, 1, -1);
}
/* localdecomp:end func_L01_003B7C98 */

/* localdecomp:start func_L01_003B7CB8 */
#include "vu0.h"
/* Another user of the projectile trail and impact record from func_L01_003036D8. */

typedef struct {
    vu0_v4 pos;
    union {
        vu0_v4 v;
        struct {
            s32 pad10[2];
            u8 type;
            u8 pad19;
            u16 class_id;
            s32 pad1C;
        } record;
    } u10;
    union {
        vu0_v4 v;
        struct {
            s32 flags;
            s32 pad24[3];
        } record;
    } u20;
} Hit_003B7CB8;

typedef struct {
    u8 pad00[0xF0];
    f32 rotation;
} Moby_003B7CB8;

extern f32 D_L01_001DFB4C;
extern f32 D_L01_001DFB50;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DFB40, 4");
extern u8 *D_L01_001EAA18[];
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));

/* Update of a lobbed shot in state 1: spins it, moves it by the velocity in its pvars and trails
   embers and sparks. When it hits something or its timer runs out it applies damage, throws
   blast pieces and removes itself. */
void func_L01_003B7CB8(u8 *self)
{
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038CEA8(void *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038D890(void *, void *, void *, f32);
    extern s32 func_0013D3E0(void);
    extern s32 func_0038CAD0(void *);
    extern void func_003C2880(void *);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern void func_003D4D00(void *, s32, void *, void *, f32);
    extern s32 func_L01_003FB640(f32, void *, s32, void *);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32,
                                f32, f32, f32, f32, f32);
    extern void func_L01_00466588(void *, void *, s32, s32, s32, s32, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_0044AF78(u8 *, void *, f32 *, f32, f32,
                                s32, s32, s32, f32, f32, f32, f32,
                                s32, f32, s32, s32, s32, u8, s32);
    struct {
        vu0_v4 predicted;
        Hit_003B7CB8 hit;
    } frame;
    Moby_003B7CB8 *moby;
    u8 *velocity;
    f32 rotation;
    f32 load;
    f32 speed;
    s32 busy;
    s32 line_hit;

    velocity = *(u8 **)(self + 0x68);
    if (self[0x20] != 1) {
        return;
    }

    moby = (Moby_003B7CB8 *)self;
    rotation = func_0038DAB8(moby->rotation, 0.12566371f);
    load = D_L01_001DFB4C;
    moby->rotation = rotation;
    vec_add_ba(&frame.predicted, self + 0x10, velocity);
    busy = load > 0.9f || D_L01_001DFB50 > 0.9f;
    if (busy == 0 || (D_L01_001DFB40 & 1) == 0) {
        speed = func_0038CEA8(velocity);
        *(vu0_q *)&frame.hit.u20.v = 0;
        frame.hit.u20.v.x = func_003824E0(-1.0f, 1.0f);
        frame.hit.u20.v.y = func_003824E0(-1.0f, 1.0f);
        frame.hit.u20.v.z = func_003824E0(-1.0f, 1.0f);
        frame.hit.u10.v = frame.hit.u20.v;
        func_0038CF68(&frame.hit.u10.v, &frame.hit.u10.v,
                      func_003824E0(0.04f, 0.08f) * 0.020000001f);
        func_0038CE20(&frame.hit.pos, velocity, func_003824E0(0.2f, 0.99f));
        vec_add_ba(&frame.hit.u10.v, &frame.hit.u10.v, &frame.hit.pos);
        func_0038CF68(&frame.hit.pos, velocity, func_003824E0(0.0f, 1.0f) * speed);
        vec_add_ab(&frame.hit.pos, &frame.hit.pos, self + 0x10);
        func_L01_0046A610(self + 0x10, &frame.hit.u10.v, 6, 0x7F,
                         0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        *(vu0_q *)&frame.hit.u20.v = 0;
        frame.hit.u20.v.z = 0.01f;
        func_0038D000(&frame.hit.u20.v, &frame.hit.u20.v, self + 0xC0);
        func_0038D890(&frame.hit.u20.v, &frame.hit.u20.v, self + 0xC0,
                      func_00382538());
        if (func_0013D3E0() & 1) {
            func_L01_00466588(&frame.hit.pos, &frame.hit.u20.v,
                             0x4F007FFF, 0x1FFFFFFF, 0xB, 1, 25000.0f);
        }
    }

    func_L01_00446760(&frame.hit.pos, *(u8 **)(self + 0xB8), 0x10001,
                     *(f32 *)(velocity + 0x14), velocity);
    frame.hit.u10.record.class_id = *(u16 *)(self + 0xAA);
    vec_sub_ab(&frame.hit.pos, self + 0x10, *(u8 **)(self + 0xB8) + 0x10);
    frame.hit.pos.z = 0.0f;
    func_0038CF68(&frame.hit.pos, &frame.hit.pos, 2.0000002f);
    frame.hit.pos.w = 5627.9248f;
    frame.hit.u10.record.type = 4;
    frame.hit.u20.record.flags |= 1;

    line_hit = func_003D3CB0(self + 0x10, &frame.predicted, 0,
                       *(u8 **)(self + 0xB8), &frame.hit);
    if (line_hit != 0
        || func_L01_003FB640(0.3f, self + 0x10, 1, *(u8 **)(self + 0xB8)) != 0
        || func_0038CAD0(velocity + 0x10) != 0) {
        u8 *target = D_L01_001EAA18[0];

        if (target != 0) {
            if (target == *(u8 **)(self + 0xB8)) {
                *(vu0_v4 *)(self + 0x10) = frame.predicted;
                return;
            }
            if (*(s16 *)(target + 0xAA) != 0x4E) {
                func_003D4D00(self + 0x10, 0, *(u8 **)(self + 0xB8), &frame.hit, 0.5f);
            }
            func_L01_0044AF78(self, D_L01_001D66B0, 0, 0.0f, 0.0f,
                             0, 2, 10, 0.0f, 0.0f, 9.0f, 0.666f,
                             -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            func_003C2880(self);
        } else {
            func_L01_0044AF78(self, D_L01_001D66B0, 0, 0.0f, 0.0f,
                             0, 2, 8, 0.0f, 0.0f, 9.0f, 0.5f,
                             -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            func_003C2880(self);
        }
    } else {
        *(vu0_v4 *)(self + 0x10) = frame.predicted;
    }
}
/* localdecomp:end func_L01_003B7CB8 */

LINKER_REMNANT("asm/levels", func_L01_003B8188);
