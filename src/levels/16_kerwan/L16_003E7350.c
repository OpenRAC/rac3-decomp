#include "common.h"

/* localdecomp:start func_L16_003E7350 */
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

extern E_003E7C00 D_002A3830[];

typedef struct {
    f32 f0;
    u8 pad4[0x14];
    f32 size;
    s32 first;
    u8 pad20[0x10];
    vu0_v4 drift;
} St_003E7C00;

extern s32 D_L16_001DF560;
__asm__(".extern D_L16_001DF560, 4");
extern s32 D_L16_001DF5A0;
__asm__(".extern D_L16_001DF5A0, 4");
extern f32 D_L16_001DF4F4; __asm__(".extern D_L16_001DF4F4, 4");
extern s32 D_L16_001DF4F8; __asm__(".extern D_L16_001DF4F8, 4");
extern s32 D_L16_001DF4FC; __asm__(".extern D_L16_001DF4FC, 4");
extern s32 D_L16_001DF500; __asm__(".extern D_L16_001DF500, 4");
extern s32 D_L16_001DF504; __asm__(".extern D_L16_001DF504, 4");
extern s32 D_L16_001DF508; __asm__(".extern D_L16_001DF508, 4");
extern f32 D_L16_001DF510; __asm__(".extern D_L16_001DF510, 4");
extern f32 D_L16_001DF514; __asm__(".extern D_L16_001DF514, 4");
extern f32 D_L16_001DF518; __asm__(".extern D_L16_001DF518, 4");
extern f32 D_L16_001DF51C; __asm__(".extern D_L16_001DF51C, 4");
extern f32 D_L16_001DF520; __asm__(".extern D_L16_001DF520, 4");
extern s32 D_L16_001DF524; __asm__(".extern D_L16_001DF524, 4");
extern f32 D_L16_001DF528; __asm__(".extern D_L16_001DF528, 4");
extern f32 D_L16_001DF52C; __asm__(".extern D_L16_001DF52C, 4");
extern f32 D_L16_001DF530; __asm__(".extern D_L16_001DF530, 4");
extern f32 D_L16_001DF534; __asm__(".extern D_L16_001DF534, 4");
extern f32 D_L16_001DF538; __asm__(".extern D_L16_001DF538, 4");
extern vu0_v4 D_001E98E0;

extern void func_L01_0040C7A0(void *, void *);
extern void func_L01_0040C8A0(void *, void *);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_003C4098(void *, void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern u8 *func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);

static __inline__ void polar_003E7350(vu0_v4 *v, f32 ang, f32 r) {
    v->x = func_0038D098(ang) * r;
    v->y = func_0038D0B0(ang) * r;
    v->z = 0.0f;
}

void func_L16_003E7350(u8 *self, void *vec, s32 init) {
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
                func_L01_0040C7A0(&D_002A3830[st->first + i], &D_L16_001DF560);
                D_002A3830[st->first + i].f0C = func_0038DB48((f32)i * 3.1415927f * 2.0f * 0.03125f);
                D_002A3830[st->first + i].pos.w = func_0038DB48((f32)n * 3.1415927f * 2.0f * 0.03125f);
            }
        }
        for (j = 0; j < 32; j++) {
            a = D_002A3830[st->first + j].f0C;
            b = D_002A3830[st->first + j].pos.w;
            v.x = func_0038D098(a) * st->size;
            v.y = func_0038D0B0(a) * st->size;
            v.z = 0.0f;
            vec_add_ab(&D_002A3830[st->first + j], self + 0x10, &v);
            v.x = func_0038D098(b) * st->size;
            v.y = func_0038D0B0(b) * st->size;
            v.z = 0.0f;
            vec_add_ab(&D_002A3830[st->first + j].pos, self + 0x10, &v);
            D_002A3830[st->first + j].f0C = a;
            D_002A3830[st->first + j].pos.w = b;
        }
    } else {
        lim = D_L16_001DF4F4 * st->size;
        lim = lim * lim;
        for (i = 0; i < 32; i++) {
            flag = 0;
            if (D_002A3830[st->first + i].f0C <= 0.0f) {
                vec_add_ab(&D_002A3830[st->first + i], &D_002A3830[st->first + i], vec);
                vec_add_ba(&D_002A3830[st->first + i].pos, &D_002A3830[st->first + i].pos, (u8 *)st + 0x30);
                if (lim < func_L01_0040E570(&D_002A3830[st->first + i], &D_002A3830[st->first + i].pos))
                    flag = 1;
            } else {
                vec_add_ab(&D_002A3830[st->first + i], &D_002A3830[st->first + i], vec);
                vec_add_ba(&D_002A3830[st->first + i].pos, &D_002A3830[st->first + i].pos, vec);
                D_002A3830[st->first + i].f0C -= 1.0f;
                if (D_002A3830[st->first + i].f0C <= 0.0f)
                    flag = 1;
            }
            if (init || flag) {
                b = func_00382538();
                a = func_00382538();
                func_00382760(&v, st->size * 0.5f * st->f0, b, a);
                vec_add_ab(&v, &v, self + 0x10);
                func_00382760(&w, D_L16_001DF4F4 * st->size * st->f0, b, a);
                vec_add_ab(&w, &w, &v);
                z = func_00382468(D_L16_001DF508) == 0;
                if (z && func_003D3CB0(&v, &w, 0, 0, 0)) {
                    *(vu0_v4 *)&D_002A3830[st->first + i] = v;
                    src = &D_001E98E0;
                    pp = &D_002A3830[st->first + i].pos;
                    *pp = *src;
                    D_002A3830[st->first + i].f0C = 0.0f;
                    func_L01_0040C7A0(&D_002A3830[st->first + i], &D_L16_001DF560);
                    for (k = 0; k < D_L16_001DF524; k++) {

                        a = func_00382538();
                        b = func_003824E0(D_L16_001DF528, D_L16_001DF52C);
                        polar_003E7350(&p, a, b);
                        p.z = func_003824E0(D_L16_001DF530, D_L16_001DF534);
                        p.w = D_L16_001DF538;
                        dz = 0.086f;
                        c = p;
                        c.z -= dz;
                        func_L01_00463378(&D_002A3830[st->first + i].pos, &p, &c,
                                          func_0038DBD8(0x80081620, 0x80102540, func_003824E0(0.0f, 1.0f)),
                                          func_0038DBD8(0x60081620, 0x60102540, func_003824E0(0.0f, 1.0f)),
                                          8, 0x1d, 6, 0x1003c);
                    }
                } else {
                    *(vu0_v4 *)&D_002A3830[st->first + i] = v;
                    func_003C4098(&D_002A3830[st->first + i].pos, &v, &w, func_003824E0(D_L16_001DF510, D_L16_001DF514) + (z ? D_L16_001DF518 : 0.0f));
                    D_002A3830[st->first + i].f0C = func_003824E0(D_L16_001DF51C, D_L16_001DF520);
                    func_L01_0040C7A0(&D_002A3830[st->first + i], &D_L16_001DF5A0);
                }
                for (m = 0; m < 32; m++) {
                    if (st->size < 0.5f) {
                        D_002A3830[st->first + i].c20 = D_L16_001DF500;
                        D_002A3830[st->first + i].c24 = D_L16_001DF500;
                        D_002A3830[st->first + i].c24 &= 0xFFFFFF;
                        D_002A3830[st->first + i].c28 = D_L16_001DF504;
                        D_002A3830[st->first + i].c2C = D_L16_001DF504;
                        D_002A3830[st->first + i].c2C &= 0xFFFFFF;
                    } else {
                        D_002A3830[st->first + i].c20 = D_L16_001DF4F8;
                        D_002A3830[st->first + i].c24 = D_L16_001DF4F8;
                        D_002A3830[st->first + i].c24 &= 0xFFFFFF;
                        D_002A3830[st->first + i].c28 = D_L16_001DF4FC;
                        D_002A3830[st->first + i].c2C = D_L16_001DF4FC;
                        D_002A3830[st->first + i].c2C &= 0xFFFFFF;
                    }
                }
            }
        }
    }
    for (j = 0; j < 32; j++) {
        if (self[0x20] == 2 || D_002A3830[st->first + j].f0C <= 0.0f)
            func_L01_0040C8A0(&D_002A3830[st->first + j], &D_L16_001DF560);
        else
            func_L01_0040C8A0(&D_002A3830[st->first + j], &D_L16_001DF5A0);
    }
}
/* localdecomp:end func_L16_003E7350 */

/* localdecomp:start func_L16_003E7C00 */
#include "vu0.h"

extern s32 D_L16_001DFC40;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 D_L16_001DF560;
__asm__(".extern D_L16_001DF560, 4");
extern s32 D_L16_001DF5A0;
__asm__(".extern D_L16_001DF5A0, 4");
extern s32 D_L16_001DF5F8;
__asm__(".extern D_L16_001DF5F8, 4");
extern s32 D_L16_001DF5F4;
__asm__(".extern D_L16_001DF5F4, 4");
extern f32 D_L16_001DF550;
__asm__(".extern D_L16_001DF550, 4");
extern s32 D_L16_001DF54C;
__asm__(".extern D_L16_001DF54C, 4");
extern f32 D_L16_001DF554;
__asm__(".extern D_L16_001DF554, 4");
extern f32 D_L16_001DF544;
__asm__(".extern D_L16_001DF544, 4");
extern f32 D_L16_001DF548;
__asm__(".extern D_L16_001DF548, 4");
extern s32 D_L16_001DF53C;
__asm__(".extern D_L16_001DF53C, 4");
extern s32 D_L16_001DF540;
__asm__(".extern D_L16_001DF540, 4");
extern void func_L01_0040C948(void *, void *);
extern long func_00389598(s32);
extern void func_0038D328(void *, void *);
extern void func_003D2DA0(void *, void *, s32);
extern void func_0038D2A0(void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} S_003E7C00;




void func_L16_003E7C00(u8 *self)
{
    St_003E7C00 *st;
    S_003E7C00 s;
    vu0_v4 mat[4];
    vu0_v4 rot;
    E_003E7C00 *q;
    s32 i;
    s32 j;
    s32 c;
    f32 f;

    st = *(St_003E7C00 **)(self + 0x68);
    if (st == 0)
        return;
    if (self[0x20] == 2) {
        for (i = 0; i < 32; i++)
            func_L01_0040C948(&D_002A3830[st->first + i], &D_L16_001DF560);
        s.x78 = func_00389598(D_L16_001DF5F8);
        c = D_L16_001DF5F4;
        c = (c & 0xFFFFFF) | (self[0x23] << 24);
        s.x80 = 0xFF9000000260L;
        s.x70 = 4;
        s.x88 = ((long)0x80 << 32) | 0x48;
        s.x50 = 0.0f;
        s.x54 = 0.0f;
        s.x58 = 0.0f;
        s.x5C = 1.0f;
        s.x60 = 1.0f;
        s.x64 = 0.0f;
        s.x68 = 1.0f;
        s.x6C = 1.0f;
        s.c4C = c;
        s.c48 = c;
        s.c44 = c;
        s.c40 = c;
        qzero(&s.m[0]);
        s.m[0].x = -st->size;
        s.m[0].y = -st->size;
        s.m[0].w = 1.0f;
        qzero(&s.m[1]);
        s.m[1].x = st->size;
        s.m[1].y = -st->size;
        s.m[1].w = 1.0f;
        qzero(&s.m[2]);
        s.m[2].x = -st->size;
        s.m[2].y = st->size;
        s.m[2].w = 1.0f;
        qzero(&s.m[3]);
        s.m[3].x = st->size;
        s.m[3].y = st->size;
        s.m[3].w = 1.0f;

        qzero(&rot);
        rot.z = (f32)(D_L16_001DFC40 % 240) / 120.0f * 3.1415927f - 3.1415927f;
        func_0038D328(mat, &rot);
        *(vu0_q *)&mat[3] = *(vu0_q *)(self + 0x10);
        func_003D2DA0(&s, mat, 1);

        qzero(&rot);
        rot.z = -((f32)(D_L16_001DFC40 % 240) / 120.0f * 3.1415927f - 3.1415927f);
        func_0038D328(mat, &rot);
        *(vu0_q *)&mat[3] = *(vu0_q *)(self + 0x10);
        func_003D2DA0(&s, mat, 1);

        func_0038D2A0(mat);
        *(vu0_q *)&mat[3] = *(vu0_q *)(self + 0x10);
        func_003D2DA0(&s, mat, 1);
    } else {
        for (j = 0; j < 32; j++) {
            q = &D_002A3830[st->first + j];
            if (0.0f < q->f0C) {
                func_L01_0040C948(q, &D_L16_001DF5A0);
            } else {
                func_L01_0040C948(q, &D_L16_001DF560);
                func_003D9508(&D_002A3830[st->first + j].pos, D_L16_001DF54C, func_0038DBD8(D_002A3830[st->first + j].c20, D_002A3830[st->first + j].c28, func_003824E0(0.0f, 1.0f)) | 0x60000000, 1, D_L16_001DF550 * func_003824E0(0.75f, 1.25f), D_L16_001DF554, func_003824E0(-3.1415927f, 3.1415927f));
            }
            func_003D9508(&D_002A3830[st->first + j], D_L16_001DF54C, func_0038DBD8(D_002A3830[st->first + j].c20, D_002A3830[st->first + j].c28, func_003824E0(0.0f, 1.0f)) | 0x60000000, 1, D_L16_001DF550 * func_003824E0(0.75f, 1.25f), D_L16_001DF554, func_003824E0(-3.1415927f, 3.1415927f));
        }
        f = func_003824E0(D_L16_001DF544, D_L16_001DF548);
        func_003D9508(self + 0x10, D_L16_001DF53C, D_L16_001DF540, 1, st->size * st->f0 + f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L16_003E7C00 */
