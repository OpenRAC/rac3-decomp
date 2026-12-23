#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003036D8 */
/* rac2's twin is projectile_update_trail_impact (OpenRAC/rac2-decomp, L09_002B7238-g8.c): the same one
   stack struct (predicted position, then the collision record), and the explosion vector declared in
   .sdata, so its address is one insn while the hit-object global stays split (this file is split mode). */
/* The collision query record that func_003D3CB0 / func_003D4D00 read: its first
   vector is the spark position, and the spark code keeps its two temporaries in
   the record's later quadwords (retail's one stack area at 0x30..0x5F). */
typedef struct {
    vu0_v4 pos;                     /* 0x00 */
    union {
        vu0_v4 v;                   /* spark velocity */
        struct {
            s32 pad10[2];
            u8 b18;
            u8 pad19;
            s16 h1A;
            s32 pad1C;
        } r;
    } u10;                          /* 0x10 */
    union {
        vu0_v4 v;                   /* spark direction */
        struct {
            s32 flags;
            s32 pad24[3];
        } r;
    } u20;                          /* 0x20 */
} S_003036D8;

extern f32 D_L01_001DFB4C;
extern f32 D_L01_001DFB50;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DFB40, 4");
extern u8 *D_L01_001EAA18[];
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));

/* Update of a shot: moves it by its velocity, sheds sparks and embers (every other frame only
   when the load gauges are high), and on hitting something, or when its lifetime ends, damages
   what is there, throws blast pieces and removes itself. */
void func_L01_003036D8(u8 *self) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038CEA8(void *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038D890(void *, void *, void *, f32);
    extern s32 func_0013D3E0(void);
    extern void func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_L01_00466588(void *, void *, s32, s32, s32, s32, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_004CB320(void);
    extern void func_L01_004CB358(void);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern s32 func_L01_003FB640(f32, void *, s32, void *);
    extern s32 func_0038CAD0(void *);
    extern void func_003D4D00(void *, s32, void *, void *, f32);
    extern void func_L01_0044AF78(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
    extern s32 func_003A52A0(s32, s32, void *);
    struct {
        vu0_v4 p;
        S_003036D8 q;
    } f;
    u8 *pvars;
    u8 *target;
    u8 *owner;
    vu0_v4 *next_position;
    s32 high_load;
    s32 hit_found;
    f32 speed;
    f32 roll;
    f32 load;

    pvars = *(u8 **)(self + 0x68);
    if (self[0x20] != 0) {
        return;
    }
    roll = func_0038DAB8(*(f32 *)(self + 0xF0), 0.12566371f);
    load = D_L01_001DFB4C;
    *(f32 *)(self + 0xF0) = roll;
    vec_add_ba(&f.p, self + 0x10, pvars);
    high_load = load > 0.9f || D_L01_001DFB50 > 0.9f;
    if (high_load == 0 || (D_L01_001DFB40 & 1) == 0) {
        speed = func_0038CEA8(pvars);
        *(vu0_q *)&f.q.u20.v = 0;
        f.q.u20.v.x = func_003824E0(-1.0f, 1.0f);
        f.q.u20.v.y = func_003824E0(-1.0f, 1.0f);
        f.q.u20.v.z = func_003824E0(-1.0f, 1.0f);
        f.q.u10.v = f.q.u20.v;
        func_0038CF68(&f.q.u10.v, &f.q.u10.v, func_003824E0(0.04f, 0.08f) * 0.020000001f);
        func_0038CE20(&f.q.pos, pvars, func_003824E0(0.2f, 0.99f));
        vec_add_ba(&f.q.u10.v, &f.q.u10.v, &f.q.pos);
        func_0038CF68(&f.q.pos, pvars, func_003824E0(0.0f, 1.0f) * speed);
        vec_add_ab(&f.q.pos, &f.q.pos, self + 0x10);
        func_L01_0046A610(self + 0x10, &f.q.u10.v, 6, 0x7F, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        *(vu0_q *)&f.q.u20.v = 0;
        f.q.u20.v.z = 0.01f;
        func_0038D000(&f.q.u20.v, &f.q.u20.v, self + 0xC0);
        func_0038D890(&f.q.u20.v, &f.q.u20.v, self + 0xC0, func_00382538());
        if (func_0013D3E0() & 1) {
            func_L01_00466588(&f.q.pos, &f.q.u20.v, 0x4F007FFF, 0x1FFFFFFF, 0xB, 1, 25000.0f);
        }
    }
    func_L01_00446760(&f.q.pos, *(u8 **)(pvars + 0x3C), 0x10001, *(f32 *)(pvars + 0x40), pvars);
    f.q.u10.r.h1A = *(u16 *)(self + 0xAA);
    vec_sub_ab(&f.q.pos, self + 0x10, *(u8 **)(pvars + 0x3C) + 0x10);
    f.q.pos.z = 0.0f;
    func_0038CF68(&f.q.pos, &f.q.pos, 2.0000002f);
    f.q.u10.r.b18 = 4;
    f.q.pos.w = 5627.9248f;
    f.q.u20.r.flags |= 1;
    owner = *(u8 **)(pvars + 0x3C);
    next_position = &f.p;
    func_L01_004CB320();
    hit_found = func_003D3CB0(self + 0x10, next_position, 0, owner, &f.q);
    if (hit_found != 0) {
        target = D_L01_001EAA18[0];
        if (target != 0 && *(s16 *)(target + 0xAA) == 0x186D && target[0x20] != 2 && target[0x20] != 5) {
            target[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit_found != 0 || func_L01_003FB640(0.3f, self + 0x10, 1, *(u8 **)(pvars + 0x3C)) != 0
        || func_0038CAD0(pvars + 0x38) != 0) {
        u8 *hit_moby = D_L01_001EAA18[0];

        if (hit_moby != 0) {
            if (hit_moby == *(u8 **)(pvars + 0x3C)) {
                *(vu0_v4 *)(self + 0x10) = f.p;
                return;
            }
            if (*(s16 *)(hit_moby + 0xAA) != 0x4E) {
                func_003D4D00(self + 0x10, 0, *(u8 **)(pvars + 0x3C), &f.q, 0.5f);
            }
            func_L01_0044AF78(self, D_L01_001D66B0, 0, 0.0f, 0.0f, 0, 2, 0xA, 0.0f, 0.0f, 9.0f, 0.666f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            func_003A52A0(0, 0, self);
            func_003C2880(self);
        } else {
            func_L01_0044AF78(self, D_L01_001D66B0, 0, 0.0f, 0.0f, 0, 2, 8, 0.0f, 0.0f, 9.0f, 0.5f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            func_003A52A0(0, 0, self);
            func_003C2880(self);
        }
    } else {
        *(vu0_v4 *)(self + 0x10) = f.p;
    }
}
/* localdecomp:end func_L01_003036D8 */
