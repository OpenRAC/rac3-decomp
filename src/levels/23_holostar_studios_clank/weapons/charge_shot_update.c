#include "common.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L23_003099D0 */
/* vec_add_ab/vec_add_ba that also return the sum in its VU0 register, so that the caller stores it a
 * second time with a plain vu0_q assignment, which the compiler emits as its own sqc2 (and may put in
 * a delay slot, as retail's 0x30A1DC bc1t slot has it). The same helper is file-local in
 * L24_0034ED28.c (vadd1_ab/ba_34ED28) and L24_0034E6F8.c (vaddto_q_34E6F8); it belongs in
 * include/vu0.h once this function lands. */
static __inline__ vu0_q vec_add_ab_q(void *dest, void *a, void *b) {
    vu0_q vec_a, vec_b, sum;
    __asm__("lqc2 %0, %1" : "=j"(vec_a) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(vec_b) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "j"(vec_a), "j"(vec_b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(sum));
    return sum;
}
static __inline__ vu0_q vec_add_ba_q(void *dest, void *a, void *b) {
    vu0_q vec_a, vec_b, sum;
    __asm__("lqc2 %0, %1" : "=j"(vec_b) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(vec_a) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "j"(vec_a), "j"(vec_b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(sum));
    return sum;
}
typedef int u128_t __attribute__((mode(TI)));
extern s32 D_L23_001DC5F4;
extern s32 D_L23_001DC5F8;
extern void func_003C2880(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_99D0;
typedef struct {
    V4_99D0 vel;
    s32 charge_frames;
    s32 flight_frames;
    u8 pad18[0x2C - 0x18];
    s16 light;
    s16 charge_requested;
    u8 pad30[0x40 - 0x30];
    s16 variant;
} Vars_99D0;
typedef struct {
    f32 x0;
    f32 x4;
    u8 pad8[8];
    V4_99D0 pos;
} Fx_99D0;
extern struct Hero D_001A4BE0;
extern s32 D_L23_001DC5F0;
extern f32 D_L23_001DC5EC;
extern u8 D_L23_001D6160;
typedef struct { u8 on; u8 pad1[3]; s32 color; long x8; } S6170_99D0;
extern S6170_99D0 D_L23_001D6170 __attribute__((section(".sdata")));
extern s32 D_L23_001DEC40;
extern Fx_99D0 D_L23_001EFE00[];
extern u8 D_L23_001EC800[];
extern u8 *D_L23_0021ED58[];
extern struct { u8 pad[0x140]; f32 x140; f32 x144; } D_L23_001E1880;
__asm__(".extern D_L23_001DC5F0, 4");
__asm__(".extern D_L23_001DC5EC, 4");
__asm__(".extern D_L23_001DC5F4, 4");
__asm__(".extern D_L23_001DC5F8, 4");
__asm__(".extern D_L23_001D6160, 16");
__asm__(".extern D_L23_001D6170, 16");
__asm__(".extern D_L23_001DEC40, 16");
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L23_00449BD8(s32, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L01_004713C8(u128_t *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_00424B88(void *, s32, f32, f32);
extern void func_L01_00424D88(s32);
extern void func_003A4F28(s32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L01_00447718(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L23_00448CD8(void *, int, int, int, float);
extern void func_00382580(void *, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_L23_004450E0(void *, s32, s32, s32, s32, f32, f32);

/* Update of the class 0x5F3 shot. In state 0 it charges while its owner keeps requesting it,
   drawing particles inwards and growing its light, and is launched along the hero's yaw once the
   requests stop. In state 1 it flies for up to 42 frames, damaging what it passes and leaving a
   trail, then is removed. */
void func_L23_003099D0(u8 *moby) {
    Vars_99D0 *vars = *(Vars_99D0 **)(moby + 0x68);
    s32 *slot = (*(u8 **)(moby + 0xB8) == (u8 *)D_001A4BE0.hero_moby) ? &D_L23_001DC5F4 : &D_L23_001DC5F8;
    V4_99D0 v90;
    union {
        f32 lane[4];
        u128_t bits;
        vu0_q q;
    } vA0 __attribute__((aligned(16)));
    f32 vB0[4] __attribute__((aligned(16)));
    f32 charge_amount, angle;
    s32 i, j, k;

    switch (moby[0x20]) {
    case 0:
        if (vars->charge_requested != 0) {
            if (D_001A4BE0.body_kind != 2 && vars->variant != 0) {
                goto off;
            }
            if (vars->charge_frames == 0 && slot == &D_L23_001DC5F8) {
                D_L23_001D6170.on = 1;
                D_L23_001D6170.color = 0xFFFF00;
            }
            {
            s32 n = vars->charge_frames + 1;
            charge_amount = n * 0.039473683f;
            vars->charge_frames = n;
            }
            if (1.0f < charge_amount) {
                charge_amount = 1.0f;
            }
            charge_amount = charge_amount * (charge_amount * (vars->variant ? 15.0f : 10.0f));
            for (i = 0; i < (s32)charge_amount; i++) {
                s32 lo, g, r;
                vA0.bits = 0;
                vA0.lane[0] = func_003824E0(-1.0f, 1.0f);
                vA0.lane[1] = func_003824E0(-1.0f, 1.0f);
                vA0.lane[2] = func_003824E0(-1.0f, 1.0f);
                *(u128_t *)&v90 = vA0.bits;
                if (vars->variant) {
                    lo = 0x4F;
                    g = 0xAF;
                    r = 0xFF;
                } else {
                    lo = 0x6F;
                    g = 0x1F;
                    r = 0xF;
                }
                g = func_00382498(lo, g);
                r = func_00382498(lo, r);
                if (r >= 0x100) {
                    r = 0xFF;
                }
                if (g >= 0x100) {
                    g = 0xFF;
                }
                func_0038CF68(&v90, &v90, func_003824E0(15.0f, 30.0f));
                vA0.q = vec_add_ab_q(&v90, &v90, (V4_99D0 *)(moby + 0x10));
                { u32 c = 0x7F000000 | (g << 8); func_L23_00449BD8((r << 16) | c | lo, &v90, moby); }
            }
            *(u128_t *)&v90 = *(u128_t *)(moby + 0x10);
            for (j = 3; j >= 0; j--) {
                s32 g;
                Fx_99D0 *e;
                angle = func_0038D160(D_001A4BE0.pos.x - D_L23_001E1880.x140, D_001A4BE0.pos.y - D_L23_001E1880.x144);
                func_L01_00443A18(1.0f, 2.0f);
                vA0.lane[0] = v90.x + func_003824E0(-0.45f, 0.45f);
                vA0.lane[1] = v90.y + func_003824E0(-0.45f, 0.45f);
                vA0.lane[2] = v90.z + func_003824E0(-0.45f, 0.45f);
                angle = func_0038DAB8(angle, func_L01_00443A18(0.0f, -6.2831855f));
                vB0[0] = func_0038D098(angle) * 0.015000001f;
                vB0[1] = func_0038D0B0(angle) * 0.015000001f;
                vB0[2] = 0.0f;
                g = (func_00382498(10, 30) * 5 + 2) / 6;
                e = (Fx_99D0 *)func_L01_004713C8(&vA0.bits, vB0, g, 0x804020, func_00382498(-2, -4), 0x7F, 0, 168000.0f, 105000.0f, 0.00080000004f, 0);
                if (e) {
                    ((u8 *)e)[2] = *D_L23_0021ED58[23];
                }
            }
            if (vars->charge_frames < 50) {
                s32 n, r;
                n = D_L23_001D6170.color;
                r = (u32)n >> 24;
                if (D_L23_001D6170.x8 == 0 && r == 0xFF) {
                    r = 0x25;
                }
                if (r++ >= 0x24) {
                    r = 0x25;
                }
                D_L23_001D6170.x8 = 0x1F00000042L;
                D_L23_001D6170.color = (n & 0xFFFF00) | (r << 24);
            } else {
                D_L23_001D6170.color = D_L23_001D6170.color | 0xFF000000;
            }
            if (vars->light != -1) {
                s32 n, r, g;
                f32 f20, radius, size;
                Fx_99D0 *e;
                D_L23_001EFE00[vars->light].pos.x = ((V4_99D0 *)(moby + 0x10))->x;
                D_L23_001EFE00[vars->light].pos.y = ((V4_99D0 *)(moby + 0x10))->y;
                D_L23_001EFE00[vars->light].pos.z = ((V4_99D0 *)(moby + 0x10))->z;
                n = vars->charge_frames;
                if (!(n < 51)) {
                    n = 50;
                }
                if (!(-1 < n)) {
                    n = 0;
                }
                D_L23_001EFE00[vars->light].pos.w = n * 7.0f / 50.0f;
                radius = vars->charge_frames / 25.333334f;
                if (1.0f < radius) {
                    radius = 1.0f;
                }
                {
                V4_99D0 *pp = &D_L23_001EFE00[vars->light].pos;
                r = func_00382498(15, 47) & 0xFF;
                g = func_00382498(47, 63) & 0xFF;
                func_L23_004450E0(pp, r, g, func_00382498(63, 127) & 0xFF, 17, radius * 4.0f * 210000.0f, 0.0f);
                }
                D_L23_001EFE00[vars->light].x0 = func_003824E0(D_L23_001EFE00[vars->light].x0 * 0.8f,
                                                         D_L23_001EFE00[vars->light].pos.w * 2 / 7.0f);
                size = D_L23_001EFE00[vars->light].x4 * 0.8f;
                f20 = D_L23_001EFE00[vars->light].x0;
                D_L23_001EFE00[vars->light].x4 = func_003824E0(f20 < size ? f20 : size, f20);
            } else if ((D_L23_001DEC40 & 3) == 0) {
                vars->light = func_L01_00424B88((V4_99D0 *)(moby + 0x10), 0, 0.0f, 0.0f);
            }
            goto clear;
        }
    off:
        D_L23_001D6160 = 0;
        D_L23_001D6170.on = 0;
        vars->charge_frames = 0;
        vars->vel.x = func_0038D098(D_001A4BE0.rot.z) * 1.0000001f;
        /* SN weights the store through self at the deeper loop level and keeps
           it in the original saved register. RAC2's trigger handler uses the same
           one-pass group to weight missing above fail in
           src/levels/00_aranos_tutorial/L00_003D54A8-f7-g8.c. */
        do {
            vars->vel.y = func_0038D0B0(D_001A4BE0.rot.z) * 1.0000001f;
            vars->vel.z = 0;
            moby[0x20] = 1;
            vars->flight_frames = 0;
        } while (0);
        goto clear;
    case 1:
    {
        f32 radius, size, trail_size;
        s32 n;
        Fx_99D0 *e;
        radius = vars->flight_frames * 1.0000001f * 0.5f + 1.3f;
        vars->flight_frames = vars->flight_frames + 1;
        size = radius + 3.5f;
        radius = radius * 0.5f;
        if (vars->light != -1) {
            D_L23_001EFE00[vars->light].pos.w *= 0.27999998f;
            if (D_L23_001EFE00[vars->light].pos.w < 0.0001f) {
                func_L01_00424D88(vars->light);
                vars->light = -1;
            }
        }
        if (vars->flight_frames < 43 && D_001A4BE0.body_kind == 2) {
            vA0.q = vec_add_ba_q(((V4_99D0 *)(moby + 0x10)), ((V4_99D0 *)(moby + 0x10)), &vars->vel);
            if (!(((V4_99D0 *)(moby + 0x10))->x < 2.0f) && !(1021.0f < ((V4_99D0 *)(moby + 0x10))->x) && !(((V4_99D0 *)(moby + 0x10))->y < 2.0f) && !(1021.0f < ((V4_99D0 *)(moby + 0x10))->y) &&
                !(((V4_99D0 *)(moby + 0x10))->z < 2.0f) && !(1021.0f < ((V4_99D0 *)(moby + 0x10))->z)) {
                goto ok;
            }
        }
        if (*(u8 **)(moby + 0xB8) == (u8 *)D_001A4BE0.hero_moby && D_L23_001DC5F0 != -1) {
            func_003A4F28(D_L23_001DC5F0);
            D_L23_001DC5F0 = -1;
        }
        func_003C2880(*slot);
        *slot = 0;
        goto end;
    ok:
                if (vars->variant) {
                    s32 hits, cr, cg, cb;
                    hits = func_003D4D00(((V4_99D0 *)(moby + 0x10)), 0x10, D_001A4BE0.hero_moby, 0, radius);
                    vA0.bits = *(u128_t *)(moby + 0x10);
                    func_L01_00447718(moby, &vA0, D_L23_001EC800, hits, 0, 0x10B0000, 2, 1, -1, D_L23_001DC5EC, 1.0f, 1.0f);
                    if (hits != 0 && (D_L23_001DEC40 & 1)) {
                        func_L01_003303B8(moby + 0x10, 0, 2, 2, 2, 5, 5, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    n = 42 - vars->flight_frames;
                    if (!(n < 5)) {
                        n = 4;
                    }
                    trail_size = size * 0.3f * 210000.0f;
                    cr = func_00382498(63, 127);
                    cg = func_00382498(47, 63);
                    cb = func_00382498(15, 47);
                    func_L23_00448CD8(moby, 0x4F000000 | (cr << 16) | (cg << 8) | cb, n, -1, trail_size);
                    func_00382580(&v90, size * 0.020000001f, size * 2 * 0.020000001f);
                    for (k = 0; k < 8; k++) {
                        s32 c;
                        func_0038CE20(&vA0, vars, -0.120000005f);
                        func_003C4C18(&vA0, 0.3f);
                        vA0.lane[2] += 0.120000005f;
                        c = func_00382468(2) ? 0x7FFF7F40 : 0x7FFFDF80;
                        e = (Fx_99D0 *)func_L01_00465738(((V4_99D0 *)(moby + 0x10)), &vA0, c, 0xFF0000, func_00382498(8, 17), 0, -1, -1, 0, 315000.0f);
                        if (e) {
                            *(f32 *)((u8 *)e + 0x2C) = 0.0024000001f;
                            ((u8 *)e)[2] = *D_L23_0021ED58[53];
                        }
                    }
                    goto clear;
                }
                {
                s32 hits;
                hits = func_003D4D00(((V4_99D0 *)(moby + 0x10)), 0x10, *(void **)(moby + 0xB8), 0, radius);
                vA0.bits = *(u128_t *)(moby + 0x10);
                func_L01_00447718(moby, &vA0, D_L23_001EC800, hits, 0, 0x10B0007, 2, 1, -1, D_L23_001DC5EC, 1.0f, 1.0f);
                if (hits != 0 && (D_L23_001DEC40 & 1)) {
                    func_L01_003303B8(moby + 0x10, 0, 2, 2, 2, 5, 5, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                func_00382580(&v90, size * 0.020000001f, size * 2 * 0.020000001f);
                }
                goto clear;
    }
    default:
        goto clear;
    }
clear:
    vars->charge_requested = 0;
end:;
}
/* localdecomp:end func_L23_003099D0 */
