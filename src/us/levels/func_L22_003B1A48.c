/* NTSC-U counterpart of func_L22_003B3228 (src/levels/shared/L22_003B3228.c). */
#include "common.h"

/* localdecomp:start func_L22_003B1A48 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B3228;
typedef struct { u8 pad0[0x10]; u8 b10; } A_003B3228;
typedef struct { u8 pad0[0x48]; A_003B3228 *p48; u8 pad4C[8]; A_003B3228 *p54; A_003B3228 *p58; } C_003B3228;

typedef struct M_003B3228 {
    u8 pad0[0x10];
    V4_003B3228 pos;
    u8 state;
    u8 pad21[3];
    C_003B3228 *cls;
    u8 pad28[0x1A];
    u8 anim;
    u8 anim2;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    struct P_003B3228 *pv;
    u8 pad6C[0x28];
    u8 prev;
    u8 b95;
    u16 h96;
    u8 pad98[0x12];
    s16 hAA;
    u8 padAC[6];
    u16 hB2;
    u8 padB4[0xC];
    V4_003B3228 vel;
    u8 padD0[0x28];
    f32 fF8;
} __attribute__((aligned(16))) M_003B3228;

typedef struct P_003B3228 {
    u8 pad0[0x3E];
    u8 b3E;
    u8 pad3F[0x20];
    u8 b5F;
    u8 pad60[0x1C0];
    V4_003B3228 v220;
    M_003B3228 *m230;
    s16 h234;
    u8 pad236[0x152];
    s32 w388;
    u8 pad38C[0x10];
    s32 w39C;
    u8 pad3A0[0xA0];
    s32 w440;
    f32 f444;
    f32 f448;
    u8 pad44C[4];
    s32 w450;
    s32 w454;
    s32 w458;
    s32 w45C;
    s32 w460;
    u8 pad464[4];
    s32 w468;
    u8 pad46C[4];
    s32 w470;
    s32 w474;
    u8 pad478[4];
    M_003B3228 *m47C;
    s32 w480;
    s32 w484;
    u8 pad488[8];
    s32 w490;
    s32 w494;
    s32 w498;
    s32 w49C;
    s32 w4A0;
    s32 w4A4;
    s32 w4A8;
    s32 w4AC;
    s32 w4B0;
    s32 w4B4;
    s32 w4B8;
    s32 w4BC;
    s32 w4C0[8];
    u8 pad4E0[8];
    f32 f4E8;
    u8 pad4EC[0x24];
    V4_003B3228 v510;
    u8 pad520[8];
    f32 f528;
    u8 pad52C[8];
    s32 w534;
    s32 w538;
} P_003B3228;

typedef struct {
    s32 w0;
    s32 w4[16];
    s32 w44[16];
    s32 w84[16];
    s32 wC4;
    s32 wC8[16];
    s32 w108[16];
    s32 w148[16];
} S_003B3228;
typedef struct { s32 v[16]; } L_003B3228;

typedef struct { u8 pad0[0x30]; V4_003B3228 v30; u8 pad40[0x40]; } R_003B3228;

typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 y84;
    u8 pad88[0xEC];
    f32 f174;
    u8 pad178[0xA90];
    s32 wC08;
    u8 padC0C[0x19B4];
    M_003B3228 *m25C0;
    s32 w25C4;
    u8 pad25C8[0x240];
    M_003B3228 *m2808;
} H_003B3228;
extern H_003B3228 D_001A4BE0;
extern V4_003B3228 D_001A4C60;
typedef struct { u8 pad0[0x2AC]; u16 h2AC; u8 pad2AE[6]; s32 w2B4; } G_003B3228;
extern G_003B3228 D_001A7E18;
extern u8 D_001BBE90[];
extern s32 D_001CCFD0[];
extern s32 D_L22_002E79B0_003B1A48[];
extern S_003B3228 D_L22_002BA430_003B1A48[];
extern s32 D_L22_001E1FC0_003B1A48[2];
extern s32 D_L22_001E2000_003B1A48[2];
extern s32 D_L22_001E2040_003B1A48[2];
extern s32 D_L22_001DE568_003B1A48[2];
extern s32 D_001D545C;
extern u8 *D_001D52FC;
extern M_003B3228 *D_001A71A0;
extern s32 D_L22_001D6694_003B1A48;
extern u8 *D_L22_001DFD9C_003B1A48;
extern R_003B3228 *D_L22_001DFE80_003B1A48;
extern s32 D_L22_001E1FB8_003B1A48;
extern s32 D_L22_001E2080_003B1A48;
extern s32 D_L22_001E2084_003B1A48;
extern f32 D_L22_001E0F24_003B1A48;
extern s32 D_L22_001E0F20_003B1A48;

extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_00388398(s32 *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_0039FE80(s32, s32, M_003B3228 *);
extern void func_003BD9A0(M_003B3228 *, s32, void *);
extern void func_003BE4F0(M_003B3228 *, s32, s32, s32);
extern f32 func_003BE7F0(f32, void *, s32, s32);
extern void func_003BEB58(f32, void *, void *, void *);
extern void func_003BEC60(void *, f32, f32, f32, f32, void *);
extern void func_L01_003154D8(M_003B3228 *, s32, void *);
extern void func_L03_00502C58_003B1A48(M_003B3228 *);
extern void func_L01_003E94A0(s32, void *);
extern void func_L01_003E9510(s32, void *);
extern void func_L01_00402498(void *, M_003B3228 *);
extern f32 func_L01_0040C040(void *, void *);
extern void func_L01_00417F60(s32, s32);
extern void func_L01_00418028(void);
extern f32 func_L01_00436500(M_003B3228 *);
extern void func_L01_00441E00(M_003B3228 *, s32, s32, s32, s32);
extern void func_L01_00441FB8(M_003B3228 *, s32, s32);
extern s32 func_L01_00442F20(M_003B3228 *, s32, s32);
extern void func_L01_00443790(f32, f32, f32, M_003B3228 *, s32, s32, s32, s32, s32);
extern s32 func_L01_0044AF40(f32, M_003B3228 *);
extern void func_L01_0044F2E8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_00451078(M_003B3228 *, void *);
extern s32 func_L01_00452EC8(M_003B3228 *);
extern s32 func_L01_00452EF0(M_003B3228 *);
extern void func_L01_00452F40(void *, s32);
extern s32 func_L01_00452F60(void *);
extern s32 func_L01_00457440(M_003B3228 *, void *);
extern void func_L01_004574A0(f32, M_003B3228 *, void *);
extern void func_L01_004576E8(M_003B3228 *);
extern s32 func_L01_00457708(f32, M_003B3228 *);
extern void func_L01_00457728(M_003B3228 *, void *);
extern void func_L01_00458A08(f32, M_003B3228 *);
extern void func_L01_00458A70(f32, f32, f32, f32, M_003B3228 *);
extern s32 func_L01_00458AE0(M_003B3228 *, s32);
extern void func_L01_0050BB98(f32, s32, s32);
extern s32 func_L01_0050DAC0(void);
extern void func_L02_003A30F0_003B1A48(M_003B3228 *);
extern f32 func_L05_0043DD10(f32, f32, f32);
extern s32 func_L22_003B46A8(u8 *);
extern void func_L22_003B5340(M_003B3228 *);
extern s32 func_L22_003B54E0(M_003B3228 *, M_003B3228 *);
extern void func_L22_003B5698(M_003B3228 *, s32);
extern void func_L22_003B5900(void);
extern s32 func_L22_003B5980(M_003B3228 *, M_003B3228 *);
extern void func_L22_003B6840(M_003B3228 *);
extern void func_L22_003B6AE0(M_003B3228 *);
extern void func_L22_0041D4C8(s32, s32);
extern void func_L01_004FC518_003B1A48(s32, s32);


void func_L22_003B1A48(M_003B3228 *m) {
    P_003B3228 *p = m->pv;
    V4_003B3228 vv[7];
    s32 n;

    if (func_L22_003B46A8((u8 *)m) != 0) {
        func_L03_00502C58_003B1A48(m);
        return;
    }
    if (D_001D545C == 0x16 && p->w538 == 0) {
        func_L01_00442F20(m, 0x1BA0, 0x1A4E);
        p->w538 = 1;
    }
    if (p->w460 == 0 && p->h234 == 1) {
        M_003B3228 *o = D_001A71A0;
        if (o != 0 && (o->hAA == 0x173B || o->hAA == 0x1A4E)) {
            p->h234 = 0;
        }
    }
    switch (m->b95) {
    case 0:
        if (func_L01_00452F60(D_L22_001DFD9C_003B1A48 + (p->w470 << 8)) != 0) {
            func_L01_00441FB8(m, 4, 1);
            if (m->anim2 != 0) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
            }
        }
        break;
    case 1:
        if (func_L01_00452EF0(m) != 0 && p->w458 == 0) {
            p->w458 = func_0037E208(0, 20);
        }
        if (p->h234 == 1 && func_00388398(&p->w458) != 0 && D_001D545C != 0x16) {
            if (m->anim2 != 4) {
                func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 10);
            }
            func_L01_00441FB8(m, 8, 3);
            if (p->w474 != -1) {
                func_L01_00441FB8(m, 5, -1);
            }
        } else if (p->w45C != 0 && func_00388398(&p->w458) != 0) {
            func_L01_00441FB8(m, m->state, 2);
            p->w45C = 0;
            if (p->w450 < 0x12C) {
                p->w450 = func_0037E208(0x1E0, 0x258);
            }
        }
        {
            s32 ok = 1;
            if (p->w534 != -1 && D_001D545C == 0x16) {
                if (*(s32 *)(*(u8 **)(D_L22_001DFD9C_003B1A48 + (p->w534 << 8) + 0x68) + 0x130) != 0) {
                    ok = 0;
                }
            }
            if (func_L22_003B54E0(m, p->m230) != 0 && ok) {
                if (D_001D545C == 0x16) {
                    func_L01_00418028();
                }
                func_L01_00441FB8(m, 0x12, 5);
            }
        }
        break;
    case 2:
        if (p->h234 == 1) {
            if (m->anim2 != 4) {
                func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 10);
            }
            func_L01_00441FB8(m, 8, 3);
        } else if (p->w450 == 0) {
            func_L01_00441FB8(m, m->state, 1);
        }
        if (func_L22_003B54E0(m, p->m230) != 0) {
            if (D_001D545C == 0x16) {
                func_L01_00418028();
            }
            func_L01_00441FB8(m, 0x12, 5);
        }
        break;
    case 3:
        if (p->h234 != 1 && func_L01_00452EF0(m) == 0) {
            func_L01_00441FB8(m, 0x10, 2);
            if (m->anim2 != 1) {
                func_003BE4F0(m, 1, 0, 10);
            }
            p->w450 = func_0037E208(0x30C, 0x384);
        }
        break;
    case 4:
        {
            s32 r = func_L01_00451078(m, (u8 *)p + 0x160);
            if (r & 1) {
                func_L02_003A30F0_003B1A48(m);
                func_L01_003154D8(m, 0, func_L03_00502C58_003B1A48);
                return;
            }
            if (r & 2) {
                if (p->h234 == 1) {
                    func_L01_00441FB8(m, 8, 3);
                } else {
                    func_L01_00441FB8(m, 7, 2);
                    p->w450 = func_0037E208(0x244, 0x258);
                }
            }
        }
        break;
    case 5:
            {
            if (p->h234 == 1 || D_001A4BE0.m25C0 == 0
                || (D_001A4BE0.m25C0->hAA != 0x173B && D_001A4BE0.m25C0->hAA != 0x1A4E)
                || (D_001A4BE0.w25C4 == 0x52 && m->state >= 0x15)) {
                func_L01_00441FB8(m, 0x1D, -1);
            }
        }
        p->w39C = p->w388;
        func_L01_0044F2E8(0, 5, 0, 1, 0, 0, 0);
        break;
    }
    switch (m->state) {
    case 4:
        if (func_L01_00452EC8(m) != 0) {
            if (m->prev == 0x1D) {
                if (m->anim2 != 2) {
                    func_003BE4F0(m, 2, 0, 10);
                }
            } else if (m->anim2 != 0) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
            }
        }
        func_L01_00457708(m->fF8, m);
        if (m->anim == m->anim2 && (m->b60 & 2)) {
                {
                if (p->m230 != 0 && (D_001A4BE0.m25C0 == 0
                    || (D_001A4BE0.m25C0->hAA != 0x173B && D_001A4BE0.m25C0->hAA != 0x1A4E))) {
                    s32 x;
                    func_0037E1D8(2);
                    x = func_0037E1D8(2) ? 1 : 2;
                    func_003BE4F0(m, x, 0, func_0037E208(6, 12));
                } else if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
            }
        }
        break;
    case 2:
        if (func_L01_00452EF0(m) != 0) {
            p->f4E8 = m->pos.z;
        }
        if (m->anim == 5) {
            f32 t = func_L01_00436500(m);
            if (t > 2.0f && t < 10.0f) {
                func_00388830(&vv[2], &m->vel, 0.0f);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t > 2.0f) {
                func_003BEC60(&vv[0].z, p->f4E8 + 1.2f, 0.112500004f, 0.1875f, 0.075f, &p->w440);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                func_L01_00457728(m, &vv[1]);
                func_L01_00458A08(func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y), m);
            }
        }
        if (m->b60 & 2) {
            p->w440 = 0;
            func_L01_00441FB8(m, 3, -1);
            if (m->anim2 != 8) {
                func_003BE4F0(m, 8, 0, 0);
            }
        }
        break;
    case 3:
        {
            f32 t = func_L01_00436500(m);
            if (t < 22.0f) {
                func_00388830(&vv[2], &m->vel, 0.0f);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t < 15.0f) {
                func_L01_00458A08(func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y), m);
                func_003BEC60(&vv[0].z, func_003BE7F0(0.5f, &m->pos, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &p->w440);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                func_L01_00457728(m, &vv[1]);
            }
            if (m->b60 & 2) {
                p->w440 = 0;
                func_L01_00441FB8(m, 8, -1);
                if (m->anim2 != 4) {
                    func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 8);
                }
            }
        }
        break;
    case 5:
        if (func_L01_00452EC8(m) != 0) {
            func_L01_00458A70(0.002222222276f, 0.04166666791f, 0.00698131742f, 0.209439531f, m);
        }
        func_L01_00458A70(0.002222222276f, 0.04166666791f, 0.00698131742f, 0.209439531f, m);
        if (func_L01_00458AE0(m, p->w474) != 0 || func_00388800(&m->pos, &p->v220) < 6.0f) {
            func_L01_00441FB8(m, 8, -1);
        }
        break;
    case 8:
        {
            V4_003B3228 *tgt;
            if (func_L01_00452EC8(m) != 0) {
                func_L01_00458A70(0.002222222276f, 0.04166666791f, 0.00698131742f, 0.209439531f, m);
            }
            tgt = &p->v220;
            func_L01_004574A0(p->f448, m, tgt);
            if (func_00388800(&m->pos, tgt) < 1.85f) {
                if (func_00389468(m->fF8, func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y)) < 0.34906584f) {
                    func_L01_00441FB8(m, 0xA, -1);
                    if (m->anim2 != 5) {
                        func_003BE4F0(m, 5, 1, 4);
                    }
                }
            }
        }
        break;
    case 10:
        if (func_L01_00452EF0(m) != 0) {
            p->f4E8 = m->pos.z;
        }
        if (m->anim == 5) {
            f32 t = func_L01_00436500(m);
            if (t > 2.0f && t < 10.0f) {
                func_00388830(&vv[2], &m->vel, 0.09375f);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t > 5.0f) {
                vv[2] = m->pos;
                if (p->b5F != 0) {
                    func_L01_00443790(0.5f, 1.0f, 0.75f, m, 1, 0x10000, 0, 1, 0);
                } else {
                    func_L01_00443790(0.5f, 1.0f, 0.75f, m, 1, 1, 0, 1, 0);
                }
                func_003BEC60(&vv[0].z, p->f4E8 + 0.6f, 0.112500004f, 0.1875f, 0.075f, &p->w440);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                func_L01_00457728(m, &vv[1]);
            } else {
                func_L01_00457708(m->fF8, m);
            }
        } else {
            func_L01_00457708(m->fF8, m);
        }
        if (m->b60 & 2) {
            p->w440 = 0;
                {
                if (D_001A4BE0.m2808 == m) {
                    func_L01_00441FB8(m, 0xC, -1);
                    if (m->anim2 != 6) {
                        func_003BE4F0(m, 6, 0, 0);
                    }
                } else {
                    func_L01_00441FB8(m, 0xB, -1);
                    if (m->anim2 != 8) {
                        func_003BE4F0(m, 8, 0, 0);
                    }
                }
            }
        }
        break;
    case 11:
        {
            f32 t;
            if (func_L01_00452EC8(m) != 0) {
                p->f444 = 0.083333336f;
            }
            t = func_L01_00436500(m);
            if (t > 15.0f) {
                p->f444 -= 0.004f;
            }
            if (t < 22.0f) {
                func_00388830(&vv[2], &m->vel, p->f444);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t < 15.0f) {
                func_003BEC60(&vv[0].z, func_003BE7F0(0.5f, &m->pos, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &p->w440);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                func_L01_00457728(m, &vv[1]);
            } else {
                func_L01_00457708(m->fF8, m);
            }
            if (m->b60 & 2) {
                p->w440 = 0;
                func_L01_00441FB8(m, 0xD, -1);
                if (m->anim2 != 1) {
                    func_003BE4F0(m, 1, 8, 8);
                }
            }
        }
        break;
    case 12:
        {
            f32 t = func_L01_00436500(m);
            if (t < 7.0f) {
                func_00388830(&vv[2], &m->vel, 0.0f);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t < 7.0f) {
                func_003BEC60(&vv[0].z, func_003BE7F0(0.5f, &m->pos, 0, 0), 0.028571429f, 0.12857144f, 0.057142857f, &p->w440);
            }
            if (t < 7.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                func_L01_00457728(m, &vv[1]);
            } else {
                func_L01_00457708(m->fF8, m);
            }
            if (func_L01_0044AF40(10.0f, m) != 0) {
                p->w440 = 0;
                func_L01_00441FB8(m, 0xE, -1);
                if (m->anim2 != 7) {
                    func_003BE4F0(m, 7, 1, 4);
                }
            }
        }
        break;
    case 14:
        if (func_L01_00452EC8(m) != 0) {
            p->f4E8 = m->pos.z;
        }
        if (m->anim == 7) {
            f32 t = func_L01_00436500(m);
            if (t > 2.0f) {
                if (t < 18.0f) {
                    func_00388830(&vv[2], &m->vel, -0.084375f);
                    vec_add_ba(&vv[0], &m->pos, &vv[2]);
                }
            }
            if (t > 2.0f && t < 12.0f) {
                func_003BEC60(&vv[0].z, p->f4E8 + 1.0f, 0.1f, 0.2f, 0.1f, &p->w440);
            }
            if (t == 12.0f) {
                p->w440 = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                func_003BEC60(&vv[0].z, func_003BE7F0(0.5f, &m->pos, 0, 0), 0.027777778f, 0.33333334f, 0.25f, &p->w440);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                func_L01_00457728(m, &vv[1]);
            } else {
                func_L01_00457708(m->fF8, m);
            }
            if (m->b60 & 2) {
                if (func_0037E1D8(10) == 0) {
                    if (m->anim2 != 0xD) {
                        func_003BE4F0(m, 0xD, 0, 8);
                    }
                    func_L01_00441FB8(m, 0xF, -1);
                } else {
                    func_L01_00441FB8(m, 8, -1);
                    if (m->anim2 != 4) {
                        func_003BE4F0(m, 4, 0, 6);
                    }
                }
            }
        }
        break;
    case 15:
        func_L01_00457708(m->fF8, m);
        if (m->b60 & 2) {
            func_L01_00441FB8(m, 8, -1);
            if (m->anim2 != 4) {
                func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 6);
            }
        }
        break;
    case 13:
        if (func_L01_00452EC8(m) != 0) {
            p->w458 = 0;
        }
        func_L01_00457708(m->fF8, m);
        if (m->anim == 1) {
            f32 f;
            func_003BD9A0(m, 0, &vv[3]);
            f = func_00388A28(vv[5].x, vv[5].y);
            if (func_00389468(f, func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y)) < 0.43633232f) {
                p->w458 = m->h96 + 5;
            }
                {
                if ((p->w458 != 0 && m->h96 == p->w458) || D_001A4BE0.f174 > 0.03333333507f) {
                    if (m->anim2 != 4) {
                        func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 6);
                    }
                    func_L01_00441FB8(m, 8, -1);
                }
            }
        }
        if (m->b60 & 2) {
            if (m->anim2 != 2) {
                func_003BE4F0(m, 2, 0, 6);
            }
            func_L01_00441FB8(m, 0x10, -1);
        }
    case 16:
        if (func_L01_00452EC8(m) != 0) {
            p->w458 = 0;
        }
        func_L01_00457708(m->fF8, m);
        if (m->anim == 2) {
            f32 f;
            func_003BD9A0(m, 0, &vv[0]);
            f = func_00388A28(vv[2].x, vv[2].y);
            if (func_00389468(f, func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y)) < 0.43633232f) {
                p->w458 = m->h96 + 5;
            }
                {
                if (p->h234 == 1 && ((p->w458 != 0 && m->h96 == p->w458) || D_001A4BE0.f174 > 0.03333333507f)) {
                    if (m->anim2 != 4) {
                        func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 6);
                    }
                    func_L01_00441FB8(m, 8, -1);
                }
            }
        }
        if (m->b60 & 2) {
            if (m->anim2 != 0) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
            }
            func_L01_00441FB8(m, 4, -1);
        }
        break;
    case 18:
        {
            f32 f;
            if (func_L01_00452EC8(m) != 0) {
                p->w454 = func_0037E208(0x1E, 0x32);
            }
            f = func_00388A28(p->m230->pos.x - m->pos.x, p->m230->pos.y - m->pos.y);
            func_L01_00457708(func_00388A28(p->m230->pos.x - m->pos.x, p->m230->pos.y - m->pos.y), m);
            if (func_00389468(f, m->fF8 > 0.08726646f ? 1.0f : 0.0f) != 0.0f) {
                if (m->anim2 != 3) {
                    func_003BE4F0(m, 3, func_0037E1D8(m->cls->p54->b10), 10);
                }
            } else if (m->anim2 != 0) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
            }
            if (func_00388398(&p->w454) != 0) {
                func_L01_00441FB8(m, 0x13, -1);
            }
        }
        break;
    case 19:
        if (func_L01_00452EC8(m) != 0) {
            if (m->anim2 != 0x17) {
                func_003BE4F0(m, 0x17, 0, 10);
            }
            m->f48 = func_0037E250(0.8f, 1.2f);
        }
        func_L01_00457708(func_00388A28(p->m230->pos.x - m->pos.x, p->m230->pos.y - m->pos.y), m);
        if (p->w4C0[0] > 0 && p->w4A0 == 0) {
            if (m->anim2 == 0x17 && m->anim == m->anim2 && (m->b60 & 2)) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
                func_L22_003B5698(m, 1);
                func_L01_00441FB8(m, 0x14, -1);
            }
        } else if (m->anim2 == 0x17 && m->anim == m->anim2 && (m->b60 & 2)) {
            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
            func_L01_00441FB8(m, 4, 1);
        }
        break;
    case 20:
        {
            s32 cnt;
            u32 v;
            vv[0] = D_L22_001DFE80_003B1A48[p->w4B4].v30;
            cnt = 1;
            vv[1] = D_L22_001DFE80_003B1A48[p->w4B8].v30;
            if ((D_001A7E18.w2B4 & (cnt << D_001D545C)) == 0) {
                func_L01_00417F60(0xB96, 0x39);
            }
            {
                f32 off = D_L22_001E0F24_003B1A48 * -80.0f + 0.5f;
                f32 z = 0.0f;
                if (D_L22_001E0F20_003B1A48 != 0) {
                    off = off + z;
                } else {
                    off = off + z;
                }
                func_L22_0041D4C8(off, 1);
            }
            if (func_L01_00452EC8(m) != 0) {
                p->w4AC = 0;
                p->w4A4 = 0;
                break;
            }
            cnt = 0;
            if (m->anim2 == 0x17) {
                if (m->anim == m->anim2 && (m->b60 & 2)) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
                }
            } else if (func_L01_0040C040(&vv[0], &m->pos) < 0.1f) {
                R_003B3228 *r = D_L22_001DFE80_003B1A48;
                f32 f;
                vv[2] = r[p->w4B4].v30;
                vv[3] = r[p->w4B8].v30;
                vv[4] = r[p->w4BC].v30;
                f = func_00388A28(vv[3].x - vv[2].x, vv[3].y - vv[2].y);
                f = func_L05_0043DD10(f, func_00388A28(vv[4].x - vv[2].x, vv[4].y - vv[2].y), 0.25f);
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
                }
                func_L01_00457708(f, m);
                cnt = 1;
            } else {
                if (m->anim2 != 3) {
                    func_003BE4F0(m, 3, func_0037E1D8(m->cls->p54->b10), 8);
                }
                func_L01_00457440(m, &vv[0]);
            }
                {
                if (D_001A4BE0.w25C4 == 0x58) {
                    cnt++;
                } else if (func_L01_0050DAC0() == 2) {
                    func_L01_004FC518_003B1A48(0x58, 1);
                }
            }
            v = *(u32 *)(D_001D52FC + 0x1A0);
            if (v & 0x10) {
                D_001A7E18.h2AC = 0xFFFF;
                func_L01_00418028();
                func_L01_00441FB8(m, 0x1D, -1);
            } else if ((v & 0x40) && cnt >= 2) {
                D_001A7E18.h2AC = 0xFFFF;
                func_L01_00418028();
                p->w498 = 0;
                func_L01_00441FB8(m, 0x15, -1);
            }
        }
        break;
    case 21:
        {
            S_003B3228 *s = &D_L22_002BA430_003B1A48[p->w4C0[p->w498]];
            if (func_L01_00452EC8(m) != 0) {
                vv[0] = D_L22_001DFE80_003B1A48[p->w4BC].v30;
                vv[3] = m->pos;
                vv[4] = D_001A4C60;
                func_003BEB58(0.75f, &vv[2], &vv[3], &vv[4]);
                vv[2].z += 0.25f;
                qzero(&vv[1]);
                vv[1].y = -func_00388A28(func_00388800(&vv[0], &vv[2]), vv[2].z - vv[0].z);
                vv[1].z = func_00388A28(vv[2].x - vv[0].x, vv[2].y - vv[0].y);
                func_L01_003E94A0(0, &vv[0]);
                func_L01_003E9510(0, &vv[1]);
                p->w490 = 0;
                p->w49C = -120;
                p->w484 = 1;
                D_L22_001E2084_003B1A48 = -1;
                D_L22_001E1FB8_003B1A48 = -1;
                D_L22_001E2080_003B1A48 = -1;
                func_L22_003B6840(m);
            }
            if (++p->w49C >= -30) {
                s32 r = func_L22_003B5980(m, p->m230);
                s32 nw = r;
                s32 k;
                if (r >= 0 && D_L22_001E2080_003B1A48 <= 0 && D_L22_001E1FB8_003B1A48 >= 0) {
                    if (p->w49C < D_L22_001E2000_003B1A48[D_L22_001E1FB8_003B1A48] + 10) {
                        s32 t = D_L22_001E2080_003B1A48;
                        nw = t;
                    }
                }
                if (nw != D_L22_001E2080_003B1A48) {
                    if (nw > 0) {
                        s32 i = D_L22_001E1FB8_003B1A48 + 1;
                        p->w480 = 1;
                        D_L22_001E1FC0_003B1A48[i] = p->w49C;
                        D_L22_001E2000_003B1A48[i] = p->w49C;
                        D_L22_001E2040_003B1A48[i] = nw;
                        D_L22_001E1FB8_003B1A48 = i;
                        if (s->w84[i] == 0) {
                            if (nw == s->w4[i]) {
                                func_0039FE80(D_L22_001DE568_003B1A48[nw - 1], 0, m);
                            }
                        }
                    } else if (s->w84[D_L22_001E1FB8_003B1A48] > 0) {
                        if (D_L22_001E2080_003B1A48 > 0) {
                            func_0039FE80(D_L22_001DE568_003B1A48[D_L22_001E2080_003B1A48 - 1], 0, m);
                        }
                    }
                    D_L22_001E2080_003B1A48 = nw;
                } else if (nw > 0 && s->w84[D_L22_001E1FB8_003B1A48] != 0) {
                    D_L22_001E2000_003B1A48[D_L22_001E1FB8_003B1A48] = p->w49C;
                }
                k = 0;
                if (s->w4[0] > 0) {
                    do {
                        if (D_L22_001E1FB8_003B1A48 < k) {
                            D_L22_001E2084_003B1A48 = (s->w44[k] < p->w49C - 10) ? k : D_L22_001E2084_003B1A48;
                        } else {
                            s32 c0 = D_L22_001E1FC0_003B1A48[k];
                            s32 t2 = D_L22_001E2000_003B1A48[k];
                            L_003B3228 *w = (L_003B3228 *)s->w44;
                            if (c0 + 10 < *(s32 *)((u8 *)s + 0x44 + k * 4)) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                            if (t2 != p->w49C) {
                                if (t2 + 10 < s->w44[k] + s->w84[k]) {
                                    D_L22_001E2084_003B1A48 = k;
                                }
                            }
                            if (D_L22_001E2000_003B1A48[k] - 10 > w->v[k] + *(s32 *)((u8 *)s + 0x84 + k * 4)) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                            if (D_L22_001E2040_003B1A48[k] != s->w4[k]) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                        }
                        k++;
                    } while (s->w4[k] > 0);
                }
                if (D_L22_001E2084_003B1A48 >= 0) {
                    func_0039FE80(0x24, 0, m);
                    func_L01_00441FB8(m, 0x17, -1);
                } else if (D_L22_001E2080_003B1A48 == 0 && D_L22_001E1FB8_003B1A48 + 1 >= k) {
                    func_L01_00441FB8(m, 0x16, -1);
                }
            }
        }
        break;
    case 22:
        {
            S_003B3228 *s = &D_L22_002BA430_003B1A48[p->w4C0[p->w498]];
            u8 *v;
            if (func_L01_00452EC8(m) != 0) {
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
                p->w4B0 = func_0037E1D8(2) + 1;
                p->w4AC = s->w0;
                func_L22_003B6840(m);
            }
            if (m->h96 == 0x3C) {
                func_L22_003B6840(m);
                if (p->w4B0 > 0) {
                    func_L01_0050BB98(12.0f, func_0037E1D8(8) + 6, 0);
                    p->w4B0--;
                    m->h96 = func_0037E208(0, 0x1E);
                } else {
                    func_L01_0050BB98(12.0f, 1, 0);
                }
            }
            v = D_001D52FC;
            p->w49C++;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                func_L01_00441FB8(m, 0x18, -1);
            }
        }
        break;
    case 25:
        {
            S_003B3228 *s = &D_L22_002BA430_003B1A48[p->w4C0[p->w498]];
            u8 *v;
            if (func_L01_00452EC8(m) != 0) {
                func_L01_0050BB98(12.0f, 1, 0);
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
                p->w4AC = s->wC4;
                func_L22_003B6840(m);
            }
            v = D_001D52FC;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                func_L01_00441FB8(m, 0x1C, -1);
            }
        }
        break;
    case 23:
        {
            u8 *v;
            if (func_L01_00452EC8(m) != 0) {
                p->w4B0 = func_0037E1D8(2) + 1;
                func_L01_0050BB98(12.0f, func_0037E208(0, 3) + 0xE, 0);
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
                p->w4AC = func_0037E208(0, 8) + 0xA28;
                func_L22_003B6840(m);
            } else {
                                if (((D_001A4BE0.wC08 & 2) && D_001A4BE0.m25C0->anim2 != 0) || ((m->b60 & 2) && m->anim2 != 0)) {
                    if (p->w4B0 >= 2) {
                        func_L01_0050BB98(12.0f, func_0037E208(0, 3) + 0xE, 0);
                        p->w4B0--;
                    } else if (p->w4B0 == 1) {
                        func_L01_0050BB98(12.0f, 1, 0);
                        if (m->anim2 != func_0037E208(0x13, 0x16)) {
                            func_003BE4F0(m, func_0037E208(0x13, 0x16), 0, 10);
                        }
                        p->w4B0--;
                    } else {
                        func_L01_0050BB98(12.0f, 1, 0);
                        if (m->anim2 != 0) {
                            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                        }
                    }
                }
            }
            v = D_001D52FC;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                func_L01_00441FB8(m, 0x1A, -1);
            }
        }
        break;
    case 26:
        {
            u8 *v;
            if (func_L01_00452EC8(m) != 0) {
                func_L01_0050BB98(10.0f, 1, 0);
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
                p->w4AC = 0x15F3;
                func_L22_003B6840(m);
                if ((p->w4A4 + 1) % 5 == 0 && p->w4C0[p->w498] < 4 && D_L22_002E79B0_003B1A48[0] == 0
                    && D_L22_002E79B0_003B1A48[9] == -1 && D_001CCFD0[0x1B] == 0 && D_001CCFD0[9] == D_L22_002E79B0_003B1A48[9]
                    && D_001CCFD0[0x25] == 0) {
                    D_L22_002E79B0_003B1A48[9] = 0xB96;
                    D_L22_002E79B0_003B1A48[10] = 0x39;
                }
            }
            if ((*(u32 *)(D_001D52FC + 0x1A0) & 0x40) && !(*(u32 *)(D_001D52FC + 0x1AC) & 0x40)) {
                func_L01_00441FB8(m, 0x1B, -1);
            } else if ((*(u32 *)(D_001D52FC + 0x1A0) & 0x10) && !(*(u32 *)(D_001D52FC + 0x1AC) & 0x10)) {
                func_L01_00441FB8(m, 0x1D, -1);
            }
        }
        break;
    case 24:
        {
            S_003B3228 *s = &D_L22_002BA430_003B1A48[p->w4C0[p->w498]];
            s32 k;
            s32 t;
            s32 x;
            if (func_L01_00452EC8(m) != 0) {
                func_L01_0050BB98(12.0f, 1, 0);
                p->w4AC = s->wC4;
                vv[0] = D_L22_001DFE80_003B1A48[p->w4BC].v30;
                vv[3] = m->pos;
                vv[4] = D_001A4C60;
                func_003BEB58(0.25f, &vv[2], &vv[3], &vv[4]);
                vv[2].z += 0.25f;
                qzero(&vv[1]);
                vv[1].y = -func_00388A28(func_00388800(&vv[0], &vv[2]), vv[2].z - vv[0].z);
                vv[1].z = func_00388A28(vv[2].x - vv[0].x, vv[2].y - vv[0].y);
                func_L01_003E94A0(0, &vv[0]);
                func_L01_003E9510(0, &vv[1]);
                p->w494 = 0;
                p->w49C = 0;
                func_L22_003B6840(m);
            }
            k = 0;
            n = p->w49C + 1;
            p->w49C = n;
            {
                s32 dur = s->w148[p->w494];
                s32 val;
                s32 end;
                t = s->w108[p->w494];
                val = s->wC8[p->w494];
                end = t + dur;
                if (t <= n && n <= end) {
                    k = val;
                } else if (end < n) {
                    p->w494++;
                }
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            if (m->anim2 != x) {
                func_003BE4F0(m, x, 0, 0xC);
            }
            if (m->h96 >= 0x79 && (*(u32 *)(D_001D52FC + 0x1A0) & 0x40)) {
                func_L01_00441FB8(m, 0x1C, -1);
            }
        }
        break;
    case 27:
        if (func_L01_00452EC8(m) != 0) {
            p->w4A4++;
            func_L01_0050BB98(20.0f, 1, 0);
            func_L22_003B6840(m);
        }
        if (p->w468 == 0 && p->w4A4 >= 5) {
            func_L01_00441FB8(m, 0x1D, -1);
        } else {
            func_L01_00441FB8(m, 0x15, -1);
        }
        break;
    case 28:
        if (func_L01_00452EC8(m) != 0 && m->anim2 != 0) {
            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
        }
        func_L01_0050BB98(20.0f, 1, 0);
        func_L22_003B6840(m);
        p->w4A4 = 0;
        if (++p->w498 < 8 && p->w4C0[p->w498] > 0) {
            func_L01_00441FB8(m, 0x15, -1);
        } else {
            p->w4A0++;
            if (m->hB2 & 1) {
                u8 *q = &D_001BBE90[((s16)m->hB2 >> 1) + (D_001D545C << 10)];
                if (((*q >> 4) & 7) != 7) {
                    *q += 0x10;
                }
            } else {
                u8 *q = &D_001BBE90[((s16)m->hB2 >> 1) + (D_001D545C << 10)];
                if ((*q & 7) != 7) {
                    *q += 1;
                }
            }
            if (D_001D545C == 0x16) {
                if (m->hB2 & 1) {
                    u8 *q = &D_001BBE90[((s16)m->hB2 >> 1) + (D_001D545C << 10)];
                    if (((*q >> 4) & 7) != 7) {
                        *q += 0x10;
                    }
                } else {
                    u8 *q = &D_001BBE90[((s16)m->hB2 >> 1) + (D_001D545C << 10)];
                    if ((*q & 7) != 7) {
                        *q += 1;
                    }
                }
            }
            p->b3E = 1;
            if (p->w4A8 >= 0) {
                func_L01_00452F40(D_L22_001DFD9C_003B1A48 + (p->w4A8 << 8), 1);
            }
            func_L01_00441FB8(m, 0x1D, -1);
        }
        break;
    case 29:
        func_L22_003B5698(m, 0);
        break;
    case 6:
        if (func_L01_00452EC8(m) != 0 && m->anim2 != 0) {
            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 6);
        }
        if (fabs_asm(p->f528 - m->fF8) < 0.08726646f) {
            S_003B3228 *s = &D_L22_002BA430_003B1A48[p->w498];
            s32 k = 0;
            s32 t;
            s32 x;
            s32 fl;
            s32 st;
            n = p->w49C + 1;
            p->w49C = n;
            {
                s32 dur = s->w84[p->w494];
                s32 val;
                s32 end;
                t = s->w44[p->w494];
                val = s->w4[p->w494];
                end = t + dur;
                if (t <= n && n <= end) {
                    k = val;
                } else if (end < n) {
                    p->w494++;
                }
            }
            if (!(1 < (u32)(D_L22_001D6694_003B1A48 - 1))) {
                k = 0;
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            st = D_001A4BE0.w25C4;
            fl = 0;
            if (st != 0x58) {
                if (st != 0x74) {
                    fl = 1;
                }
            }
            if (m->anim2 != x) {
                func_L01_00441E00(m, x, 0, 0xC, fl ? 0 : 0x10);
            }
            if (s->w4[p->w494] < 0 || (p->m47C != 0 && p->m47C->b95 != 1)) {
                func_L01_00441FB8(m, 4, -1);
            }
        } else {
            func_L01_00458A08(p->f528, m);
        }
        break;
    case 30:
        if (func_L01_00452EC8(m) != 0 && m->anim2 != 3) {
            func_003BE4F0(m, 3, func_0037E1D8(m->cls->p54->b10), 10);
        }
        if (func_L01_00457440(m, &p->v510) == 0x80) {
            func_L01_00441FB8(m, 0x1F, -1);
        }
        break;
    case 31:
        if (func_L01_00452EC8(m) != 0 && m->anim2 != 3) {
            func_003BE4F0(m, 3, func_0037E1D8(m->cls->p54->b10), 10);
        }
        if (fabs_asm(p->f528 - m->fF8) < 0.08726646f) {
            func_L01_00441FB8(m, 0x21, -1);
        } else {
            func_L01_00458A08(p->f528, m);
        }
        break;
    case 32:
        if (m->h96 >= 0x1E) {
            func_L01_00452F40(m, 1);
            func_L01_00441FB8(m, 0x21, -1);
        }
        break;
    case 33:
        if (m->anim2 != 0) {
            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
        }
        func_L01_004576E8(m);
        func_L01_00441FB8(m, 4, 1);
        break;
    }
    {
        H_003B3228 *h = &D_001A4BE0;
        f32 f = func_00388A28(D_L22_001DFE80_003B1A48[p->w4B8].v30.x - m->pos.x, D_L22_001DFE80_003B1A48[p->w4B8].v30.y - m->pos.y);
        f32 g = func_00388A28(h->x80 - m->pos.x, h->y84 - m->pos.y);
        if ((u32)(m->b95 - 1) < 2 && p->w4C0[0] > 0 && p->w4A0 == 0 && h->m25C0 != 0
            && ((h->m25C0)->hAA == 0x173B || (h->m25C0)->hAA == 0x1A4E)) {
            if (func_00389468(g, f) < 2.0943952f && func_00388800(&m->pos, &(h->m25C0)->pos) < 5.0f) {
                func_L01_00402498(func_L22_003B5900, m);
            }
        }
        if (m->b95 == 5) {
            func_L22_003B6AE0(m);
        }
        func_L22_003B5340(m);
    }
}
/* localdecomp:end func_L22_003B1A48 */
