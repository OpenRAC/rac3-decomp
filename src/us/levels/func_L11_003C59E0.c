#include "common.h"

/* NTSC-U Obani Moons camera has a 300-frame timer and a threshold of 20. */
/* localdecomp:start func_L11_003C59E0 */
typedef struct {
    u8 pad_0[0x70];
    u8 *follow;              /* 0x70 */
    u8 pad_74[0x84 - 0x74];
    s16 record_index;        /* 0x84 */
    s16 cls;                 /* 0x86 */
    u8 pad_88[0x94 - 0x88];
    s32 player;              /* 0x94 */
} CU_3C59E0;

typedef struct {
    u8 pad_0[0x20];
    s32 state;               /* 0x20 */
    f32 f24;                 /* 0x24 */
    s32 ids[6];              /* 0x28 */
    f32 f40;                 /* 0x40 */
    f32 f44;                 /* 0x44 */
    f32 f48;                 /* 0x48 */
    f32 f4C;                 /* 0x4C */
    s32 timer;               /* 0x50 */
} M_3C59E0;

typedef struct {
    f32 x, y, z;             /* 0x00 */
    u8 pad_C[0x1C - 0xC];
    M_3C59E0 *m;             /* 0x1C */
} R_3C59E0;

typedef struct {
    u8 pad_0[0x80];
    f32 pos[4];              /* 0x80 */
    u8 pad_90[0xB0 - 0x90];
    f32 posB0[4];            /* 0xB0 */
    u8 pad_C0[0x170 - 0xC0];
    f32 f170;                /* 0x170 */
    u8 pad_174[0x46E - 0x174];
    u8 b46E;                 /* 0x46E */
    u8 pad_46F[0x4F0 - 0x46F];
    f32 f4F0;                /* 0x4F0 */
    u8 pad_4F4[0x1434 - 0x4F4];
    s16 h1434;               /* 0x1434 */
    u8 pad_1436[0x25C0 - 0x1436];
    u8 *f25C0;               /* 0x25C0 */
    s32 f25C4;               /* 0x25C4 */
    u8 pad_25C8[0x25CC - 0x25C8];
    s32 f25CC;               /* 0x25CC */
    u8 pad_25D0[0x25E4 - 0x25D0];
    u8 vehicle_mode;         /* 0x25E4 */
} H_3C59E0;

extern H_3C59E0 D_001A4BE0;
typedef struct { u8 pad_100[0x100]; f32 right_x; f32 right_y; } P_3C59E0;

extern u8 *D_L11_001DE604;
extern u8 D_L11_001E1780[];
extern s32 D_L11_001D673C;
extern s32 D_001D545C;
extern s32 D_001A71A4[];
extern P_3C59E0 *D_001D52FC;
__asm__(".extern D_L11_001DE990, 4");
extern s32 D_L11_001DE990;
extern u8 D_001A4C60[];
extern u8 D_001A4C90[];

extern f32 D_L11_001DE4E4_sda;
__asm__(".extern D_L11_001DE4E4_sda, 4");
extern f32 D_L11_001DE4E8_sda;
__asm__(".extern D_L11_001DE4E8_sda, 4");
extern f32 D_L11_001DE4EC_sda;
__asm__(".extern D_L11_001DE4EC_sda, 4");
extern f32 D_L11_001DE4F0_sda;
__asm__(".extern D_L11_001DE4F0_sda, 4");
extern f32 D_L11_001DE4F4_sda;
__asm__(".extern D_L11_001DE4F4_sda, 4");
extern f32 D_L11_001DE4F8_sda;
__asm__(".extern D_L11_001DE4F8_sda, 4");
extern f32 D_L11_001DE4FC_sda;
__asm__(".extern D_L11_001DE4FC_sda, 4");
extern f32 D_L11_001DE500_sda;
__asm__(".extern D_L11_001DE500_sda, 4");
extern f32 D_L11_001DE504_sda;
__asm__(".extern D_L11_001DE504_sda, 4");
extern f32 D_L11_001DE508_sda;
__asm__(".extern D_L11_001DE508_sda, 4");
extern f32 D_L11_001DE50C_sda;
__asm__(".extern D_L11_001DE50C_sda, 4");
extern f32 D_L11_001DE510_sda;
__asm__(".extern D_L11_001DE510_sda, 4");

extern f32 func_003887C8(void *, void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_00388398(void *);
extern s32 func_L01_003E6C58(u8 *);
extern s32 func_L01_003E6CA8(u8 *);
extern f32 func_L01_0044E300(void *);
extern void func_L01_003E6FF0(s32);
extern void func_L01_003E6F00(s32, s32);
extern void func_L01_003E7028(s32);
extern void func_L01_003E6F38(s32, f32, f32);
extern void func_L01_003E73D0(s32, f32 *, f32, f32);
extern f32 func_L01_0050C4A0(f32, f32, f32);
extern void func_L01_003E6F90(s32, f32, f32);
extern void func_L11_003C1500(s32, f32, f32);
extern void func_L01_003E6DF0(s32, s32, f32, f32);
extern void func_L01_003E6D50(s32, s32, f32, f32);
extern void func_L01_003E6DA8(s32, f32, f32);
extern void func_L01_003E6EC8(s32, f32);

void func_L11_003C59E0(CU_3C59E0 *cam)
{
    R_3C59E0 *r;
    M_3C59E0 *m;
    CU_3C59E0 *u2;
    u8 *u;
    u8 *gc;
    P_3C59E0 *pad;
    f32 v[4];
    s32 n;
    s32 i;
    s32 id;

    r = (R_3C59E0 *)(cam->record_index * 0x20 + (u32)D_L11_001DE604);
    m = r->m;
    if (m->state == 0) {
        if (!D_L11_001D673C &&
            (D_001D545C != 0x10 || D_001A71A4[0] != 0x86))
            return;
        v[0] = r->x;
        v[1] = r->y;
        v[2] = r->z;
        v[3] = 0.0f;
        m->f24 = func_003887C8(v, D_001A4C90);
        m->state = 1;
        return;
    }

    gc = (u8 *)D_L11_001E1780 + cam->player * 0x460;
    u = *(u8 **)(gc + 0x50);
    if (*(s16 *)(u + 0x86) != 0 ||
        !(D_L11_001D673C ||
          (D_001D545C == 0x10 && D_001A71A4[0] == 0x86))) {
        if (func_L01_0044E300((u8 *)D_L11_001E1780 + cam->player * 0x460) >
            D_L11_001DE510_sda) {
            if (D_001D545C != 0xB)
                D_L11_001DE990 = 3;
        } else if (D_001D545C != 0xB) {
            D_L11_001DE990 = 0;
        }
        func_L01_003E6C58((u8 *)cam);
        return;
    }

    if (func_L01_003E6CA8((u8 *)cam) <= 0)
        return;
    i = 0;
    do {
        id = m->ids[i];
        if (id < 0)
            break;
        if (func_0037E0F0(D_001A4C60, id, 0) != 0) {
            func_L01_003E6F90(cam->player, 0.04f, 0.2f);
            func_L01_003E6D50(cam->player, 0, m->f40, 0.003f);
            func_L01_003E6DA8(cam->player, m->f44, 0.003f);
            return;
        }
        i++;
    } while (i < 6);

    if (D_001A4BE0.vehicle_mode == 2) {
        if (D_001A4BE0.h1434 != 0 || D_001A4BE0.f25C4 == 0x5F ||
            __builtin_fabsf(D_001D52FC->right_x) >= 0.3f ||
            __builtin_fabsf(D_001D52FC->right_y) >= 0.3f) {
            func_L01_003E6FF0(cam->player);
            func_L01_003E6F00(cam->player, 0);
        }
    } else {
        func_L01_003E6FF0(cam->player);
        func_L01_003E6F00(cam->player, 0);
    }
    func_L01_003E7028(cam->player);
    func_L01_003E6F38(cam->player, D_L11_001DE4E8_sda, 0.2f);
    if (func_00388398(&m->timer) != 0 && !(0.005f < D_001A4BE0.f170)) {
        func_L01_003E73D0(cam->player, (f32 *)((u8 *)D_001A4BE0.f25C0 + 0xC0),
                          0.0052359877f, 0.0f);
    }
    if (__builtin_fabsf(D_001D52FC->right_x) >= 0.3f ||
        __builtin_fabsf(D_001D52FC->right_y) >= 0.3f)
        m->timer = 300;

    {

        if (D_001A4BE0.vehicle_mode == 2) {
            /* Retail reads the player index through the incoming $s3 before it loads
             * the camera into that register. Florana's func_L02_003C5310 has the same lookup. */
            u8 *gc2 = (u8 *)D_L11_001E1780 + u2->player * 0x460;
            u2 = *(CU_3C59E0 **)(gc2 + 0x50);
            *(s32 *)(u2->follow + 0x270) = 2;
            n = 0;
            if (D_001A4BE0.b46E)
                n = (s32)func_L01_0050C4A0(90.0f, D_001A4BE0.f4F0, -1.0f);
            if (D_001A4BE0.f25C4 == 0x5F &&
                (!D_001A4BE0.b46E || n >= 20)) {
                func_L01_003E6F38(u2->player, 0.5f, 1.0f);
                func_L01_003E6F90(u2->player, 0.05f, 0.2f);
                func_L11_003C1500(u2->player, 0.04f, 0.0f);
                func_L01_003E6DF0(u2->player, 0, D_L11_001DE508_sda, 0.005f);
                func_L01_003E6D50(u2->player, 1, D_L11_001DE4FC_sda, 0.01f);
                func_L01_003E6DA8(u2->player, D_L11_001DE500_sda, 0.01f);
                {
                    f32 radians_per_degree = 0.017453292f;
                    func_L01_003E6EC8(u2->player, D_L11_001DE50C_sda * radians_per_degree);
                }
            } else {
                f32 f;
                f32 a;
                f32 b;
                f32 t;
                func_L01_003E6DF0(u2->player, 0, D_L11_001DE504_sda, 0.03f);
                if (D_001A4BE0.f25CC == 2)
                    func_L01_003E6F90(u2->player, 0.04f, 0.2f);
                else
                    func_L01_003E6F90(u2->player, 0.015f, 0.2f);
                f = func_003887C8(D_001A4C60, D_001A4C60 + 0x30);
                f = f - m->f24;
                if (D_L11_001DE4E4_sda < f)
                    f = D_L11_001DE4E4_sda;
                else if (f < 0.0f)
                    f = 0.0f;
                t = f / D_L11_001DE4E4_sda;
                a = (D_L11_001DE4F4_sda - D_L11_001DE4EC_sda) * t + D_L11_001DE4EC_sda;
                b = (D_L11_001DE4F8_sda - D_L11_001DE4F0_sda) * t + D_L11_001DE4F0_sda;
                func_L01_003E6D50(u2->player, 1, a, 0.005f);
                func_L01_003E6DA8(u2->player, b, 0.005f);
            }
            {
                f32 f;
                f = func_L01_0044E300((u8 *)D_L11_001E1780 + u2->player * 0x460);
                if (D_L11_001DE510_sda < f)
                    D_L11_001DE990 = 3;
                else
                    D_L11_001DE990 = 0;
            }
            return;
        }

        if (D_001A4BE0.f25C4 == 0x86) {
            func_L01_003E6F90(cam->player, 0.05f, 0.2f);
            func_L11_003C1500(cam->player, 0.04f, 0.0f);
            if (D_001D545C == 0x10) {
                func_L01_003E6DF0(cam->player, 0, 0.5f, 0.04f);
                func_L01_003E6D50(cam->player, 0, 4.0f, 0.002f);
                func_L01_003E6DA8(cam->player, 2.0f, 0.04f);
            } else {
                func_L01_003E6DF0(cam->player, 0, 1.0f, 0.04f);
                func_L01_003E6D50(cam->player, 0, 2.0f, 0.002f);
                func_L01_003E6DA8(cam->player, 7.0f, 0.04f);
            }
            return;
        }

        if (D_001A4BE0.f25CC == 2) {
            if (D_001D545C == 0xB) {
                func_L01_003E6D50(cam->player, 0, 4.0f, 0.003f);
                func_L01_003E6DA8(cam->player, 7.5f, 0.003f);
            }
            func_L01_003E6F90(cam->player, 0.04f, 0.2f);
        } else {
            func_L01_003E6F90(cam->player, 0.015f, 0.2f);
        }

        if (D_001A4BE0.f25CC == 5) {
            func_L01_003E6D50(cam->player, 0, 4.0f, 0.003f);
            func_L01_003E6DA8(cam->player, 6.0f, 0.003f);
            if (D_001D545C == 0xB) {
                func_L01_003E6D50(cam->player, 0, 4.0f, 0.003f);
                func_L01_003E6DA8(cam->player, 7.5f, 0.003f);
            }
            return;
        }

    }
    {
        f32 f;
        f32 a;
        f32 b;
        f32 t;
        f = func_003887C8(D_001A4BE0.pos, D_001A4BE0.posB0);
        f = f - m->f24;
        if (D_001D545C == 0xB) {
            if (f > 31.0f)
                f -= 31.0f;
            else if (f > 29.0f)
                f -= 29.0f;
            else if (f > 17.0f)
                f -= 17.0f;
        }
        if (f > D_L11_001DE4E4_sda)
            f = D_L11_001DE4E4_sda;
        else if (f < 0.0f)
            f = 0.0f;
        t = f / D_L11_001DE4E4_sda;
        if (D_001D545C == 0xB) {
            m->f40 = 7.0f;
            m->f44 = 4.0f;
        }
        a = (m->f48 - m->f40) * t + m->f40;
        b = (m->f4C - m->f44) * t + m->f44;
        func_L01_003E6D50(cam->player, 0, a, 0.003f);
        func_L01_003E6DA8(cam->player, b, 0.003f);
    }
    return;
}
/* localdecomp:end func_L11_003C59E0 */
