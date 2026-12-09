#include "common.h"

/* NTSC-U Kerwan uses its regional particle offset and 60 Hz lifetime counts. */
/* localdecomp:start func_L16_003E5420 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xC];
    f32 f0C;
    vu0_v4 pos;
    s32 c20;
    s32 c24;
    s32 c28;
    s32 c2C;
    u8 pad30[0xB0 - 0x30];
} E_003E7C00;

extern E_003E7C00 D_U_002A3830[];

typedef struct {
    f32 f0;
    u8 pad4[0x14];
    f32 size;
    s32 first;
    u8 pad20[0x10];
    vu0_v4 drift;
} St_003E7C00;

extern s32 D_U_001DF5A0;
__asm__(".extern D_U_001DF5A0, 4");
extern s32 D_U_001DF5E0;
__asm__(".extern D_U_001DF5E0, 4");
extern f32 D_U_001DF534; __asm__(".extern D_U_001DF534, 4");
extern s32 D_U_001DF538; __asm__(".extern D_U_001DF538, 4");
extern s32 D_U_001DF53C; __asm__(".extern D_U_001DF53C, 4");
extern s32 D_U_001DF540; __asm__(".extern D_U_001DF540, 4");
extern s32 D_U_001DF544; __asm__(".extern D_U_001DF544, 4");
extern s32 D_U_001DF548; __asm__(".extern D_U_001DF548, 4");
extern f32 D_U_001DF550; __asm__(".extern D_U_001DF550, 4");
extern f32 D_U_001DF554; __asm__(".extern D_U_001DF554, 4");
extern f32 D_U_001DF558; __asm__(".extern D_U_001DF558, 4");
extern f32 D_U_001DF55C; __asm__(".extern D_U_001DF55C, 4");
extern f32 D_U_001DF560; __asm__(".extern D_U_001DF560, 4");
extern s32 D_U_001DF564; __asm__(".extern D_U_001DF564, 4");
extern f32 D_U_001DF568; __asm__(".extern D_U_001DF568, 4");
extern f32 D_U_001DF56C; __asm__(".extern D_U_001DF56C, 4");
extern f32 D_U_001DF570; __asm__(".extern D_U_001DF570, 4");
extern f32 D_U_001DF574; __asm__(".extern D_U_001DF574, 4");
extern f32 D_U_001DF578; __asm__(".extern D_U_001DF578, 4");
extern vu0_v4 D_U_001E98E0;

extern void func_L01_0040A2D0(void *, void *);
extern void func_L01_0040A3D0(void *, void *);
extern f32 func_00389410(f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_L01_0040C040(void *, void *);
extern void func_003BEB58(void *, void *, void *, f32);
extern s32 func_003894A0(s32, s32, f32);
extern u8 *func_L01_0045FEC8(void *, void *, void *, s32, s32, s32, s32, s32, s32);

static __inline__ void polar_003E7350(vu0_v4 *v, f32 ang, f32 r) {
    v->x = func_00388960(ang) * r;
    v->y = func_00388978(ang) * r;
    v->z = 0.0f;
}

void func_L16_003E5420(u8 *self, void *vec, s32 init) {
    St_003E7C00 *st = *(St_003E7C00 **)(self + 0x68);
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 p;
    vu0_v4 c;
    s32 i, n, j, k, m, z, flag, fl;
    vu0_v4 *pp;
    vu0_v4 *src;
    f32 a, b, lim, dz;

    if (self[0x20] == 2) {
        if (init) {
            for (i = 0; i < 32; i = n) {
                n = i + 1;
                func_L01_0040A2D0(&D_U_002A3830[st->first + i], &D_U_001DF5A0);
                D_U_002A3830[st->first + i].f0C = func_00389410((f32)i * 3.1415927f * 2.0f * 0.03125f);
                D_U_002A3830[st->first + i].pos.w = func_00389410((f32)n * 3.1415927f * 2.0f * 0.03125f);
            }
        }
        for (j = 0; j < 32; j++) {
            a = D_U_002A3830[st->first + j].f0C;
            b = D_U_002A3830[st->first + j].pos.w;
            v.x = func_00388960(a) * st->size;
            v.y = func_00388978(a) * st->size;
            v.z = 0.0f;
            vec_add_ab(&D_U_002A3830[st->first + j], self + 0x10, &v);
            v.x = func_00388960(b) * st->size;
            v.y = func_00388978(b) * st->size;
            v.z = 0.0f;
            vec_add_ab(&D_U_002A3830[st->first + j].pos, self + 0x10, &v);
            D_U_002A3830[st->first + j].f0C = a;
            D_U_002A3830[st->first + j].pos.w = b;
        }
    } else {
        lim = D_U_001DF534 * st->size;
        lim = lim * lim;
        for (i = 0; i < 32; i++) {
            flag = 0;
            if (D_U_002A3830[st->first + i].f0C <= 0.0f) {
                vec_add_ab(&D_U_002A3830[st->first + i], &D_U_002A3830[st->first + i], vec);
                vec_add_ba(&D_U_002A3830[st->first + i].pos, &D_U_002A3830[st->first + i].pos, (u8 *)st + 0x30);
                if (lim < func_L01_0040C040(&D_U_002A3830[st->first + i], &D_U_002A3830[st->first + i].pos))
                    flag = 1;
            } else {
                vec_add_ab(&D_U_002A3830[st->first + i], &D_U_002A3830[st->first + i], vec);
                vec_add_ba(&D_U_002A3830[st->first + i].pos, &D_U_002A3830[st->first + i].pos, vec);
                D_U_002A3830[st->first + i].f0C -= 1.0f;
                if (D_U_002A3830[st->first + i].f0C <= 0.0f)
                    flag = 1;
            }
            if (init || flag) {
                b = func_0037E2A8();
                a = func_0037E2A8();
                func_0037E4B8(&v, st->size * 0.5f * st->f0, b, a);
                vec_add_ab(&v, &v, self + 0x10);
                func_0037E4B8(&w, D_U_001DF534 * st->size * st->f0, b, a);
                vec_add_ab(&w, &w, &v);
                z = func_0037E1D8(D_U_001DF548) == 0;
                if (z && func_003CE740(&v, &w, 0, 0, 0)) {
                    *(vu0_v4 *)&D_U_002A3830[st->first + i] = v;
                    src = &D_U_001E98E0;
                    pp = &D_U_002A3830[st->first + i].pos;
                    *pp = *src;
                    D_U_002A3830[st->first + i].f0C = 0.0f;
                    func_L01_0040A2D0(&D_U_002A3830[st->first + i], &D_U_001DF5A0);
                    for (k = 0; k < D_U_001DF564; k++) {

                        a = func_0037E2A8();
                        b = func_0037E250(D_U_001DF568, D_U_001DF56C);
                        polar_003E7350(&p, a, b);
                        p.z = func_0037E250(D_U_001DF570, D_U_001DF574);
                        p.w = D_U_001DF578;
                        dz = 0.072222225f;
                        c = p;
                        c.z -= dz;
                        func_L01_0045FEC8(&D_U_002A3830[st->first + i].pos, &p, &c,
                                          func_003894A0(0x80081620, 0x80102540, func_0037E250(0.0f, 1.0f)),
                                          func_003894A0(0x60081620, 0x60102540, func_0037E250(0.0f, 1.0f)),
                                          10, 0x23, 7, 0x1003c);
                    }
                } else {
                    *(vu0_v4 *)&D_U_002A3830[st->first + i] = v;
                    func_003BEB58(&D_U_002A3830[st->first + i].pos, &v, &w, func_0037E250(D_U_001DF550, D_U_001DF554) + (z ? D_U_001DF558 : 0.0f));
                    D_U_002A3830[st->first + i].f0C = func_0037E250(D_U_001DF55C, D_U_001DF560);
                    func_L01_0040A2D0(&D_U_002A3830[st->first + i], &D_U_001DF5E0);
                }
                for (m = 0; m < 32; m++) {
                    if (st->size < 0.5f) {
                        D_U_002A3830[st->first + i].c20 = D_U_001DF540;
                        D_U_002A3830[st->first + i].c24 = D_U_001DF540;
                        D_U_002A3830[st->first + i].c24 &= 0xFFFFFF;
                        D_U_002A3830[st->first + i].c28 = D_U_001DF544;
                        D_U_002A3830[st->first + i].c2C = D_U_001DF544;
                        D_U_002A3830[st->first + i].c2C &= 0xFFFFFF;
                    } else {
                        D_U_002A3830[st->first + i].c20 = D_U_001DF538;
                        D_U_002A3830[st->first + i].c24 = D_U_001DF538;
                        D_U_002A3830[st->first + i].c24 &= 0xFFFFFF;
                        D_U_002A3830[st->first + i].c28 = D_U_001DF53C;
                        D_U_002A3830[st->first + i].c2C = D_U_001DF53C;
                        D_U_002A3830[st->first + i].c2C &= 0xFFFFFF;
                    }
                }
            }
        }
    }
    for (j = 0; j < 32; j++) {
        if (self[0x20] == 2 || D_U_002A3830[st->first + j].f0C <= 0.0f)
            func_L01_0040A3D0(&D_U_002A3830[st->first + j], &D_U_001DF5A0);
        else
            func_L01_0040A3D0(&D_U_002A3830[st->first + j], &D_U_001DF5E0);
    }
}
/* localdecomp:end func_L16_003E5420 */
