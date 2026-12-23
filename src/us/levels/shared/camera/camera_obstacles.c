#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E8360 (src/levels/shared/L01_003E5700.c). */
#include "common.h"

/* localdecomp:start func_L01_003E64E0 */
#include "vu0.h"

typedef int q128_003E8360 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003E8360;

typedef struct {
    u8 pad0[0x10];
    V_003E8360 pos; /* 0x10 */
    u8 *p20;
    struct { u8 pad[0x10]; s32 w10; } *p24; /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 w98; /* 0x98 */
    u8 pad9C[0xAA - 0x9C];
    s16 hAA; /* 0xAA */
} M_003E8360;

typedef struct {
    u8 pad0[0x50];
    V_003E8360 pos; /* 0x50 */
} C_003E8360;

typedef struct {
    V_003E8360 v; /* 0x00 */
    u8 pad10[0x2C - 0x10];
    f32 f2C; /* 0x2C */
} D_003E8360_003E8360;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    s16 pad36;
    s16 pad38;
    s16 h3A;
    u8 pad3C[0x4C - 0x3C];
    s16 h4C;
    s16 h4E;
} E_003E8360;

typedef struct {
    u8 pad0[0x60];
    C_003E8360 c;  /* 0x60 */
    u8 padC0[0x180 - 0xC0];
    D_003E8360_003E8360 d;  /* 0x180 */
    u8 pad1B0[0x210 - 0x1B0];
    E_003E8360 e;  /* 0x210 */
} B_003E8360;

typedef struct {
    u8 pad0[0x30];
    V_003E8360 pos; /* 0x30 */
    u8 pad40[0x70 - 0x40];
    B_003E8360 *base; /* 0x70 */
    u8 pad74[0x94 - 0x74];
    s32 idx; /* 0x94 */
} S_003E8360;

typedef struct {
    u8 pad0[0x80];
    V_003E8360 v80; /* 0x80 */
    u8 pad90[0xF0 - 0x90];
    void *pF0; /* 0xF0 */
    u8 padF4[0x100 - 0xF4];
    s32 w100; /* 0x100 */
    u8 pad104[0x11C - 0x104];
    s32 w11C; /* 0x11C */
    u8 pad120[0x12B - 0x120];
    u8 b12B; /* 0x12B */
    u8 pad12C[0x134 - 0x12C];
    struct { u8 pad[0x100]; f32 f100; f32 f104; } *p134; /* 0x134 */
} R_003E8360;

typedef struct {
    u8 pad0[0x20];
    V_003E8360 v20; /* 0x80 */
    V_003E8360 v30; /* 0x90 */
} T_003E8360;

typedef struct {
    u8 pad0[0x54];
    struct { u8 pad[0x86]; s16 h86; } *p54; /* 0x54 */
    u8 pad58[0x60 - 0x58];
    T_003E8360 t;   /* 0x60 */
    u8 padA0[0x150 - 0xA0];
    R_003E8360 r;   /* 0x150 */
    u8 pad290[0x454 - 0x290];
    s32 w454;       /* 0x454 */
    u8 pad458[0x460 - 0x458];
} P_003E8360;

extern u8 D_L01_001E2AC0_003E64E0[];
extern s32 D_L01_001DF890_003E64E0[] __attribute__((section(".sdata")));
extern M_003E8360 *D_L01_001EEB00_003E64E0[];
extern M_003E8360 *D_L01_002A4240_003E64E0[];
extern vu0_v4 D_L01_001EAAA0_003E64E0;
extern f32 D_L01_001DF6C0_003E64E0 __attribute__((section(".sdata")));
extern s32 D_L01_001D7BE0_003E64E0;
extern s32 D_001A5EF8_003E64E0[];
__asm__(".extern D_L01_001DF6C0_003E64E0, 4");
__asm__(".extern D_L01_001D7BE0_003E64E0, 4");

extern void func_003886C0(void *, void *, void *, f32);
extern s32 func_003CF790(void *, s32, void *, void *, f32);
extern void camera_set_arm_sweep(s32, f32, f32, f32);
extern s32 moby_damageable(char *);
extern f32 func_00388730(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388990(f32);
extern void func_00388758(void *, void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern s32 camera_arm_sweep_us(u8 *);
extern s32 camera_obstacle_none(void *);
extern s32 camera_end_sphere(void *);
extern s32 func_003883C8(void *);
extern f32 func_003BE6A8(f32, f32, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 point_in_camera_collider(void *);
extern void camera_reset_follow(s32, s32);
extern f32 func_00388770(void *);

void func_L01_003E64E0(u8 *a0) {
    S_003E8360 *self = (S_003E8360 *)a0;
    V_003E8360 v0;
    V_003E8360 v10;
    V_003E8360 v20;
    V_003E8360 v30;
    V_003E8360 v40;
    P_003E8360 *p = &((P_003E8360 *)D_L01_001E2AC0_003E64E0)[self->idx];
    B_003E8360 *base = self->base;
    R_003E8360 *r = &p->r;
    C_003E8360 *c = &base->c;
    E_003E8360 *e;
    D_003E8360_003E8360 *d = &base->d;
    T_003E8360 *t;
    f32 len;
    s32 flag = 0;
    s32 nsaved = 0;
    s32 n;
    s32 i;
    s32 j;
    f32 x;
    s32 set;
    f32 dist;

    e = &base->e;
    t = &p->t;
    len = d->f2C - e->f30 + 1.5f;

    func_003886C0(&v0, &c->pos, p, 0.5f);
    n = func_003CF790(&v0, 1, r->pF0, 0, len * 0.5f);
    if (n > 0) {
        for (i = 0; i < n; i++) {
            M_003E8360 *m = D_L01_001EEB00_003E64E0[i];
            if (m->hAA == 0x191F || m->hAA == 0x1920) {
                camera_set_arm_sweep(self->idx, -1.0f, -1.0f, D_L01_001DF6C0_003E64E0);
            }
            if (m->w98 != 0 && (!moby_damageable((char *)m) || m->hAA == 0xB6B)) {
                if (m->hAA != 0x477 && m->hAA != 0xB && m->hAA != 0x1AD6 && m->hAA != 0x1ADA &&
                    m->hAA != 0x1944 && m->hAA != 0x18DE && m->hAA != 0x1F89 && m->hAA != 0x1CAA &&
                    m->hAA != 0x109E && m->hAA != 0x109F) {
                    D_L01_002A4240_003E64E0[nsaved++] = m;
                    m->w98 = 0;
                } else {
                    vec_sub_ab(&v10, &m->pos, &c->pos);
                    func_003886E8(&v20, &t->v30, func_00388730(&t->v30, &v10));
                    vec_sub_ab(&v30, &v10, &v20);
                    func_00388830(&v30, &v30, 1.0f);
                    if (fabs_asm(1.5707964f - func_00388990(func_00388730(&v30, d) / (d->f2C - e->f30))) < 0.43633232f) {
                        func_00388758(&v40, d, &t->v30);
                        func_00388830(&v40, &v40, 1.0f);
                        if (func_00388730(&v40, &v10) > 0.0f) {
                            func_00389158(d, d, &t->v20, -0.017453292f);
                        } else {
                            func_00389158(d, d, &t->v20, 0.017453292f);
                        }
                    }
                }
            }
        }
    }

    if (e->h4E == 0) {
        if (camera_arm_sweep_us((u8 *)self)) {
            flag = 1;
        }
        if (camera_obstacle_none(self)) {
            flag = 1;
        }
    }
    if (camera_end_sphere(self)) {
        flag = 1;
    }
    x = d->f2C;
    if (x - e->f30 < 1.5f) {
        e->h34 = 2000;
        e->f30 = x - 1.5f;
    }
    if (p->p54 != 0 && (p->p54->h86 == 4 || p->p54->h86 == 0x51)) {
        if (p->w454 < 10) {
            e->h34 = 1700;
        }
    }
    if (e->h3A != 0 || (!flag && ((e->h34 > 0 && e->h34 < 2000) ||
                                 (r->p134->f100 < 0.3f && r->p134->f104 < 0.3f)))) {
        if (func_003883C8(&e->h34)) {
            e->h3A = 0;
        }
        if (e->h3A != 0) {
            if (func_003883C8(&e->h34)) {
                e->h3A = 0;
            }
        }
        e->f30 = func_003BE6A8(0.0f, e->f30, (f32)e->h34 / 2000.0f);
    } else {
        if (e->h34 >= 2001) {
            func_003883C8(&e->h34);
        } else {
            e->h34 = 2000;
        }
    }
    func_00388830(d, d, d->f2C - e->f30);

    set = 0;
    vec_add_ab(&v10, d, &c->pos);
    if (!(D_L01_001DF890_003E64E0[self->idx] & 0x20)) {
        D_L01_001DF890_003E64E0[self->idx] |= 0x20;
        set = 1;
    }
    if (r->w100 != 0x31 && D_L01_001D7BE0_003E64E0 == -1 && e->h4E == 0 &&
        func_003CE740(&c->pos, &v10, D_L01_001DF890_003E64E0[self->idx], r->pF0, 0) &&
        !point_in_camera_collider(&D_L01_001EAAA0_003E64E0)) {
        if (++e->h4C >= 30) {
            camera_reset_follow(self->idx, 1);
        }
    } else {
        e->h4C = 0;
    }

    vec_sub_ba(&v30, &self->pos, &v10);
    dist = func_00388770(&v30);
    vec_sub_ab(&v20, &self->pos, &c->pos);
    func_00388830(&v20, &v20, 1.0f);
    if ((30.0f < dist && p->w454 >= 9) ||
        (!r->b12B && (D_L01_001D7BE0_003E64E0 == -1 || D_001A5EF8_003E64E0[0] != 3) && r->w11C > 0 && func_00388730(&v20, &r->v80) > 0.0f && dist < 20.0f &&
         func_003CE740(&self->pos, &v10, D_L01_001DF890_003E64E0[self->idx], r->pF0, 0))) {
        camera_reset_follow(self->idx, 0);
    }
    if (set) {
        D_L01_001DF890_003E64E0[self->idx] &= ~0x20;
    }
    for (j = 0; j < nsaved; j++) {
        D_L01_002A4240_003E64E0[j]->w98 = D_L01_002A4240_003E64E0[j]->p24->w10;
    }
}
/* localdecomp:end func_L01_003E64E0 */
