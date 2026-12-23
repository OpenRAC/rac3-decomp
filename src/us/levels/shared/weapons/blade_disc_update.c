/* NTSC-U counterpart of func_L01_00370A48 (src/levels/shared/L01_0036B670.c). */
#include "common.h"

/* localdecomp:start func_L01_0036FA78 */
extern u8 D_001A4C60[];
extern s32 D_L01_001DD9E0_0036FA78;
extern u8 *D_L01_001EEB00[];
extern u8 D_0014260F[];
extern s32 D_L01_001D673C;
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    u8 x80[0x368 - 0x80];
    s16 h368;
    u8 pad36A[0x16B0 - 0x36A];
    s32 i16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *p25C0;
    s32 i25C4;
} Hero_00370A48;
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} Row_00370A48;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x14];
} Probe_00370A48;
extern Hero_00370A48 D_001A4BE0_0036FA78;
typedef int Q_00370A48 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x18];
    u8 *hit;
    s32 w1C;
    Q_00370A48 pos;
    u8 pad30[0x10];
    vu0_v4 normal;
} Hit_00370A48;
extern Hit_00370A48 D_L01_001EAA80_0036FA78;
extern Row_00370A48 D_L01_002C5640_0036FA78[];
__asm__(".extern D_L01_001DFBC0_0036FA78, 4");
__asm__(".extern D_L01_001DD9E0_0036FA78, 4");
extern s32 D_L01_001DFBC0_0036FA78;
extern s32 D_L01_001DFBC0_00370A48;
extern u8 D_001A30B0[];
extern void func_00389158(void *, void *, void *, f32);
extern void func_003BF2F8(void *, void *, f32);
extern void func_00389118(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *dst, void *src, f32 s);
extern f32 func_00388770(void *);
extern s32 func_L01_004C7670(void);
extern void func_L01_004C6EC8(void *a, void *b);
extern void func_L01_004C41E8(void *a, void *b);
extern f32 func_00388730(void *a, void *b);
void func_L01_00370CD8(u8 *self, vu0_v4 *source);
void func_L01_00371430(u8 *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr);

typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    u8 x20[0x170 - 0x20];
    s32 i170;
    s32 i174;
    f32 f178;
    s32 i17C;
    u8 pad180[4];
    u8 *p184;
    s16 h188;
    s16 h18A;
    u8 pad18C[0x2C0 - 0x18C];
    s32 i2C0;
    s32 i2C4;
    f32 f2C8;
    u8 pad2CC[4];
    s32 i2D0;
    s32 i2D4;
    s32 i2D8;
    u8 *p2DC;
} Vars_00370A48;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    Vars_00370A48 *vars;
    u8 pad6C[0xAA - 0x6C];
    u16 hAA;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} Moby_00370A48;

void func_L01_0036FA78(Moby_00370A48 *m) {
    extern void *func_L01_0036F720(void *, void *, void *, s32, void *, s32, s32, f32);
    extern void func_00388E38(void *, void *);
    extern void func_003BF360(void *, void *);
    extern void func_L01_0044B1E0(void *, s32);
    extern u8 *func_0037E0B8(void *);
    extern s32 func_L01_004A6D20(u8 *, s32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void func_L01_004C4AD8(s32, void *, s32);
    extern void func_L01_004C74C0(void *, void *, s32);
    extern void func_L01_004C4190(void *, void *, f32);
    extern f32 func_L01_0040C018(void *, void *);
    extern void func_L01_00441FB8(void *, s32, s32);
    extern void func_L01_004C4928(s32);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern s32 func_003BF5E0(void *);
    extern void func_L01_0040C260(void *, void *, void *);
    extern s32 func_003CF790(void *, s32, f32, void *, void *);
    extern s32 func_L01_004C46A8(s32, void *);
    extern void func_L01_004C4640(s32, void *, s32);
    extern s32 func_0037E1D8(s32);
    extern void func_00388758(void *, void *, void *);
    extern void func_L01_00443628(void *, void *, s32, f32, void *);
    extern s32 func_003894E8(void *, f32);
    extern void func_L01_004026A0(void *, void *);
    extern void func_L01_00371240(void);
    extern void func_L01_00371128(void);
    extern void func_L01_0044B4B8(void *);
    extern void func_L01_0032FE90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                  s32, s32, s32, s32, s32);
    extern void func_L01_004C49E8(s32);
    extern void func_0039FB08(s32);
    extern void func_L01_004C4AB8(s32);
    extern void func_003BD360(u8 *);
    vu0_v4 q90;
    vu0_v4 rot;
    struct {
        vu0_v4 b, c, d, e;
    } L;
    vu0_v4 w;
    vu0_v4 d100;
    Vars_00370A48 *v = m->vars;
    u8 *r;
    u8 *e;
    s32 n;
    s32 count;
    s32 i;
    s32 j;
    s32 bit;
    f32 s;
    f32 len;
    f32 mag;
    f32 dist;
    f32 f;

    if (v->p184 == v->p2DC) {
        v->p184 = 0;
    }
    func_00389158(&m->vC0, &m->vC0, &m->vE0, 1.0471976f);
    func_00389158(&m->vD0, &m->vD0, &m->vE0, 1.0471976f);
    if (v->i2D4 > 0) {
        if (m->scale <= 0.035f) {
            m->scale = m->scale + 0.001f;
        }
    } else {
        if (m->scale <= 0.0225f) {
            m->scale = m->scale + 0.001f;
        }
    }
    s = 2.0f;
    if (v->h188 != 0) {
        s = -2.0f;
    }
    func_003BF2F8(&rot, &v->v10, s * 0.017453292f);
    func_00389118(&m->vC0, &m->vC0, &rot);
    func_00389118(&m->vD0, &m->vD0, &rot);
    func_00389118(&m->vE0, &m->vE0, &rot);
    switch (m->state) {
    case 0: {
        func_00388E38(&L.b, &m->vC0);
        func_003BF360(&L.b, &m->vF0);
        func_L01_0044B1E0(v->x20, 0);
        if (v->p184 != 0) {
            u8 *info = func_0037E0B8(v->p184);
            u8 *tgt = v->p184;
            if (tgt == 0 || tgt[0x20] == 0xFE || tgt[0x20] == 0xFD) {
                v->p184 = 0;
            } else if (*(u8 **)(tgt + 0x24) == 0 || (*(u8 **)(tgt + 0x24))[0x46] != 5 ||
                (*(unsigned long *)(tgt + 0x30) & ((unsigned long)0x8010 << 29)) != ((unsigned long)0x8000 << 29)) {
                v->p184 = 0;
            } else if (info == 0 || *(f32 *)info <= 0.0f) {
                v->p184 = 0;
            }
        }
        if (func_L01_004A6D20(m, v->i2D0) == 0) {
            v->i2D0 = func_0039FE80(0, 4, m);
        }
        q90 = m->pos;
        func_L01_004C4AD8(v->i2D8, v, 0);
        vec_add_ab(&m->pos, v, &m->pos);
        if (func_L01_004C7670() != 0) {
            func_L01_004C6EC8(&m->pos, &m->pos);
        }
        if (v->p184 != 0) {
            func_L01_004C74C0(&w, v->p184, 0);
            vec_sub_ab(&d100, &w, &m->pos);
            func_00388830(&d100, &d100, 0.1f);
            vec_add_ab(v, &d100, v);
            func_00388830(v, v, 0.35f);
        }
        if (v->p184 == 0 && v->i2D4 < 4 && D_001A4BE0_0036FA78.i25C4 != 0x1D &&
            D_001A4BE0_0036FA78.i16B0 == 0 && v->i170 < 38) {
            func_L01_004C4190(&m->pos, v, 0.00444444455f);
        }
        if (m->pos.x < 2.0f || 1021.0f < m->pos.x || m->pos.y < 2.0f ||
            1021.0f < m->pos.y || m->pos.z < 2.0f || 1021.0f < m->pos.z ||
            6561.0f < func_L01_0040C018(D_001A4C60, &m->pos)) {
            func_L01_00441FB8(m, 1, -1);
        }
        if (v->h18A >= 4 && v->i2D4 < 5) {
            if ((D_L01_001DFBC0_0036FA78 & 0xF) != (((s32)m >> 8) & 0xF)) {
                goto count;
            }
        } else {
            if (D_L01_001DD9E0_0036FA78 < 15) {
                goto count;
            }
            if ((D_L01_001DFBC0_00370A48 & 0xF) != (((s32)m >> 8) & 0xF)) {
                goto count;
            }
        }
        if (2500.0f < func_L01_0040C018(D_001A4C60, &m->pos)) {
            func_L01_00441FB8(m, 1, -1);
        }
    count:
        v->i170 = v->i170 + 1;
        func_L01_004C4928(v->i174);
        if (func_003CE740(&q90, &m->pos, 0, v->p2DC, 0) != 0) {
            w = *(vu0_v4 *)&D_L01_001EAA80_0036FA78.pos;
            if (v->i2D4 < 2 && D_L01_001EAA80_0036FA78.hit != 0 && D_L01_001EAA80_0036FA78.hit != ((u8 *)v->i174) &&
                D_L01_001EAA80_0036FA78.hit != D_001A4BE0_0036FA78.p25C0 &&
                ((D_L01_001EAA80_0036FA78.hit != 0 && *(u8 **)(D_L01_001EAA80_0036FA78.hit + 0x24) != 0 && (*(u8 **)(D_L01_001EAA80_0036FA78.hit + 0x24))[0x46] == 5) ||
                 func_003BF5E0(D_L01_001EAA80_0036FA78.hit) != 0)) {
                m->pos = *(vu0_v4 *)&D_L01_001EAA80_0036FA78.pos;
                m->state = 1;
            } else {
                if (v->i2D4 == 0) {
                    func_0039FE80(1, 0, m);
                    func_L01_0040C260(v, v, &D_L01_001EAA80_0036FA78.normal);
                } else if (v->i2D4 == 1) {
                    func_0039FE80(1, 0, m);
                    func_L01_0040C260(v, v, &D_L01_001EAA80_0036FA78.normal);
                    len = func_00388770(v);
                    n = func_003CF790(&m->pos, 1, 10.0f, D_001A4BE0_0036FA78.p25C0, 0);
                    for (i = 0; i < n; i++) {
                        u8 *t = D_L01_001EEB00[i];
                        u8 *r = func_0037E0B8(t);
                        if (t != D_001A4BE0_0036FA78.p25C0 && t != 0 && t[0x20] != 0xFE && t[0x20] != 0xFD &&
                            *(u8 **)(t + 0x24) != 0 && (*(u8 **)(t + 0x24))[0x46] == 5 &&
                            (*(u16 *)(t + 0x34) & 0x1000) && r != 0 && 0.0f < *(f32 *)r &&
                            !(*(u16 *)(t + 0x34) & 2)) {
                            vu0_v4 d110;
                            func_L01_004C74C0(&d100, t, 0);
                            vec_sub_ab(&d110, &d100, &m->pos);
                            func_00388830(v, &d110, len);
                            break;
                        }
                    }
                } else if (v->i2D4 >= 2) {
                    Hit_00370A48 *h = &D_L01_001EAA80_0036FA78;
                    if (h->hit == 0 || *(u8 **)(h->hit + 0x24) == 0 || (*(u8 **)(h->hit + 0x24))[0x46] != 5) {
                        func_0039FE80(1, 0, m);
                        func_L01_0040C260(v, v, &h->normal);
                    } else {
                        r = func_0037E0B8(h->hit);
                        if (r != 0) {
                            if (r[9] == 0) {
                                func_0039FE80(3, 0, m);
                            } else if (r[9] == 1) {
                                func_0039FE80(2, 0, m);
                            }
                        } else {
                            func_0039FE80(1, 0, m);
                        }
                    }
                    v->p2DC = D_L01_001EAA80_0036FA78.hit;
                    if (v->i2D4 >= 4 && D_L01_001DD9E0_0036FA78 < 15) {
                        d100 = v->v0;
                        mag = func_00388770(v);
                        d100.x = d100.x + func_0037E250(0.1f, 0.2f);
                        d100.y = d100.y + func_0037E250(0.1f, 0.2f);
                        d100.z = d100.z + func_0037E250(0.1f, 0.2f);
                        func_00388830(&d100, &d100, mag);
                        v->h18A = v->h18A + 1;
                        bit = 1 << ((v->h18A - 1) >> 1);
                        if (func_0037E1D8(bit) == 0) {
                            func_L01_0036F720((void *)v->i174, &m->pos, &d100, 0x10000, 0, v->h18A,
                                              (s32)D_L01_001EAA80_0036FA78.hit, (D_L01_002C5640_0036FA78 + D_0014260F[0])->damage);
                        }
                        if (func_0037E1D8(bit) != 0) {
                            func_L01_00441FB8(m, 1, -1);
                        }
                    }
                    dist = func_00388770(v);
                    count = func_003CF790(&m->pos, 1, 10.0f, D_001A4BE0_0036FA78.p25C0, 0);
                    for (j = 0; j < count; j++) {
                        u8 *t = D_L01_001EEB00[j];
                        u8 *r = func_0037E0B8(t);
                        if (t != D_001A4BE0_0036FA78.p25C0 && t != 0 && t[0x20] != 0xFE && t[0x20] != 0xFD &&
                            *(u8 **)(t + 0x24) != 0 && (*(u8 **)(t + 0x24))[0x46] == 5 &&
                            (*(u16 *)(t + 0x34) & 0x1000) &&
                            func_L01_004C46A8(v->i174, t) != 0 && r != 0 && 0.0f < *(f32 *)r &&
                            !(*(u16 *)(t + 0x34) & 2)) {
                            vu0_v4 d110;
                            func_L01_004C4640(v->i174, t, 500);
                            func_L01_004C74C0(&d100, t, 0);
                            vec_sub_ab(&d110, &d100, &m->pos);
                            func_00388830(v, &d110, dist);
                            v->p184 = 0;
                            break;
                        }
                    }
                }
                d100 = *(vu0_v4 *)&D_L01_001EAA80_0036FA78.pos;
                func_L01_00370CD8(m, &d100);
                m->vC0 = v->v0;
                func_00388830(&m->vC0, &m->vC0, 1.0f);
                func_00388758(&m->vE0, D_001A4BE0_0036FA78.p25C0 + 0xD0, &m->vC0);
                func_00388758(&m->vD0, &m->vC0, &m->vE0);
                *(Q_00370A48 *)&v->v10 = *(Q_00370A48 *)&v->v0;
                if (D_L01_001D673C != 0 || D_001A4BE0_0036FA78.h368 != 0) {
                    vu0_v4 d110;
                    vu0_v4 d120;
                    func_L01_004C41E8(D_001A4BE0_0036FA78.x80, &d110);
                    f = func_00388730(v, &d110);
                    func_003886E8(&d120, &d110, f);
                    vec_sub_ab(&v->v10, v, &d120);
                } else {
                    v->v10.z = 0.0f;
                    func_00388830(&v->v10, &v->v10, 1.0f);
                }
            }
            if (v->i2D4 >= 2) {
                {
                Probe_00370A48 probe;
                d100 = v->v0;
                func_003886E8(&d100, &d100, 3.0f);
                d100.w = 5627.9248f;
                func_L01_00443628(&probe, m, v->i17C, v->f178, &d100);
                probe.b18 = 0;
                probe.b19 = 1;
                probe.h1A = m->hAA;
                func_003CF790(&m->pos, 0, 1.0f, m, &probe);
                }
            } else {
                Probe_00370A48 probe;
                d100 = v->v0;
                func_003886E8(&d100, &d100, 3.0f);
                d100.w = 5627.9248f;
                func_L01_00443628(&probe, m, v->i17C, v->f178, &d100);
                probe.b18 = 0;
                probe.b19 = 1;
                probe.h1A = m->hAA;
                if (func_003CE740(&q90, &m->pos, 2, v->p2DC, 0) != 0) {
                    func_L01_0040C260(v, v, &D_L01_001EAA80_0036FA78.normal);
                } else if (func_003CF790(&m->pos, 0, 1.0f, m, &probe) != 0) {
                    m->state = 1;
                }
            }
        }
        if (v->i2D4 >= 3) {
            if (v->i170 >= 401) {
                m->state = 1;
            }
        } else {
            if (v->i170 >= 201) {
                m->state = 1;
            }
        }
        break;
    }
    case 1: {
        func_L01_0044B4B8(v->x20);
        if (v->i2D4 >= 4) {
            D_L01_001DD9E0_0036FA78 = D_L01_001DD9E0_0036FA78 - 1;
            func_L01_0032FE90(&m->pos, 0, 1, 1, 1, 10, 0, 0, 0.5f, 0.0f,
                              (D_L01_002C5640_0036FA78 + D_0014260F[0])->damage * 0.5f, 4.0f, 0, 0, 0, 0, 0, 0,
                              0x10000, 0, 0x384EFF, 0x33FF, 0x404FFF, 0x20FF, 0x8FFF, 0x30FF, 0x7F60A0FF,
                              0x280000FF, 0x30FF, 0);
        } else if (v->i2D4 == 3) {
            func_L01_0032FE90(&m->pos, 1, 25, 20, 20, 20, 45, 0, 0.5f, 0.0f,
                              (D_L01_002C5640_0036FA78 + D_0014260F[0])->damage * 0.5f, 4.0f, 1, 1, 0, 0, 1, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else if (v->i2D4 == 2) {
            func_L01_0032FE90(&m->pos, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else {
            func_L01_0032FE90(&m->pos, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 1.0f, 0.75f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
        }
        func_0039FE80(4, 0, m);
        func_L01_004C49E8(v->i174);
        if (v->i2D0 != -1) {
            e = D_001A30B0 + v->i2D0 * 0x80;
            if (*(u8 **)(e + 0xDC) == m && e[0xD0] != 0) {
                func_0039FB08(v->i2D0);
            }
        }
        v->i2D0 = -1;
        func_L01_004C4AB8(v->i2D8);
        func_003BD360(m);
        return;
    }
    }
    L.b = m->pos;
    L.b.w = 0.5f;
    if (func_003894E8(&L.b, 96.0f) > 0) {
        func_L01_004026A0(func_L01_00371240, m);
        L.c = m->pos;
        func_L01_00371430((u8 *)m, &L.c, &q90);
    }
    if (v->i2D4 > 0 && m != 0 && m->state != 0xFE && m->state != 0xFD && !(m->h34 & 2)) {
        if (v->i2D4 < 4) {
            f = (f32)(D_L01_001DFBC0_0036FA78 % 6) * 0.16666667f;
            v->f2C8 = f;
            if (f == 0.0f) {
                v->i2C4 = (v->i2C4 + 1) % 6;
                if (v->i2C0 < 6) {
                    v->i2C0 = v->i2C0 + 1;
                }
            }
        } else {
            f = (f32)(D_L01_001DFBC0_00370A48 % 4) * 0.25f;
            v->f2C8 = f;
            if (f == 0.0f) {
                v->i2C4 = (v->i2C4 + 1) % 4;
                if (v->i2C0 < 4) {
                    v->i2C0 = v->i2C0 + 1;
                }
            }
        }
        func_L01_004026A0(func_L01_00371128, m);
    }
    m->vC0.w = 0;
    m->vD0.w = 0;
    m->vE0.w = 0;
    m->vF0.w = 0;
}
/* localdecomp:end func_L01_0036FA78 */
