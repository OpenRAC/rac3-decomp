#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003036D8 (src/levels/shared/L01_003036D8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003034C0 */
/* rac2's twin is projectile_update_trail_impact (OpenRAC/rac2-decomp, L09_002B7238-g8.c): the same one
   stack struct (predicted position, then the collision record), and the explosion vector declared in
   .sdata, so its address is one insn while the hit-object global stays split (this file is split mode). */
/* The collision query record that func_003CE740 / func_003CF790 read: its first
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

extern f32 frame_load_ratio_l01_us;
extern f32 frame_load_veldin_us;
extern s32 D_L01_001DFBC0_003034C0;
__asm__(".extern D_L01_001DFBC0_003034C0, 4");
extern u8 *coll_hit_moby_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));

void projectile_update_trail_impact(u8 *self) {
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388770(void *);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_00388830(void *, void *, f32);
    extern void func_003886E8(void *, void *, f32);
    extern void func_003888C8(void *, void *, void *);
    extern void func_00389158(void *, void *, void *, f32);
    extern s32 func_0013D3E0(void);
    extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 func_003CE740(void *, void *, s32, void *, void *);
    extern s32 coll_sphere_push(f32, void *, s32, void *);
    extern s32 func_00388398(void *);
    extern void func_003CF790(void *, s32, void *, void *, f32);
    extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
    extern s32 func_0039FE80(s32, s32, void *);
    struct {
        vu0_v4 p;
        S_003036D8 q;
    } f;
    u8 *st;
    u8 *target;
    u8 *owner;
    vu0_v4 *pp;
    s32 flag;
    s32 hit;
    f32 len;
    f32 rot;
    f32 d;

    st = *(u8 **)(self + 0x68);
    if (self[0x20] != 0) {
        return;
    }
    rot = func_00389380(*(f32 *)(self + 0xF0), 0.104719765f);
    d = frame_load_ratio_l01_us;
    *(f32 *)(self + 0xF0) = rot;
    vec_add_ba(&f.p, self + 0x10, st);
    flag = d > 0.9f || frame_load_veldin_us > 0.9f;
    if (flag == 0 || (D_L01_001DFBC0_003034C0 & 1) == 0) {
        len = func_00388770(st);
        *(vu0_q *)&f.q.u20.v = 0;
        f.q.u20.v.x = func_0037E250(-1.0f, 1.0f);
        f.q.u20.v.y = func_0037E250(-1.0f, 1.0f);
        f.q.u20.v.z = func_0037E250(-1.0f, 1.0f);
        f.q.u10.v = f.q.u20.v;
        func_00388830(&f.q.u10.v, &f.q.u10.v, func_0037E250(0.04f, 0.08f) * 0.016666668f);
        func_003886E8(&f.q.pos, st, func_0037E250(0.2f, 0.99f));
        vec_add_ba(&f.q.u10.v, &f.q.u10.v, &f.q.pos);
        func_00388830(&f.q.pos, st, func_0037E250(0.0f, 1.0f) * len);
        vec_add_ab(&f.q.pos, &f.q.pos, self + 0x10);
        particle_spawn_ember_us(self + 0x10, &f.q.u10.v, 7, 0x7F, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        *(vu0_q *)&f.q.u20.v = 0;
        f.q.u20.v.z = 0.01f;
        func_003888C8(&f.q.u20.v, &f.q.u20.v, self + 0xC0);
        func_00389158(&f.q.u20.v, &f.q.u20.v, self + 0xC0, func_0037E2A8());
        if (func_0013D3E0() & 1) {
            particle_spawn_trailing_spark(&f.q.pos, &f.q.u20.v, 0x4F007FFF, 0x1FFFFFFF, 0xD, 1, 25000.0f);
        }
    }
    damage_info_fill(&f.q.pos, *(u8 **)(st + 0x3C), 0x10001, *(f32 *)(st + 0x40), st);
    f.q.u10.r.h1A = *(u16 *)(self + 0xAA);
    vec_sub_ab(&f.q.pos, self + 0x10, *(u8 **)(st + 0x3C) + 0x10);
    f.q.pos.z = 0.0f;
    func_00388830(&f.q.pos, &f.q.pos, 1.66666675f);
    f.q.u10.r.b18 = 4;
    f.q.pos.w = 5627.9248f;
    f.q.u20.r.flags |= 1;
    owner = *(u8 **)(st + 0x3C);
    pp = &f.p;
    moby_list_coll_on();
    hit = func_003CE740(self + 0x10, pp, 0, owner, &f.q);
    if (hit != 0) {
        target = coll_hit_moby_us[0];
        if (target != 0 && *(s16 *)(target + 0xAA) == 0x186D && target[0x20] != 2 && target[0x20] != 5) {
            target[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0 || coll_sphere_push(0.3f, self + 0x10, 1, *(u8 **)(st + 0x3C)) != 0
        || func_00388398(st + 0x38) != 0) {
        u8 *mob = coll_hit_moby_us[0];

        if (mob != 0) {
            if (mob == *(u8 **)(st + 0x3C)) {
                *(vu0_v4 *)(self + 0x10) = f.p;
                return;
            }
            if (*(s16 *)(mob + 0xAA) != 0x4E) {
                func_003CF790(self + 0x10, 0, *(u8 **)(st + 0x3C), &f.q, 0.5f);
            }
            blast_pieces_spawn_us(self, zero_vector_us_l01, 0, 0.0f, 0.0f, 0, 2, 0xA, 0.0f, 0.0f, 9.0f, 0.666f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            func_0039FE80(0, 0, self);
            func_003BD360(self);
        } else {
            blast_pieces_spawn_us(self, zero_vector_us_l01, 0, 0.0f, 0.0f, 0, 2, 8, 0.0f, 0.0f, 9.0f, 0.5f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            func_0039FE80(0, 0, self);
            func_003BD360(self);
        }
    } else {
        *(vu0_v4 *)(self + 0x10) = f.p;
    }
}
/* localdecomp:end func_L01_003034C0 */
