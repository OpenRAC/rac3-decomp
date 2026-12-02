#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { s32 w0; f32 f4; } V_3B9940;
typedef struct {
    u8 pad0[0x10]; u128_t pos; u8 b20; u8 pad21[0xB]; f32 f2C; u8 b30; u8 pad31; u16 h32; u16 h34;
    u8 pad36[0x68 - 0x36]; V_3B9940 *vars;
} M_3B9940;
typedef struct { u8 pad0[0x20]; u8 a20[0x10]; u128_t pos; } E_3B9940;
typedef struct { u8 pad0[0x4C]; u32 w4C; } T_3B9940;
typedef struct {
    s32 id;
    f32 x4;
    s32 x8;
    f32 xC;
    u8 pad10[0x10];
    u8 x20[0x10];
} Vars_3BA3E8;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 pad20[0xC];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    Vars_3BA3E8 *vars;
    u8 pad6C[0x54];
    V4 m[3];
} Moby_3BA3E8;
typedef struct {
    u8 pad0[0x38];
    long x38;
    u8 pad40[0x24];
    void (*update)(void);
} Spawn_3B94C8;

/* localdecomp:start func_L23_003B94C8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern E_3B9940 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *D_L23_001E0014_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];
extern s32 D_L23_001DEC40;
extern s32 D_L23_001DE530;
__asm__(".extern D_L23_001DE530, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L23_003B9AC0();
extern void func_L01_00439880(void *, u16 *, s32 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern Spawn_3B94C8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void func_L01_002FFF00(void);
extern void func_L01_0044E820(void *, s32);
extern void func_003C2880(void *);

void func_L23_003B94C8(Moby_3BA3E8 *self)
{
    Vars_3BA3E8 *v = self->vars;
    u8 *t;
    f32 ang;
    V4 d;
    u16 id;
    s32 count;
    Spawn_3B94C8 *s;

    if (*(u8 *)((u8 *)self + 0x20) == 1) {
        u16 *p;
        E_3B9940 *m;
        u8 *e;

        t = (u8 *)func_L01_00447490(self, -1, 0);
        if (t != 0 && *(f32 *)(t + 0x2C) > 9.0f) {
            func_L01_004450F0(self, 2, -1);
        }
        p = D_L23_001D6764[v->id];
        while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[v->id])) {
            m = D_L23_001E001C + (*p & 0x7FFF);
            if (m == 0)
                break;
            e = D_L23_001E0014_3B9940 + ((*p & 0x7FFF) << 5);
            if (D_L23_0023A3C0[e[0x1D]] == 0x1D51) {
                if (fabs_asm(((V4 *)&m->pos)->z - ((V4 *)&self->pos)->z) > 0.01f) {
                    func_L01_004450F0(self, 2, -1);
                }
                if (((D_L23_001DEC40 >> 3) & 3) == 0) {
                    func_L01_00404808(func_L23_003B9AC0, self);
                    e[0x1E] |= 2;
                } else {
                    e[0x1E] &= ~2;
                }
            }
            p++;
        }
    }
    if (*(u8 *)((u8 *)self + 0x20) == 2) {
        u16 *p;
        u8 *e;

        func_L01_00439880(self, &id, &count);
        while (count > 0) {
            count--;
            ang = func_0038D160(((V4 *)&self->pos)->x - D_001A4BE0.pos.x, ((V4 *)&self->pos)->y - D_001A4BE0.pos.y);
            func_0038DAB8(ang, func_003824E0(-0.5235988f, 0.5235988f));
            d.x = func_0038D098(ang) * func_003824E0(0.3f, 0.50000006f);
            d.y = func_0038D0B0(ang) * func_003824E0(0.3f, 0.50000006f);
            d.z = 0.0f;
            d.w = 1.0f;
            s = func_L01_003F79D8(self, 2, *(s16 *)((u8 *)self + 0xAA), count, &self->pos, (u8 *)self + 0xF0, &d, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
            s->update = func_L01_002FFF00;
            func_L01_0044E820(s, D_L23_001DE530);
            s->x38 = *(long *)((u8 *)D_001A4BE0.hero_moby + 0x38);
        }
        p = D_L23_001D6764[v->id];
        while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[v->id])) {
            e = D_L23_001E0014 + ((*p & 0x7FFF) << 5);
            if (e == 0)
                break;
            if (D_L23_0023A3C0[e[0x1D]] == 0x1D51) {
                e[0x1E] |= 4;
                break;
            }
            p++;
        }
        func_003C2880(self);
    }
}
/* localdecomp:end func_L23_003B94C8 */

/* localdecomp:start func_L23_003B98A8 */
s32 func_L23_003B98A8(s32 index) {
    u16 *p = D_L23_001D6764[index];
    u8 *e;

    while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[index])) {
        e = D_L23_001E0014 + ((*p & 0x7FFF) << 5);
        if (e == 0)
            break;
        if (D_L23_0023A3C0[e[0x1D]] == 0x1D51)
            return 1;
        p++;
    }
    return 0;
}
/* localdecomp:end func_L23_003B98A8 */

/* localdecomp:start func_L23_003B9940 */
extern u8 *func_003C24B0(s32, s32);
extern u32 func_L01_0044E7D8(s32);
extern void func_L01_0044E820(void *, s32);
extern f32 func_0038CEA8(void *);
extern s32 D_001A71A0[];
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern E_3B9940 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *D_L23_001E0014_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern s16 D_L23_0023A3C0[];
extern T_3B9940 *D_L23_0023A1C0[];

void func_L23_003B9940(s32 arg0)
{
    M_3B9940 *o;
    V_3B9940 *v;
    u16 *p;
    E_3B9940 *m;
    u8 *e;

    o = (M_3B9940 *)func_003C24B0(0x1C23, 0x80);
    if (o == 0) {
        return;
    }
    v = o->vars;
    v->w0 = arg0;
    o->b20 = 1;
    o->b30 = 0xFF;
    o->h32 = 0xFF;
    func_L01_0044E820(o, func_L01_0044E7D8(D_001A71A0[0]));
    o->h34 |= 0x41;
    p = D_L23_001D6764[v->w0];
    while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[v->w0])) {
        m = D_L23_001E001C + (*p & 0x7FFF);
        if (m == 0) {
            break;
        }
        e = D_L23_001E0014_3B9940 + ((*p & 0x7FFF) << 5);
        p++;
        if (D_L23_0023A3C0[e[0x1D]] == 0x1D51) {
            o->pos = m->pos;
            v->f4 = func_0038CEA8(m->a20);
            o->f2C *= v->f4;
            D_L23_0023A1C0[e[0x1D]]->w4C = 0x80404080;
            return;
        }
    }
}
/* localdecomp:end func_L23_003B9940 */

/* localdecomp:start func_L23_003B9AC0 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern void func_003D9508(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
__asm__(".extern D_L23_001DE540, 8");
__asm__(".extern D_L23_001DE550, 4");
__asm__(".extern D_L23_001DE554, 4");
__asm__(".extern D_L23_001DE558, 4");
__asm__(".extern D_L23_001DEC40_3B9AC0, 4");
extern f32 D_L23_001DE540[2];
extern s32 D_L23_001DE550;
extern u32 D_L23_001DE554;
extern f32 D_L23_001DE558;
extern s32 D_L23_001DEC40_3B9AC0;

void func_L23_003B9AC0(void *arg0) {
    V4 v;
    f32 *p;
    f32 s;

    p = *(f32 **)((u8 *)arg0 + 0x68);
    if (p != 0) {
        s = 1.0f - (f32)(D_L23_001DEC40_3B9AC0 % 8 - 4) * 0.25f;
        func_0038CE20(&v, D_L23_001DE540, p[1]);
        vec_add_ba(&v, &v, (u8 *)arg0 + 0x10);
        func_003D9508(&v, D_L23_001DE550, D_L23_001DE554, 1, D_L23_001DE558 * s, 0.3f, 0.0f);
    }
}
/* localdecomp:end func_L23_003B9AC0 */

/* localdecomp:start func_L23_003B9B88 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct { u8 pad0[0x28]; u8 *x28; } Fx_003B9B88;
typedef struct { u8 pad0[0x20]; f32 x20; u8 pad24[4]; s32 x28; s32 x2C; } Snd_003B9B88;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 state;
    u8 pad21[3];
    u8 *x24;
    u8 pad28[4];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    Vars_3BA3E8 *vars;
    u8 pad6C[0x2A];
    u16 x96;
    s32 x98;
    u8 pad9C[0xC];
    u8 xA8;
    u8 padA9[0x17];
    V4 m[3];
} Moby_003B9B88;
/* vu0_s_003B9B88: a 128-bit struct with TImode, so its "m" operand is a TImode MEM (per-offset stack dependences) */
typedef struct { vu0_q q; } vu0_s_003B9B88;
/* vec_add_copy_003B9B88(): d = a + b, then cd = *cs through the register b was loaded into */
static __inline__ void vec_add_copy_003B9B88(void *d, void *a, void *b, void *cd, void *cs) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(y));
}
/* vec_sub_bq_003B9B88(): d = a - b, b loaded first through a TImode operand */
static __inline__ void vec_sub_bq_003B9B88(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003B9B88 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern struct Hero D_001A4BE0;
extern s32 D_L23_001DEC40;
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 16");
extern u8 D_L23_001FDA3C[];
__asm__(".extern D_L23_001FDA3C, 16");
extern Fx_003B9B88 *D_L23_001FB440[];
extern Snd_003B9B88 D_L23_001E1A40;
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern void func_L23_003BA3E8(Moby_3BA3E8 *);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A4FF8(u8 *, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_0044F450(void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_0013D3E0(void);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382468(s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L23_00453470(void *, void *, s32, s32, float, float, s32, float);

void func_L23_003B9B88(Moby_003B9B88 *self)
{
    vu0_v4 p0;
    vu0_v4 vel;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 tmp;
    vu0_v4 *pp;
    vu0_v4 *pq;
    Vars_3BA3E8 *v = self->vars;
    u8 *t;
    s32 i2;
    s32 i3;
    f32 r2;
    f32 r3;

    if (v->id < 0) {
        return;
    }
    switch (self->state) {
    case 0:
        func_L23_003BA3E8((Moby_3BA3E8 *)self);
        break;
    case 1:
        t = (u8 *)func_L01_00447490(self, -1, 0);
        if (t != 0) {
            if (D_L23_001DEC40 >= D_L23_001DE134 && *(f32 *)(t + 0x2C) > 3.0f) {
                func_003A4FF8(D_L23_001FB440[D_L23_001FDA3C[0]]->x28 + 0x20, 0x10, (s32)self, 0, 0x400);
                D_L23_001DE134 = D_L23_001DEC40 + 0x19;
                self->x34 &= ~0x10;
                vec_sub_ba(v->pad10, &self->pos, &D_001A4BE0.pos);
                func_0038CF68(v->pad10, v->pad10, 0.120000005f);
                ((V4 *)v->pad10)->z = -0.080000006f;
                func_L01_004450F0(self, 2, -1);
            }
            self->xA8 = 0xFF;
        }
        break;
    case 2:
        if (func_L01_004561B8(self) != 0) {
            v->x8 = func_003A4FF8(D_L23_001FB440[D_L23_001FDA3C[0]]->x28, 0x14, (s32)self, 0, 0x400);
            D_L23_001E1A40.x2C = 0;
            D_L23_001E1A40.x20 = 0.1f;
            D_L23_001E1A40.x28 = 0xFA;
        }
        func_003A52A0(0, 0, self);
        ((V4 *)v->pad10)->z += -0.004f;
        vec_add_ab(&self->pos, &self->pos, v->pad10);
        func_L01_0044F450(self, v->x20);
        r2 = self->scale * 3.5f / *(f32 *)(self->x24 + 0x24);
        for (i2 = 0; i2 < 8; i2++) {
            pp = &p0;
            qzero(&p0);
            p0.x = func_003824E0(-r2, r2);
            p0.y = -p0.x;
            func_0038D000(pp, pp, self->m);
            vec_add_ab(&p0, &p0, &self->pos);
            qzero(&vel);
            vel.x = func_L01_00443A18(0.0f, 0.020000001f);
            vel.y = func_L01_00443A18(0.0f, 0.020000001f);
            vel.z = func_003824E0(0.0f, 0.020000001f);
            vel.w = 1.5f;
            qzero(&c);
            c.w = func_003824E0(1.5f, 3.0f);
            func_L01_00463378(pp, &vel, &c, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((func_00382468(0x14) + 0x1E) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
        }
        if (((V4 *)&self->pos)->z <= v->x4) {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(self) != 0) {
            D_L23_001E1A40.x28 = 0x32;
            D_L23_001E1A40.x20 = 0.5f;
            ((V4 *)&self->pos)->z = v->x4;
            if (v->x8 >= 0) {
                func_003A4F28(v->x8);
                v->x8 = -1;
            }
        }
        r3 = self->scale * 3.5f / *(f32 *)(self->x24 + 0x24);
        pq = &p0;
        for (i3 = 0; i3 < 8; i3++) {
            qzero(&p0);
            p0.x = func_003824E0(-r3, r3);
            p0.y = -p0.x;
            p0.x += func_L01_00443A18(0.0f, 2.0f);
            p0.y += func_L01_00443A18(0.0f, 2.0f);
            func_0038D000(&p0, &p0, self->m);
            vec_add_copy_003B9B88(&p0, &p0, &self->pos, &tmp, &self->pos);
            p0.z = v->x4;
            vec_sub_bq_003B9B88(&vel, &p0, &tmp);
            vel.x = func_L01_00443A18(0.0f, 10.0f);
            vel.y = func_L01_00443A18(0.0f, 10.0f);
            vel.z = func_003824E0(1.0f, r3 * 4.0f);
            func_0038CF68(&vel, &vel, func_003824E0(0.020000001f, 0.080000006f) * 2.0f);
            qzero(&c);
            vel.w = 0.5f;
            c.w = func_003824E0(1.5f, 3.0f);
            func_L01_00463378(&p0, &vel, &c, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 0x11, ((func_00382468(0xA) + 0x14) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
            if (self->x96 < 4) {
                f32 z;

                d.x = func_L01_00443A18(0.020000001f, 0.080000006f) * 2.0f;
                d.y = func_L01_00443A18(0.020000001f, 0.080000006f) * 2.0f;
                d.z = func_003824E0(0.020000001f, 0.080000006f) * 2.0f;
                d.w = func_003824E0(1.5f, 3.0f) * 0.125f;
                z = v->x4 - 1.0f;
                func_L23_00453470(pq, &d, 0, 0x80606060, d.w, z, func_00382498(1, 2), 0.004f);
            }
        }
        if (self->x96 >= 0x22) {
            u16 *p;
            u8 *e;

            self->x98 = 0;
            self->x34 |= 0x43;
            p = D_L23_001D6764[v->id];
            while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[v->id])) {
                e = D_L23_001E0014 + ((*p & 0x7FFF) << 5);
                if (e == 0)
                    break;
                e[0x1E] |= 4;
                p++;
            }
        }
        break;
    }
    self->x96++;
}
/* localdecomp:end func_L23_003B9B88 */

/* localdecomp:start func_L23_003BA3E8 */
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 16");
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

void func_L23_003BA3E8(Moby_3BA3E8 *self)
{
    Vars_3BA3E8 *v = self->vars;
    E_3B9940 *e = 0;
    E_3B9940 *m;
    u16 *p;
    f32 s;

    p = D_L23_001D6764[v->id];
    while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[v->id])) {
        m = D_L23_001E001C + (*p & 0x7FFF);
        if (m == 0)
            break;
        if (D_L23_0023A3C0[(D_L23_001E0014_3B9940 + ((*p & 0x7FFF) << 5))[0x1D]] == 0x1CCE) {
            e = m;
            break;
        }
        p++;
    }
    if (func_0038CEA8(e) > func_0038CEA8(e->pad0 + 0x10))
        s = func_0038CEA8(e);
    else
        s = func_0038CEA8(e->pad0 + 0x10);
    v->xC = s;
    self->scale *= s;
    self->pos = e->pos;
    func_0038CF68(&self->m[0], e->pad0, 1.0f);
    func_0038CF68(&self->m[1], e->pad0 + 0x10, 1.0f);
    func_0038CF68(&self->m[2], e->a20, 1.0f);
    v->x8 = -1;
    v->x4 = 400.11f;
    self->x34 |= 0x110;
    D_L23_001DE134 = 0;
    func_L01_0044ED88(self, v->x20, 8, -1, v->id, -1, 7, 0);
    self->x34 |= 0x41;
    func_L01_004450F0(self, 1, -1);
}
/* localdecomp:end func_L23_003BA3E8 */

/* localdecomp:start func_L23_003BA5D8 */
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];

s32 func_L23_003BA5D8(s32 index) {
    u16 *p = D_L23_001D6764[index];
    u8 *e;

    while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[index])) {
        e = D_L23_001E0014 + ((*p & 0x7FFF) << 5);
        if (e == 0)
            break;
        if (D_L23_0023A3C0[e[0x1D]] == 0x1CCE)
            return 1;
        p++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BA5D8 */

/* localdecomp:start func_L23_003BA670 */
#include "vu0.h"
typedef struct { vu0_q q; } vu0_s_003BA670;
static __inline__ void vec_add_copy_003BA670(void *d, void *a, void *b, void *cd, void *cs) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(y));
}
static __inline__ void vec_sub_bq_003BA670(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003BA670 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern s32 D_L23_001DEC40_003BA670;
__asm__(".extern D_L23_001DEC40_003BA670, 4");
extern s32 D_L23_001DEC40;
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 16");
extern u8 D_L23_001FDA3C[];
__asm__(".extern D_L23_001FDA3C, 16");
extern u8 D_001A4BE0_003BA670[];
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern void func_L23_003BAEC8(); /* defined later in this file with its own Moby_3BA3E8 type: declared without a prototype */
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A4FF8(u8 *, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_0044F450(void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_0013D3E0(void);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382468(s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L23_00453470(void *, void *, s32, s32, float, float, s32, float);

void func_L23_003BA670(u8 *self)
{
    vu0_v4 p0;
    vu0_v4 vel;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 tmp;
    vu0_v4 *pp;
    vu0_v4 *pq;
    u8 *v = *(u8 **)(self + 0x68);
    u8 *t;
    s32 i2;
    s32 i3;
    f32 r2;
    f32 r3;

    if (*(s32 *)v < 0) {
        return;
    }
    switch (self[0x20]) {
    case 0:
        func_L23_003BAEC8(self);
        break;
    case 1:
        t = (u8 *)func_L01_00447490(self, -1, 0);
        if (t != 0) {
            if (D_L23_001DEC40_003BA670 >= D_L23_001DE134 && *(f32 *)(t + 0x2C) > 3.0f) {
                func_003A4FF8(D_L23_001FB440[D_L23_001FDA3C[0]]->x28 + 0x20, 0x10, (s32)self, 0, 0x400);
                {
                    u16 fl = *(u16 *)(self + 0x34);
                    D_L23_001DE134 = D_L23_001DEC40 + 0x19;
                    *(u16 *)(self + 0x34) = fl & ~0x10;
                }
                vec_sub_ba(v + 0x10, self + 0x10, D_001A4BE0_003BA670 + 0x80);
                func_0038CF68(v + 0x10, v + 0x10, 0.120000005f);
                *(f32 *)(v + 0x18) = -0.080000006f;
                func_L01_004450F0(self, 2, -1);
            }
            self[0xA8] = 0xFF;
        }
        break;
    case 2:
        if (func_L01_004561B8(self) != 0) {
            *(s32 *)(v + 8) = func_003A4FF8(D_L23_001FB440[D_L23_001FDA3C[0]]->x28, 0x14, (s32)self, 0, 0x400);
            D_L23_001E1A40.x2C = 0;
            D_L23_001E1A40.x20 = 0.1f;
            D_L23_001E1A40.x28 = 0xFA;
        }
        func_003A52A0(0, 0, self);
        *(f32 *)(v + 0x18) += -0.004f;
        vec_add_ab(self + 0x10, self + 0x10, v + 0x10);
        func_L01_0044F450(self, v + 0x20);
        r2 = *(f32 *)(self + 0x2C) * 3.5f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24);
        for (i2 = 0; i2 < 8; i2++) {
            pp = &p0;
            qzero(&p0);
            p0.y += func_003824E0(-r2, r2);
            func_0038D000(pp, pp, self + 0xC0);
            vec_add_ab(&p0, &p0, self + 0x10);
            qzero(&vel);
            vel.x = func_L01_00443A18(0.0f, 0.020000001f);
            vel.y = func_L01_00443A18(0.0f, 0.020000001f);
            vel.z = func_003824E0(0.0f, 0.020000001f);
            vel.w = 1.5f;
            qzero(&c);
            c.w = func_003824E0(1.5f, 3.0f);
            func_L01_00463378(pp, &vel, &c, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((func_00382468(0x14) + 0x1E) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
        }
        if (*(f32 *)(self + 0x18) <= *(f32 *)(v + 4)) {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(self) != 0) {
            D_L23_001E1A40.x28 = 0x32;
            D_L23_001E1A40.x20 = 0.5f;
            *(f32 *)(self + 0x18) = *(f32 *)(v + 4);
            if (*(s32 *)(v + 8) >= 0) {
                func_003A4F28(*(s32 *)(v + 8));
                *(s32 *)(v + 8) = -1;
            }
        }
        r3 = *(f32 *)(self + 0x2C) * 3.5f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24);
        pq = &p0;
        for (i3 = 0; i3 < 8; i3++) {
            qzero(&p0);
            p0.y = func_003824E0(-r3, r3);
            p0.x += func_L01_00443A18(0.0f, 2.0f);
            p0.y += func_L01_00443A18(0.0f, 2.0f);
            func_0038D000(&p0, &p0, self + 0xC0);
            vec_add_copy_003BA670(&p0, &p0, self + 0x10, &tmp, self + 0x10);
            p0.z = *(f32 *)(v + 4);
            vec_sub_bq_003BA670(&vel, &p0, &tmp);
            vel.x = func_L01_00443A18(0.0f, 10.0f);
            vel.y = func_L01_00443A18(0.0f, 10.0f);
            vel.z = func_003824E0(1.0f, r3 * 4.0f);
            func_0038CF68(&vel, &vel, func_003824E0(0.020000001f, 0.080000006f) * 2.0f);
            qzero(&c);
            vel.w = 0.5f;
            c.w = func_003824E0(1.5f, 3.0f);
            func_L01_00463378(&p0, &vel, &c, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 0x11, ((func_00382468(0xA) + 0x14) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
            if (*(u16 *)(self + 0x96) < 4) {
                f32 z;

                d.x = func_L01_00443A18(0.020000001f, 0.080000006f) * 2.0f;
                d.y = func_L01_00443A18(0.020000001f, 0.080000006f) * 2.0f;
                d.z = func_003824E0(0.020000001f, 0.080000006f) * 2.0f;
                d.w = func_003824E0(1.5f, 3.0f) * 0.125f;
                z = *(f32 *)(v + 4) - 1.0f;
                func_L23_00453470(pq, &d, 0, 0x80606060, d.w, z, func_00382498(1, 2), 0.004f);
            }
        }
        if (*(u16 *)(self + 0x96) >= 0x22) {
            u16 *p;
            u8 *e;
            u16 **list = D_L23_001D6764;

            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) |= 0x43;
            p = list[*(s32 *)v];
            while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[*(s32 *)v])) {
                e = D_L23_001E0014 + ((*p & 0x7FFF) << 5);
                if (e == 0)
                    break;
                e[0x1E] |= 4;
                p++;
            }
        }
        break;
    }
    (*(u16 *)(self + 0x96))++;
}
/* localdecomp:end func_L23_003BA670 */

/* localdecomp:start func_L23_003BAEC8 */
void func_L23_003BAEC8(Moby_3BA3E8 *self)
{
    Vars_3BA3E8 *v = self->vars;
    E_3B9940 *e = 0;
    E_3B9940 *m;
    u16 *p;
    f32 s;

    p = D_L23_001D6764[v->id];
    while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[v->id])) {
        m = D_L23_001E001C + (*p & 0x7FFF);
        if (m == 0)
            break;
        if (D_L23_0023A3C0[(D_L23_001E0014_3B9940 + ((*p & 0x7FFF) << 5))[0x1D]] == 0x1CCF) {
            e = m;
            break;
        }
        p++;
    }
    if (func_0038CEA8(e) > func_0038CEA8(e->pad0 + 0x10))
        s = func_0038CEA8(e);
    else
        s = func_0038CEA8(e->pad0 + 0x10);
    v->xC = s;
    self->scale *= s;
    self->pos = e->pos;
    func_0038CF68(&self->m[0], e->pad0, 1.0f);
    func_0038CF68(&self->m[1], e->pad0 + 0x10, 1.0f);
    func_0038CF68(&self->m[2], e->a20, 1.0f);
    v->x8 = -1;
    v->x4 = 400.11f;
    self->x34 |= 0x110;
    D_L23_001DE134 = 0;
    func_L01_0044ED88(self, v->x20, 8, -1, v->id, -1, 7, 0);
    self->x34 |= 0x41;
    func_L01_004450F0(self, 1, -1);
}
/* localdecomp:end func_L23_003BAEC8 */

/* localdecomp:start func_L23_003BB0B8 */
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];

s32 func_L23_003BB0B8(s32 idx)
{
    u16 *p = D_L23_001D6764[idx];
    u8 *e;

    while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[idx])) {
        e = D_L23_001E0014 + ((*p & 0x7FFF) << 5);
        if (e == 0)
            break;
        if (D_L23_0023A3C0[e[0x1D]] == 0x1CCF)
            return 1;
        p++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BB0B8 */

/* localdecomp:start func_L23_003BB150 */
/* MATCH (file flags as is: L23_003B94C8.c) */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern E_3B9940 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *D_L23_001E0014_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];
extern V4 D_L23_001DE560[2] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE560, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L23_003BB700(u8 *m);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);

void func_L23_003BB150(Moby_3BA3E8 *self)
{
    Vars_3BA3E8 *v = self->vars;
    u8 *t;
    u16 *p;
    u16 *p2;
    E_3B9940 *m;
    u8 *e;
    f32 ang;
    V4 d;
    V4 r;
    V4 o;
    s32 i;

    if (*(u8 *)((u8 *)self + 0x20) == 1) {
        t = (u8 *)func_L01_00447490(self, -1, 0);
        if (t != 0 && *(f32 *)(t + 0x2C) > 9.0f) {
            func_L01_004450F0(self, 2, -1);
        }
        p = D_L23_001D6764[v->id];
        while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[v->id])) {
            m = D_L23_001E001C + (*p & 0x7FFF);
            if (m == 0)
                break;
            if (D_L23_0023A3C0[(D_L23_001E0014_3B9940 + ((*p & 0x7FFF) << 5))[0x1D]] == 0x1CF8 &&
                fabs_asm(((V4 *)&m->pos)->z - ((V4 *)&self->pos)->z) > 0.01f) {
                func_L01_004450F0(self, 2, -1);
            }
            p++;
        }
        func_L01_00404808(func_L23_003BB700, self);
    }
    if (*(u8 *)((u8 *)self + 0x20) == 2) {
        ang = func_0038D160(((V4 *)&self->pos)->x - D_001A4BE0.pos.x, ((V4 *)&self->pos)->y - D_001A4BE0.pos.y);
        d.x = func_0038D098(ang) * 0.3f;
        d.y = func_0038D0B0(ang) * 0.3f;
        d.z = 0.0f;
        d.w = 1.0f;
        func_L01_00451FE0(self, 0xFF, &d, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        p2 = D_L23_001D6764[v->id];
        while (p2 != 0 && ((s16)p2[-1] >= 0 || p2 == D_L23_001D6764[v->id])) {
            e = D_L23_001E0014 + ((*p2 & 0x7FFF) << 5);
            if (e == 0)
                break;
            if (D_L23_0023A3C0[e[0x1D]] == 0x1CF8) {
                e[0x1E] |= 4;
                break;
            }
            p2++;
        }
        for (i = 0; i < 2; i++) {
            qzero(&r);
            func_0038D000(&o, &D_L23_001DE560[i], self->m);
            func_0038CE20(&o, &o, v->x4);
            func_L02_003E2E38(self, &o, 5.0f, &r, 0x28, 0, 0, 0.40000004f, 2.0f, 10.0f, 1.0f);
        }
        func_003A52A0(0, 0, self);
        func_003C2880(self);
    }
}
/* localdecomp:end func_L23_003BB150 */

/* localdecomp:start func_L23_003BB510 */
extern u16 **D_L23_001D6764;
extern u8 *D_L23_001E0014;
extern s16 D_L23_0023A3C0[];

s32 func_L23_003BB510(s32 arg0) {
    u16 *p;
    u8 *e;

    p = D_L23_001D6764[arg0];
    while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[arg0])) {
        e = D_L23_001E0014 + ((*p & 0x7FFF) << 5);
        if (e == 0) {
            break;
        }
        if (D_L23_0023A3C0[e[0x1D]] == 0x1CF8) {
            return 1;
        }
        p++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BB510 */

/* localdecomp:start func_L23_003BB5A8 */
extern void func_003C48A8(void *, void *);

void func_L23_003BB5A8(s32 idx)
{
    M_3B9940 *o;
    V_3B9940 *v;
    u16 *p;
    E_3B9940 *m;
    u8 *e;

    o = (M_3B9940 *)func_003C24B0(0x1C2A, 0x80);
    if (o == 0) {
        return;
    }
    v = o->vars;
    v->w0 = idx;
    o->b20 = 1;
    o->b30 = 0xFF;
    o->h32 = 0xFF;
    func_L01_0044E820(o, func_L01_0044E7D8(D_001A71A0[0]));
    o->h34 |= 0x41;
    p = D_L23_001D6764[v->w0];
    while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[v->w0])) {
        m = D_L23_001E001C + (*p & 0x7FFF);
        if (m == 0) {
            break;
        }
        e = D_L23_001E0014_3B9940 + ((*p & 0x7FFF) << 5);
        if (D_L23_0023A3C0[e[0x1D]] == 0x1CF8) {
            o->pos = m->pos;
            v->f4 = func_0038CEA8(m->a20);
            o->f2C *= v->f4;
            func_003C48A8(m, (u8 *)o + 0xF0);
            return;
        }
        p++;
    }
}
/* localdecomp:end func_L23_003BB5A8 */

/* localdecomp:start func_L23_003BB700 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 x20;
    u8 pad21[0xB];
    f32 x2C;
    u8 x30;
    u8 pad31[0x37];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 x96;
    u8 pad98[0x12];
    s16 xAA;
} Moby_3BB7C8;
extern vu0_v4 D_L23_002BC900[];
extern s32 D_L23_001DE580;
extern s32 D_L23_001DE584;
extern f32 D_L23_001DE588;
__asm__(".extern D_L23_001DE580, 4");
__asm__(".extern D_L23_001DE584, 4");
__asm__(".extern D_L23_001DE588, 4");
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003D9508(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);

void func_L23_003BB700(u8 *m) {
    u8 *v = *(u8 **)(m + 0x68);
    vu0_v4 p;
    s32 i;
    if (v == 0) {
        return;
    }
    for (i = 0; i < 5; i++) {
        func_0038CE20(&p, &D_L23_002BC900[i], *(f32 *)(v + 4));
        func_0038D000(&p, &p, m + 0xC0);
        vec_add_ab(&p, &p, m + 0x10);
        func_003D9508(&p, D_L23_001DE580, D_L23_001DE584, 1, D_L23_001DE588, 0.3f, 0.0f);
    }
}
/* localdecomp:end func_L23_003BB700 */

/* localdecomp:start func_L23_003BB7C8 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern s32 D_L23_001DEC40;

Moby_3BB7C8 *func_L23_003BB7C8(s32 arg0, u128_t *pos, u128_t *arg2, f32 scale, s32 arg3, f32 arg5) {
    Moby_3BB7C8 *o;
    u8 *v;

    o = (Moby_3BB7C8 *)func_003C24B0(0x1C43, 0x80);
    if (o != 0) {
        o->x20 = 0;
        o->x30 = 0xFF;
        o->x2C = scale;
        v = o->vars;
        o->pos = *pos;
        *(u128_t *)(v + 0x40) = *arg2;
        *(s32 *)(v + 0x0) = arg0;
        *(s32 *)(v + 0x4) = D_L23_001DEC40 + 300;
        func_L01_00446748(v + 0x10, o, arg3, arg5);
        *(u16 *)(v + 0x2A) = o->xAA;
        *(u8 *)(v + 0x28) = 3;
        *(u8 *)(v + 0x29) = 3;
    }
    return o;
}
/* localdecomp:end func_L23_003BB7C8 */

/* localdecomp:start func_L23_003BB8A8 */
typedef struct { u8 pad0[0x18]; Moby_3BB7C8 *p18; } H_3BB8A8;
extern H_3BB8A8 D_L23_001E8780;
__asm__(".extern D_L23_001E8780, 16");
__asm__(".extern D_L23_001DE590, 4");
__asm__(".extern D_L23_001DE594, 4");
extern s32 D_L23_001DE590;
extern s32 D_L23_001DE594;
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern void *func_L01_00470668(void *, void *, s32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, s32, void *);
extern s32 func_003D4D00(void *, s32, f32, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_00404808(void *, void *);
void func_L23_003BBCB0(Moby_3BB7C8 *m);

void func_L23_003BB8A8(Moby_3BB7C8 *m)
{
    u8 *v = m->vars;
    V4 a;
    V4 b;
    V4 p;
    V4 w;
    s32 i;
    s32 j;
    s32 r1;
    s32 r2;
    s32 r3;
    f32 f;
    Moby_3BB7C8 *h;

    *(u128_t *)&a = m->pos;
    vec_add_ab(&b, &a, v + 0x40);
    if (m->x96 < 5) {
        for (i = 0; i < D_L23_001DE594; i++) {
            func_00382580(&p, m->x2C * 0.10000001f, m->x2C * 0.40000004f);
            vec_add_ab(&p, &p, v + 0x40);
            func_0038CE20(&p, &p, 0.8f);
            func_L01_00470668(&m->pos, &p, (func_00382498(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
        }
    }
    if (m->x96 < 2) {
        for (j = 0; j < D_L23_001DE590; j++) {
            p.x = func_0038D098(func_00382538()) * func_003824E0(0.0f, 0.40000004f);
            p.y = func_0038D0B0(func_00382538()) * func_003824E0(0.0f, 0.40000004f);
            p.z = 0.0f;
            vec_add_ab(&p, &p, v + 0x40);
            func_0038CE20(&p, &p, 0.3f);
            qzero(&w);
            w.z = 0.20000002f;
            p.w = m->x2C;
            w.w = m->x2C + m->x2C;
            r1 = func_00382498(4, 8);
            r2 = func_00382498(8, 0x11);
            r3 = func_00382498(7, 10);
            func_L01_00463378(&a, &p, &w, 0x60000030, 0x60101010, r1, r2, r3, -1);
        }
    }
    if (func_003D3CB0(&a, &b, 0, *(s32 *)v, v + 0x10) != 0 || func_003D4D00(&b, 0, 0.2f, *(s32 *)v, v + 0x10) != 0) {
        h = D_L23_001E8780.p18;
        if (h == 0 || h->xAA != 0x1B6A) {
            func_L01_003303B8((u8 *)&b, 1, 2, 0, 2, 0x14, 0, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003C2880(m);
            return;
        }
    } else {
        m->pos = *(u128_t *)&b;
    }
    m->x96++;
    if (*(s32 *)(v + 4) < D_L23_001DEC40) {
        func_003C2880(m);
    } else {
        func_L01_00404808(func_L23_003BBCB0, m);
    }
}
/* localdecomp:end func_L23_003BB8A8 */

/* localdecomp:start func_L23_003BBCB0 */
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040A8C0(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3,
                              f32 e, f32 f, f32 g);
__asm__(".extern D_L23_001DE598, 4");
__asm__(".extern D_L23_001DE59C, 4");
extern f32 D_L23_001DE598;
extern u32 D_L23_001DE59C;

void func_L23_003BBCB0(Moby_3BB7C8 *m)
{
    u128_t a;
    u128_t b;
    u8 *v;
    f32 ang;

    ang = (f32)(D_L23_001DEC40 % 50) / 50.0f * 6.2831855f - 1.5707964f;
    v = m->vars;
    func_003D9508(&m->pos, 0x67, 0x40003080, 1, m->x2C, 0.0f, ang);
    func_003D9508(&m->pos, 0x67, 0x40005080, 1, m->x2C * 1.2f, 0.0f, -ang);
    func_003D9508(&m->pos, 0x68, 0x80002080, 1, m->x2C * 0.4f, 0.0f, ang);
    func_003D9508(&m->pos, 7, 0x40008080, 1, m->x2C * 0.4f, 0.0f, ang);
    func_0038CF68(&a, v + 0x40, m->x2C);
    vec_add_ba(&a, &m->pos, &a);
    func_0038CF68(&b, v + 0x40, m->x2C * -4.0f * D_L23_001DE598);
    vec_add_ba(&b, &m->pos, &b);
    func_L01_0040A8C0(&b, &a, 0x69, 1, D_L23_001DE59C, D_L23_001DE59C, D_L23_001DE59C, D_L23_001DE59C,
                      m->x2C * D_L23_001DE598, 1.0f, 0.0f);
}
/* localdecomp:end func_L23_003BBCB0 */
