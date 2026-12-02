/* NTSC-U counterpart of func_L01_0032B408 (src/levels/shared/L01_0032B408.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0032AFB0 */
typedef struct {
    vu0_v4 oldp; vu0_v4 pos; vu0_v4 vel; void *self; void *p34; s32 w38; f32 f3C; f32 f40; f32 f44;
    s32 w48; s32 w4C; s32 w50; s32 w54; s32 w58; f32 f5C;
} Desc_0032B408;
typedef struct { s32 w0; s32 w4; } W2_0032B408;
extern s32 D_L01_001DCE8C;
__asm__(".extern D_L01_001DCE8C, 4");
extern f32 D_L01_001DCE70;
__asm__(".extern D_L01_001DCE70, 4");
extern f32 D_L01_001DCE78;
__asm__(".extern D_L01_001DCE78, 4");
extern s32 D_L01_001E1110;
__asm__(".extern D_L01_001E1110, 4");
extern s32 D_L01_001E1118;
extern u8 *D_L01_001DB02C;
extern s32 D_001A71A4[];
extern vu0_v4 D_001A4C60;
typedef struct { u8 pad[0x100]; s32 w100[0x40]; } W100_0032B408;
extern W100_0032B408 D_L01_00276EE0_0032AFB0;
extern u8 *D_L01_002783D0[];
typedef struct { f32 x, y, z; } V3_0032B408;
extern V3_0032B408 D_L01_00278560[];
extern void func_L01_004C41E8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388730(void *, void *);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003890D8(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void func_L01_004C4AD8(s32, void *, s32);
extern void func_L01_004C4190(void *, f32, void *);
extern s32 func_L01_004C42C0(void *, s32);
extern s32 func_L01_004C7670(void);
extern void func_L01_004C6EC8(void *, void *);
extern s32 func_L01_004C73B0(s32);
extern void func_L01_004C2BF8(void *, s32, u32, f32, f32, f32, f32);
extern void *func_L01_00301508(void *, s32, f32, f32);
extern s32 func_L01_004C7180(void *, void *);
extern void func_L01_0032C5E8(void);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_00441E00(void *, s32, s32, s32, s32);
extern void func_L01_004C4AB8(s32);
extern void func_00388E78(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern f32 func_L01_00436500(void *);
extern void func_L01_0032BB08(u8 *);
extern void func_L01_0032BDB8(u8 *);
extern void func_L01_0032BF28(u8 *);
extern s32 func_L01_004C4A18(void *, s32, f32, f32, f32);
extern void func_L01_0032B848(u8 *);
extern void func_L01_0032B970(u8 *);
extern void func_L01_004488B8(void *, void *, s32, f32, f32);
extern void func_L01_004C45F8(s32);
extern s32 func_L01_004C4548(void *, s32);
extern void func_L01_004C71F8(void *, s32);
extern void func_003BD360(void *);
extern void func_L01_0032C150(void *);
extern s32 func_L01_0040BB20(void *);
extern s32 func_00388398(void *);
extern void func_L01_0032C6A0(void *);
extern void func_L01_0032BA28(u8 *);
extern void func_L01_0032BA88(u8 *);
extern f32 func_L01_0040C018(void *, void *);
extern void func_L01_0032DDE0(u8 *);
extern void func_L01_0032CAB0();
extern void func_L01_004026A0(void *, void *);
extern void func_003888C8(void *, void *, void *);

static __inline__ void set_v3_0032B408(V3_0032B408 *dst, vu0_v4 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void get_v3_0032B408(vu0_v4 *dst, V3_0032B408 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0.0f;
}

void func_L01_0032AFB0(u8 *m) {
    vu0_v4 old;
    W2_0032B408 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60[3];
    Desc_0032B408 desc;
    vu0_v4 vF0;
    vu0_v4 v100[4];
    u8 *st;
    s32 r;
    s32 n;
    f32 f20;
    u8 *hit;
    s32 id;
    f32 half;
    s32 one;
    s32 two;
    u8 *pos;
    s32 r2;

    st = *(u8 **)(m + 0x68);
    switch (m[0x20]) {
    case 0:
        m[0x20] = 1;
        n = D_L01_001DCE8C;
        *(s32 *)(st + 0x6C) = n;
        D_L01_001DCE8C = (n + 1) % 100;
        *(s32 *)(m + 0x98) = 0;
    case 1:
        pos = m + 0x10;
        func_L01_004C41E8(pos, &v20);
        half = 0.5f;
        func_00388830(&v30, m + 0xE0, 1.0f);
        one = 1;
        func_00388758(&v50, &v30, &v20);
        two = 2;
        f20 = func_00388730(&v30, &v20) * half;
        func_003886E8(&v40, &v50, func_00388978(f20));
        v40.w = func_00388960(f20);
        func_003890D8(&v40, v60);
        func_00388EB8(m + 0xC0, v60, m + 0xC0);
        old = *(vu0_v4 *)(m + 0x10);
        vec_add_ab(m + 0x10, m + 0x10, st);
        func_L01_004C4AD8(*(s8 *)(st + 0x4F), st, 0);
        func_L01_004C4190(pos, D_L01_001DCE70 * 0.00027777778f, st);
        v10.w0 = 0;
        v10.w4 = 0xC5A;
        desc.oldp = old;
        desc.pos = *(vu0_v4 *)(m + 0x10);
        desc.vel = *(vu0_v4 *)st;
        desc.self = m;
        desc.p34 = &v10;
        desc.w38 = two;
        desc.f3C = 0.1f;
        desc.f40 = D_L01_001DCE78;
        desc.f44 = 0.5555556f;
        desc.w48 = 0;
        desc.w4C = 0;
        desc.w58 = one;
        desc.w50 = one;
        desc.f5C = 0.074f;
        r = func_L01_004C42C0(&desc, -1);
        *(vu0_v4 *)(m + 0x10) = desc.pos;
        *(vu0_v4 *)st = desc.vel;
        if (func_L01_004C7670()) {
            func_L01_004C6EC8(pos, pos);
        }
        if (r == two) {
            if (desc.self != 0) {
                id = *(s16 *)((u8 *)desc.self + 0xAA);
                if (id == 0xCB || id == 0x1366 || id == 0x1367) {
                    goto bounce;
                }
            }
            qzero(st);
            hit = (u8 *)desc.self;
            *(u8 **)(st + 0x70) = hit;
            if (hit != 0) {
                *(f32 *)(st + 0x74) = *(f32 *)(hit + 0x10);
                *(f32 *)(st + 0x78) = *(f32 *)(hit + 0x14);
                *(f32 *)(st + 0x7C) = *(f32 *)(hit + 0x18);
            }
            r2 = func_L01_004C73B0(desc.w54);
            if (r2 == r) {
                *(f32 *)(st + 8) = -0.0250000022f;
                m[0x20] = 7;
                if (desc.w54 == 0) {
                    u8 *q;
                    func_L01_004C2BF8((void *)D_L01_001E1110, D_L01_001E1118, 1, *(f32 *)(m + 0x10), *(f32 *)(m + 0x14), half, -0.35f);
                    q = func_L01_00301508(pos, 3, 2.0f, 1.025f);
                    if (q != 0) {
                        q[0x23] = 0x70;
                    }
                }
            } else if (r2 == one) {
                m[0x20] = 8;
            } else {
                st[0x4E] = func_L01_004C7180(&D_L01_00276EE0_0032AFB0, m);
                func_L01_0032C5E8();
                if (D_L01_00276EE0_0032AFB0.w100[(s8)st[0x4E]] != 0) {
                    m[0x20] = r;
                    func_0039FE80(1, 0, m);
                    func_L01_00441E00(m, 1, 0, 0, 0);
                } else {
                    m[0x20] = 6;
                }
            }
            func_L01_004C4AB8(*(s8 *)(st + 0x4F));
            D_L01_002783D0[*(s32 *)(st + 0x6C)] = D_L01_001DB02C;
            if (D_L01_001DB02C != 0) {
                vec_sub_ab(&vF0, m + 0x10, D_L01_001DB02C + 0x10);
                func_00388E78(v100, D_L01_002783D0[*(s32 *)(st + 0x6C)] + 0xC0);
                func_003888F0(&vF0, &vF0, v100);
                set_v3_0032B408(&D_L01_00278560[*(s32 *)(st + 0x6C)], &vF0);
            }
            *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
        }
        break;
    bounce:
        func_003886E8(st, st, 1.1f);
        break;
    case 2:
        if (6.0f <= func_L01_00436500(m)) {
            func_L01_00441E00(m, 2, 0, 0, 0);
            m[0x20] = 3;
        }
        break;
    case 3:
        func_L01_0032BB08(m);
        goto tail34;
    case 4:
        func_L01_0032BDB8(m);
        func_L01_0032BF28(m);
    tail34:
        hit = *(u8 **)(st + 0x70);
        if (hit != 0) {
            if (hit[0x20] == 0xFE) {
                goto reset;
            }
            if (hit[0x20] == 0xFD) {
            reset:
                *(s32 *)(m + 0x98) = 0;
                st[0x4F] = func_L01_004C4A18(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(st + 0x70) = 0;
            }
        }
        break;
    case 5: {
        f32 speed = 1.0f;
        if (func_L01_00436500(m) <= speed) {
            func_L01_00441E00(m, 0, 0, 0, 0);
            m[0x20] = 6;
            *(f32 *)(m + 0x48) = speed;
        }
        break;
    }
    case 6:
        if (D_L01_00276EE0_0032AFB0.w100[(s8)st[0x4E]] != 0) {
            m[0x20] = 2;
            func_0039FE80(1, 0, m);
            func_L01_00441E00(m, 1, 0, 0, 0);
            *(s32 *)(st + 0x48) = func_L01_004C4548(m, 0);
        }
        break;
    case 7:
        func_L01_0032B848(m);
        func_L01_0032B970(m);
        break;
    case 8:
        func_0039FE80(3, 0, m);
        func_L01_004488B8(m, m + 0x10, -1, 0.5f, 13.0f);
        m[0x20] = 9;
        *(u16 *)(m + 0x34) |= 0x41;
        break;
    case 9:
        if (*(s16 *)(st + 0x66) == 0) {
            if (*(s32 *)(st + 0x48) != -1) {
                func_L01_004C45F8(*(s32 *)(st + 0x48));
            }
            if ((s8)st[0x4E] != -1) {
                func_L01_004C71F8(&D_L01_00276EE0_0032AFB0, (s8)st[0x4E]);
            }
            func_003BD360(m);
            return;
        }
        break;
    }
    if (m[0x20] >= 2) {
        if (D_L01_002783D0[*(s32 *)(st + 0x6C)] != 0) {
            get_v3_0032B408(&v20, &D_L01_00278560[*(s32 *)(st + 0x6C)]);
            func_003888C8(&v20, &v20, D_L01_002783D0[*(s32 *)(st + 0x6C)] + 0xC0);
            vec_add_ab(m + 0x10, D_L01_002783D0[*(s32 *)(st + 0x6C)] + 0x10, &v20);
        }
    }
    if ((u8)(m[0x20] - 3) < 2) {
        func_L01_0032C150(m);
    }
    func_L01_0040BB20(st + 0x5C);
    if (func_00388398(st + 0x40) != 0 || D_001A71A4[0] == 0x74) {
        if (m[0x20] != 9) {
            m[0x20] = 8;
        }
    }
    func_L01_0032C6A0(m);
    if ((u8)(m[0x20] - 3) < 2) {
        func_L01_0032BA28(m);
        if (D_L01_00276EE0_0032AFB0.w100[(s8)st[0x4E]] == 0) {
            func_L01_00441E00(m, 1, 9, 0, 0);
            *(f32 *)(m + 0x48) = -1.0f;
            m[0x20] = 5;
            func_L01_004C45F8(*(s32 *)(st + 0x48));
            *(s32 *)(st + 0x48) = -1;
            *(s16 *)(st + 0x4C) = 1;
            *(s32 *)(st + 0x50) = 0;
            *(s32 *)(st + 0x44) = 0;
            *(s32 *)(st + 0x68) = 0;
            *(vu0_v4 *)(st + 0x30) = *(vu0_v4 *)(st + 0x10);
            *(vu0_v4 *)(st + 0x20) = *(vu0_v4 *)(st + 0x10);
        }
    }
    if (m[0x20] < 8) {
        if (*(s32 *)(st + 0x70) != 0) {
            func_L01_0032BA88(m);
        }
    }
    if (900.0f < func_L01_0040C018(m + 0x10, &D_001A4C60)) {
        func_L01_0032DDE0(m);
    }
    func_L01_004026A0(func_L01_0032CAB0, m);
}
/* localdecomp:end func_L01_0032AFB0 */
