#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
} ObjClass_0055E950;

typedef struct {
    u8 pad0[0x24];
    ObjClass_0055E950 *p24;
    u8 pad28[0x40];
    void *p68;
    u8 pad6C[0x2C];
    s32 w98;
} O_0055E798;

typedef struct { u8 pad0[3]; u8 b3; } P_0055E798;

extern void func_L01_00441FB8(u8 *, s32, s32);
extern s32 func_L39_0061B038(void *);
extern s32 func_003CF790(void *, s32, void *, void *, f32);

/* NTSC-U counterpart of func_L39_0055F3C0 (src/levels/shared/L39_0055E798.c). */
/* localdecomp:start func_L39_0055E950 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0055F3C0;
typedef struct G_0055F3C0 {
    u8 pad0[0x220];
    void *w220;
    u8 pad224[4];
    s32 w228;
    s32 w22C;
    s32 w230;
    s32 w234;
    s32 w238;
    f32 f23C;
    f32 f240;
    s32 w244;
    s32 w248;
    u8 pad24C[4];
    f32 f250;
    u8 pad254[8];
    f32 f25C;
} G_0055F3C0;
__asm__(".extern D_L39_0024B4F4, 4");
__asm__(".extern D_L39_0024B4F8_0055E950, 4");
__asm__(".extern D_L39_0024B4FC_0055E950, 4");
__asm__(".extern D_L39_0024B500_0055E950, 4");
__asm__(".extern D_L39_0024B504_0055E950, 4");
__asm__(".extern D_L39_0024B508_0055E950, 4");
extern s32 D_L39_0024B4F4;
extern s32 D_L39_0024B4F8_0055E950;
extern s32 D_L39_0024B4FC_0055E950;
extern s32 D_L39_0024B500_0055E950;
extern s32 D_L39_0024B504_0055E950;
extern s32 D_L39_0024B508_0055E950;
extern V_0055F3C0 *D_L39_0025F858 __attribute__((section(".data")));
extern V_0055F3C0 D_L39_0025F860;
extern u8 D_L39_004998A0[];

void func_L39_0055E950(O_0055E798 *self) {
    extern s32 func_00388398(void *);
    extern void func_003BD9A0(void *, s32, void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_003886E8(f32 *, void *, f32);
    extern f32 func_003887C8(void *, void *);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern s32 func_L39_0055CD80(void *);
    extern u8 *func_L39_00561248(s32, vu0_q *, vu0_q *, s32, s32, f32, s32, f32, s32, f32);
    extern char *func_L39_00564BD8(char *, void *, void *, s32, s32, f32, f32, f32);
    G_0055F3C0 *g = (G_0055F3C0 *)self->p68;
    P_0055E798 *q;
    s32 lim;
    V_0055F3C0 m[4];
    V_0055F3C0 a40;
    V_0055F3C0 a50;
    V_0055F3C0 dir;
    V_0055F3C0 t70;
    V_0055F3C0 *tgt;
    P_0055E798 *e;
    s32 n;
    s32 c7;
    s32 c8;

    if (func_00388398(&g->w228) == 0) {
        return;
    }
    if (g->w220 == 0) {
        return;
    }
    func_L01_00441FB8((u8 *)self, 5, -1);
    func_003BD9A0(self, 1, m);
    func_00388830(&a50, &m[1], -2.0f);
    vec_add_ab(&a50, &a50, &m[3]);
    func_00388830(&a40, &m[1], -120.0f);
    vec_add_ab(&a40, &a40, &m[3]);
    self->w98 = 0;
    if (func_003CF790(&m[3], 1, 0, 0, 1.5f) != 0 && (tgt = D_L39_0025F858) != 0 && tgt == g->w220) {
        qzero(&t70);
        t70.x = tgt->x * 0.0009765625f;
        t70.y = tgt->y * 0.0009765625f;
        t70.z = tgt->z * 0.0009765625f;
        vec_sub_ab(&dir, &t70, &m[3]);
    } else if (func_003CE740(&a50, &a40, 0, 0, 0) != 0) {
        vec_sub_ba(&dir, &D_L39_0025F860, &m[3]);
        q = 0;
        e = (P_0055E798 *)func_L39_0061B038(g->w220);
        if (e != 0) {
            if ((e->b3 & 0xF) == 0) {
                q = e;
            }
        }
        if (q != 0) {
            u8 *c = (u8 *)q + 0x19E4;
            u32 w1;
            if (*c == 0) {
                w1 = 0;
            } else {
                s32 cn = *c;
                u8 *d = (u8 *)&t70;
                s32 n1 = cn + 1;
                s32 k = ((u32)c - cn) & 7;
                s32 i;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L39_004998A0[n1 + ((k + i) & 7) * 255];
                }
                ((u32 *)&t70)[0] ^= (u32)c;
                ((u32 *)&t70)[1] ^= ((u32 *)&t70)[0];
                w1 = ((u32 *)&t70)[1];
            }
            if ((w1 ^ 0x37) == 0) {
                f32 fd = func_003887C8(&a50, (u8 *)q + 0xA0);
                func_003886E8(&t70.x, (u8 *)q + 0x20, fd / (g->f23C * 0.016666668f) * 0.050000004f);
                vec_add_ba(&t70, &D_L39_0025F860, &t70);
                vec_sub_ab(&dir, &t70, &m[3]);
            }
        }
    } else {
        vec_sub_ab(&dir, &a40, &m[3]);
    }
    func_00388830(&dir, &dir, g->f23C * 0.016666668f);
    self->w98 = self->p24->w10;
    if (g->w230 != 0) {
        lim = g->w248;
        if (func_L39_0055CD80(g->w220) != 0) {
            n = (s32)(g->f25C / g->f23C * 60.0f) + 20;
        } else {
            n = (s32)(g->f250 / g->f23C * 60.0f) + 10;
        }
        func_L39_00561248((s32)self, (vu0_q *)&m[3], (vu0_q *)&dir, g->w234, 0x80FFFFFF, 3.0f, (s32)g->w220,
                          (f32)g->w244 * 0.017453292f * 0.016666668f, lim < n ? n : lim, g->f240);
    } else {
        c7 = D_L39_0024B4F4;
        c8 = D_L39_0024B500_0055E950;
        if (g->w22C == 0) {
            c7 = D_L39_0024B4F8_0055E950;
            c8 = D_L39_0024B504_0055E950;
        } else if (g->w22C == 1) {
            c7 = D_L39_0024B4FC_0055E950;
            c8 = D_L39_0024B508_0055E950;
        }
        {
            f32 s = (f32)g->w234;
            t70 = m[3];
            func_L39_00564BD8((char *)self, &t70, &dir, c7, c8, s, 1.0f, 25.0f);
        }
    }
    g->w228 = g->w238;
}
/* localdecomp:end func_L39_0055E950 */
