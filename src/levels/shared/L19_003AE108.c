#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

typedef int Q __attribute__((mode(TI)));
typedef struct {u8 pad[0x30]; Q pos; u8 tail[0x40];} Rec;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0xC];
    s32 ids[8];
    u8 quads[0x80];
} P_003AD358;

/* declared by functions of L19_003ADE70.c, which this file was cut from */
extern Rec *D_L19_001DF800_003AC268;
extern u8 D_1A30B0[];
extern void func_L19_003AE108(void *);
extern void func_L19_003AE5A8(void *);
extern int func_L01_004561B8(void *);
extern void func_003A4F28(int);

/* localdecomp:start func_L19_003AE108 */
#include "vu0.h"
extern s32 D_L19_001DF240;
extern vu0_v4 D_L19_001E8E60;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* the path points: D_L19_001DF800_003AC268 (the file's Rec view, reached through lui) and here
 * the same table through $gp, as retail reads it once */
typedef struct {
    u8 pad[0x30];
    vu0_v4 pos;
    u8 tail[0x40];
} R_003AE108;
__asm__(".extern D_L19_001DF800, 4");
extern R_003AE108 *D_L19_001DF800;

typedef struct {
    s32 mode;
    s32 period;
    s32 x8;
    s32 xC;
    s32 center;
    s32 x14;
    s32 flags;
    s32 phase;
    s32 a0;
    s32 a1;
    s32 b0;
    s32 b1;
    u8 pad30[0x10];
    vu0_v4 target;
} P_003AE108;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x48];
    P_003AE108 *vars;
    u8 pad6C[0x84];
    f32 rot[3];
} M_003AE108;

/* bit 0 of the flags clear: the moby's own position follows the path */
static __inline__ s32 movespos_003AE108(P_003AE108 *p) {
    return !(*(u8 *)&p->flags & 1);
}

void func_L19_003AE108(void *arg) {
    M_003AE108 *o = arg;
    P_003AE108 *p = o->vars;
    vu0_v4 v[4];
    f32 t;
    s32 mode;

    t = (f32)((D_L19_001DF240 + p->phase) % p->period) / (f32)p->period;
    mode = p->mode;
    if (mode == 0) {
        t = func_0038D098((t - 0.5f) * 2.0f * 3.1415927f) * 0.5f + 0.5f;
        if (movespos_003AE108(p)) {
            vec_sub_ba(&v[0], &D_L19_001DF800_003AC268[p->a1].pos, &D_L19_001DF800_003AC268[p->a0].pos);
            func_0038CE20(&v[0], &v[0], t);
            vec_add_ab(&o->pos, &v[0], &D_L19_001DF800_003AC268[p->a0].pos);
        }
        if (!(p->flags & 2)) {
            vec_sub_ba(&v[0], &D_L19_001DF800_003AC268[p->b1].pos, &D_L19_001DF800_003AC268[p->b0].pos);
            func_0038CE20(&v[0], &v[0], t);
            vec_add_ab(&p->target, &v[0], &D_L19_001DF800_003AC268[p->b0].pos);
        }
        if (movespos_003AE108(p)) {
            vec_sub_ba(&v[0], &p->target, &o->pos);
            vec_sub_ab(&v[0], &o->pos, &v[0]);
            if (func_003D3CB0(&o->pos, &v[0], 2, o, 0)) {
                o->pos = D_L19_001E8E60;
            }
        }
    } else if (mode == 1) {
        f32 a = (t + t - 1.0f) * 3.1415927f;
        f32 s = func_0038D098(a);
        f32 c = func_0038D0B0(a);
        *(Q *)&v[0] = D_L19_001DF800_003AC268[p->center].pos;
        *(Q *)&v[1] = D_L19_001DF800_003AC268[p->a0].pos;
        *(Q *)&v[2] = D_L19_001DF800_003AC268[p->b0].pos;
        if (movespos_003AE108(p)) {
            vec_sub_ab(&v[3], &v[1], &v[0]);
            o->pos.x = v[0].x + (v[3].x * s - v[3].y * c);
            o->pos.y = v[0].y + (v[3].y * s + v[3].x * c);
        }
        if (!(p->flags & 2)) {
            vec_sub_ab(&v[3], &v[2], &v[0]);
            p->target.x = v[0].x + (v[3].x * s - v[3].y * c);
            p->target.y = v[0].y + (v[3].y * s + v[3].x * c);
        }
    } else if (mode == 2 || mode == 3) {
        if (func_L01_004561B8(o)) {
            vu0_v4 *pos = &o->pos;
            *(Q *)pos = D_L19_001DF800_003AC268[p->a0].pos;
            *(Q *)&p->target = D_L19_001DF800_003AC268[p->b0].pos;
            if (movespos_003AE108(p)) {
                vec_sub_ba(&v[0], &p->target, pos);
                vec_sub_ab(&v[0], pos, &v[0]);
                if (func_003D3CB0(pos, &v[0], 2, o, 0)) {
                    *pos = D_L19_001E8E60;
                }
            }
        }
    }
    if (!(p->flags & 4)) {
        o->rot[0] = -3.1415927f;
        o->rot[1] = -func_0038D160(func_0038CF38(&o->pos, &p->target), p->target.z - o->pos.z);
        if (func_L01_0040E570(&D_L19_001DF800_003AC268[p->a1].pos, &D_L19_001DF800_003AC268[p->a0].pos) > 0.0f) {
            R_003AE108 *r = D_L19_001DF800;
            o->rot[2] = func_0038D160(r[p->a0].pos.x - r[p->a1].pos.x, r[p->a0].pos.y - r[p->a1].pos.y);
        } else {
            o->rot[2] = func_0038D160(p->target.x - o->pos.x, p->target.y - o->pos.y);
        }
    }
}
/* localdecomp:end func_L19_003AE108 */

/* localdecomp:start func_L19_003AE5A8 */
#include "vu0.h"
__asm__(".extern D_L19_001DE5A8, 4");
extern f32 D_L19_001DE5A8;
__asm__(".extern D_L19_001DE5AC, 4");
extern f32 D_L19_001DE5AC;
__asm__(".extern D_L19_001DE5B0, 4");
extern f32 D_L19_001DE5B0;
__asm__(".extern D_L19_001DE5B8, 4");
extern s32 D_L19_001DE5B8;
extern f32 D_L19_001DE5B4;
__asm__(".extern D_L19_001DE5B4, 16");
extern s32 D_L19_001DE5B8_003AE5A8[2];
__asm__(".extern D_L19_001DE5B8_003AE5A8, 16");
extern s32 D_L19_001DE5C0;
__asm__(".extern D_L19_001DE5C0, 16");
extern s32 D_L19_001DE5C0_003AE5A8[2];
__asm__(".extern D_L19_001DE5C0_003AE5A8, 16");
extern u8 D_L19_001E1F40[];
extern s32 D_001A71A0[];
extern u8 D_001A3190[];
extern u8 D_001A30B0[];
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00446748(void *, void *, s32, f32);
extern u8 *func_00382348(s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L19_003AEC08(void);

/* the hero */
static __inline__ u8 *hero_003AE5A8(void) {
    return D_L19_001E1F40;
}

static __inline__ u8 *slotrec_003AE5A8(s32 i) {
    return D_001A30B0 + (i << 7);
}

void func_L19_003AE5A8(void *arg) {
    u8 *o = arg;
    u8 *s = *(u8 **)(o + 0x68);
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30[3];
    s32 hit;
    s32 slot;
    u8 *rec;
    f32 dist;

    if (o[0x20] == 3 && func_00382498(0, 0x19) < *(u16 *)(o + 0x96)) {
        vec_sub_ba(&v10, s + 0x60, o + 0x10);
        func_0038CF68(&v10, &v10, D_L19_001DE5A8);
        v10.x += func_003824E0(-D_L19_001DE5AC, D_L19_001DE5AC);
        v10.y += func_003824E0(-D_L19_001DE5AC, D_L19_001DE5AC);
        v10.z += func_003824E0(-D_L19_001DE5AC, D_L19_001DE5AC);
        v10.w = func_003824E0(D_L19_001DE5B0, D_L19_001DE5B4);
        func_0038CE20(&v20, &v10, 0.5f);
        v20.z -= 0.12133334f;
        func_L01_00463378(o + 0x10, &v10, &v20,
                          func_0038DBD8(D_L19_001DE5B8, D_L19_001DE5B8_003AE5A8[1], func_003824E0(0.0f, 1.0f)),
                          func_0038DBD8(D_L19_001DE5C0, D_L19_001DE5C0_003AE5A8[1], func_003824E0(0.0f, 1.0f)),
                          8, 0x11, 5, 0x1003C);
        slot = *(s32 *)(s + 8);
        if (slot != -1) {
            rec = D_001A30B0 + (slot << 7);
            if (*(u8 **)(rec + 0xDC) == o && rec[0xD0] != 0) {
                func_003A4F28(slot);
            }
        }
        *(s32 *)(s + 8) = -1;
        return;
    }
    hit = 0;
    dist = func_L01_0040E570(s + 0x40, D_L19_001E1F40 + 0x140);
    if (dist < 256.0f) {
        func_L01_00446748(v30, o, 0x110001, 10.0f);
        *(u16 *)((u8 *)v30 + 0x1A) = *(u16 *)(o + 0xAA);
        *(u128_t *)(s + 0x50) = *(u128_t *)(s + 0x60);
        if (func_003D3CB0(o + 0x10, s + 0x40, 0, o, o[0x20] != 3 ? (s32)v30 : 0) != 0) {
            *(u128_t *)(s + 0x60) = *(u128_t *)&D_L19_001E8E60;
            if (*(s32 *)((u8 *)&D_L19_001E8E60 - 8) == D_001A71A0[0] ||
                func_00382348(*(s32 *)((u8 *)&D_L19_001E8E60 - 8)) != 0) {
                hit = 1;
            }
        } else {
            *(u128_t *)(s + 0x60) = *(u128_t *)(s + 0x40);
        }
    } else {
        *(u128_t *)(s + 0x60) = *(u128_t *)(s + 0x40);
    }
    vec_sub_ba(&v10, s + 0x60, D_L19_001E1F40 + 0x140);
    if (*(s32 *)s != 3 && dist < 256.0f &&
        0.0f < *(f32 *)(hero_003AE5A8() + 0x160) * v10.x + *(f32 *)(hero_003AE5A8() + 0x164) * v10.y) {
        if (*(s32 *)s != 2) {
            qzero(&v20);
            func_L01_00466F50(s + 0x60, &v20, 0, -1.0f, 0.0f);
            if (dist < 128.0f) {
                vec_add_ab(&v30[0], s + 0x60, s + 0x50);
                func_0038CE20(&v30[0], &v30[0], 0.5f);
                func_L01_00466F50(&v30[0], &v20, 0, -1.0f, 0.0f);
            }
        }
        if (dist < 128.0f) {
            if (D_L19_001DF240 & 1) {
                qzero(&v20);
                v20.x = func_003824E0(-0.005f, 0.005f);
                v20.y = func_003824E0(-0.005f, 0.005f);
                qzero(&v30[0]);
                v20.z = 0.03f;
                v20.w = 0.1f;
                v30[0].x = v20.x * 0.5f;
                v30[0].y = v20.y * 0.5f;
                v30[0].z = 0.01f;
                v30[0].w = 0.4f;
                func_L01_00463378(s + 0x60, &v20, &v30[0], 0x75000000, 0x60404040, 4, 8, 8, -1);
            } else {
                qzero(&v20);
                v20.x = func_003824E0(-0.01f, 0.01f);
                v20.y = func_003824E0(-0.01f, 0.01f);
                qzero(&v30[0]);
                v20.z = 0.03f;
                v20.w = 0.1f;
                v30[0].x = v20.x * 0.5f;
                v30[0].y = v20.y * 0.5f;
                v30[0].z = 0.0f;
                v30[0].w = 0.2f;
                func_L01_00463378(s + 0x60, &v20, &v30[0], 0x7F0040FF, 0x40204060, 2, 5, 3, -1);
            }
        }
    }
    if (*(s32 *)(s + 8) < 0 || *(u8 **)(slotrec_003AE5A8(*(s32 *)(s + 8)) + 0xDC) != o) {
        *(s32 *)(s + 8) = func_003A52A0(0, 0xC, o);
    }
    if (*(s32 *)(s + 8) >= 0) {
        *(u128_t *)(D_001A3190 + (*(s32 *)(s + 8) << 7)) = *(u128_t *)(s + 0x60);
    }
    if (func_0038CAD0(s + 0x14) != 0 && hit != 0) {
        func_003A52A0(1, 0, o);
        *(s32 *)(s + 0x14) = 0x19;
    }
    func_L01_00404808((void *)func_L19_003AEC08, o);
}
/* localdecomp:end func_L19_003AE5A8 */
