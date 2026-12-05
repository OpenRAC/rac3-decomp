#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037F738 */
/* NTSC-U Qwack-O-Ray beam draw. Texture scroll uses the native per-frame steps. */
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    f32 uv[4][2];
    long a;
    long tex;
    long c;
    long d;
} S_00380880;
typedef struct W_00380880 {
    u8 pad0;
    u8 b1;
    u8 pad2[0xF0 - 2];
} W_00380880;
typedef struct I_00380880 {
    u8 pad0[0x8F];
    u8 b8F;
} I_00380880;
extern I_00380880 D_001425C0_00380880;
extern W_00380880 D_L01_002C5640_00380880[];
extern vu0_v4 D_L01_0028F6E0_00380880[];
extern vu0_v4 D_L01_0028F7A0_00380880[];
extern vu0_v4 D_L01_0028F720_00380880[][20];
extern vu0_v4 D_L01_001E2A40_00380880;
extern void func_L01_0037FB70(vu0_v4 *, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00380140(u8 *);
extern void func_L01_00380390(u8 *);
extern long func_00384EC0(s32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388730(void *, void *);
extern void func_003CD830(void *, s32, s32);
__asm__(".extern D_L01_001DDC98, 4");
__asm__(".extern D_L01_001DDC94, 4");
__asm__(".extern D_L01_001DDC7C, 4");
__asm__(".extern D_L01_001DDC80_0037F738, 4");
__asm__(".extern D_L01_001DDC84, 4");
__asm__(".extern D_L01_001DDC88, 4");
__asm__(".extern D_L01_001DDC8C, 4");
__asm__(".extern D_L01_001DDC9C, 4");
__asm__(".extern D_L01_001DDCA0, 4");
__asm__(".extern D_L01_001DDCA4, 4");
__asm__(".extern D_L01_001DDC20, 4");
__asm__(".extern D_L01_001DDC24, 4");
__asm__(".extern D_L01_001DDBE8, 4");
__asm__(".extern D_L01_001DDC2C, 4");
__asm__(".extern D_L01_001DDBF0, 4");
__asm__(".extern D_L01_001DDBF4, 4");
__asm__(".extern D_L01_001DDC38, 4");
extern f32 D_L01_001DDC98;
extern f32 D_L01_001DDC94;
extern s32 D_L01_001DDC7C;
extern s32 D_L01_001DDC80_0037F738;
extern f32 D_L01_001DDC84;
extern f32 D_L01_001DDC88;
extern f32 D_L01_001DDC8C;
extern s32 D_L01_001DDC9C;
extern s32 D_L01_001DDCA0;
extern s32 D_L01_001DDCA4;
extern f32 D_L01_001DDC20;
extern f32 D_L01_001DDC24;
extern f32 D_L01_001DDC28_00380880;
extern f32 D_L01_001DDC2C;
extern f32 D_L01_001DDC30_00380880;
extern f32 D_L01_001DDC34_00380880;
extern f32 D_L01_001DDC38;
__asm__(".extern D_L01_001DDC28_00380880, 4");
__asm__(".extern D_L01_001DDC30_00380880, 4");
__asm__(".extern D_L01_001DDC34_00380880, 4");

static __inline__ void qcopy_00380880(vu0_v4 *d, vu0_v4 *s) { *d = *s; }

void func_L01_0037F738(u8 *m) {
    S_00380880 s;
    vu0_v4 d0;
    vu0_v4 d1;
    vu0_v4 n;
    vu0_v4 e;
    u32 col;
    s32 c1;
    s32 c2;
    s32 i, j, k;
    f32 y, u0, u1;

    D_L01_001DDC94 -= D_L01_001DDC98;
    if (D_L01_001DDC94 <= -8.0f) D_L01_001DDC94 += 8.0f;
    c1 = 0xFF3F10;
    c2 = 0x7F1010;
    if ((D_L01_002C5640_00380880 + D_001425C0_00380880.b8F)->b1 >= 4) {
        c1 = 0x103FFF;
        c2 = 0x4080FF;
    }
    func_L01_0037FB70(D_L01_0028F6E0_00380880, D_L01_001DDC7C, D_L01_001DDC80_0037F738, 0xC, c1, D_L01_001DDC84, D_L01_001DDC88, D_L01_001DDC8C);
    func_L01_0037FB70(D_L01_0028F7A0_00380880, D_L01_001DDC7C, D_L01_001DDC80_0037F738, 0xC, c2, D_L01_001DDC84, D_L01_001DDC88, D_L01_001DDC8C);
    func_L01_00380140(m);
    func_L01_00380390(m);
    col = (D_L01_002C5640_00380880 + D_001425C0_00380880.b8F)->b1 >= 4 ? D_L01_001DDCA0 : D_L01_001DDC9C;
    s.tex = func_00384EC0(D_L01_001DDCA4);
    s.c = 0xFF9000000260;
    s.d = 0x8000000048;
    s.a = 0;
    s.col[3] = col;
    s.col[2] = col;
    s.col[1] = col;
    s.col[0] = col;

    y = D_L01_001DDC28_00380880;
    D_L01_001DDC28_00380880 = y - D_L01_001DDC2C;
    if (D_L01_001DDC28_00380880 <= -8.0f) D_L01_001DDC28_00380880 += 8.0f;
    D_L01_001DDC30_00380880 -= D_L01_001DDC38;
    if (D_L01_001DDC30_00380880 <= -7.0f) D_L01_001DDC30_00380880 += 7.0f;
    D_L01_001DDC34_00380880 += D_L01_001DDC38;
    if (D_L01_001DDC34_00380880 >= 5.0f) D_L01_001DDC34_00380880 -= 5.0f;

    for (i = 2; i < 12; i++) {
        u0 = D_L01_001DDC30_00380880;
        u1 = D_L01_001DDC34_00380880;
        for (j = 0; j < 20; j++) {
            k = (j + 1) % 20;
            qcopy_00380880(&s.pos[0], D_L01_0028F720_00380880[i + 1] + j);
            qcopy_00380880(&s.pos[1], D_L01_0028F720_00380880[i + 1] + k);
            qcopy_00380880(&s.pos[2], D_L01_0028F720_00380880[i] + j);
            qcopy_00380880(&s.pos[3], D_L01_0028F720_00380880[i] + k);
            vec_sub_ba(&d0, &s.pos[0], &s.pos[1]);
            vec_sub_ab(&d1, &s.pos[2], &s.pos[1]);
            func_00388758(&n, &d1, &d0);
            vec_sub_ab(&e, &s.pos[1], &D_L01_001E2A40_00380880);
            if (func_00388730(&n, &e) >= 0.0f) {
                u0 += D_L01_001DDC24;
                u1 += D_L01_001DDC24;
            } else {
                f32 x;
                if (i == 11) {
                    s.col[0] = s.col[1] = D_L01_001DDC9C & 0xFFFFFF;
                }
                s.uv[0][0] = y;
                s.uv[0][1] = u0;
                s.uv[1][0] = y;
                s.uv[1][1] = u0 + D_L01_001DDC24;
                s.uv[2][0] = y - D_L01_001DDC20;
                s.uv[2][1] = u0;
                s.uv[3][0] = y - D_L01_001DDC20;
                s.uv[3][1] = u0 + D_L01_001DDC24;
                u0 += D_L01_001DDC24;
                func_003CD830(&s, 0, 0);
                s.uv[0][0] = y;
                s.uv[0][1] = u1;
                s.uv[1][0] = y;
                s.uv[1][1] = u1 + D_L01_001DDC24;
                s.uv[2][0] = y - D_L01_001DDC20;
                s.uv[2][1] = u1;
                s.uv[3][0] = y - D_L01_001DDC20;
                s.uv[3][1] = u1 + D_L01_001DDC24;
                u1 += D_L01_001DDC24;
                func_003CD830(&s, 0, 0);
            }
        }
        y += D_L01_001DDC20;
    }
}
/* localdecomp:end func_L01_0037F738 */
