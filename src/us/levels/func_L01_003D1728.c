/* NTSC-U counterpart of func_L01_003D3100 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "structs/hero.h"

extern struct Hero D_001A4BE0;
extern u8 D_001A4C60[];
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_003D1728 */
typedef struct {
    u8 p0[0xB0];
    s32 xB0;
    u8 pB4[0x168 - 0xB4];
    u8 x168[0x18];
    s32 x180;
    u8 p184[4];
    s32 x188;
} P_003D3100;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 p21[0x21];
    u8 x42;
    u8 p43[5];
    f32 x48;
    u8 p4C[0x14];
    u8 x60;
    u8 p61[7];
    P_003D3100 *p68;
    u8 p6C[0x10];
    s16 x7C;
    u8 p7E[0x42];
    vu0_v4 xC0;
    u8 pD0[0x20];
    vu0_v4 xF0;
} M_003D3100;
typedef struct { u8 p0[0x18]; void *w18; u8 p1C[4]; vu0_v4 v20; } T_003D3100;
typedef struct { u8 p0[1]; u8 b1; u8 p2[0xEE]; } R_003D3100;
extern T_003D3100 D_L01_001EAA80;
extern R_003D3100 D_L01_002C5640[];
extern u8 D_001425C0[];
extern void *D_L01_001DB02C;
extern s32 D_L01_001D6740;
extern s32 D_L01_001D673C;
extern void func_00388E38(void *, void *);
extern void func_003BF360(void *, void *);
extern void func_L01_004493C0(void *, s32, void *, void *, void *, void *);
extern void func_00388BD0(void *, void *);
extern s32 func_L01_00444358(void *, s32, s32);
extern s32 func_00388398(s32 *);
extern void func_L01_003D2870(void *);
extern f32 func_00388A28(f32, f32);
extern void func_L01_00444070(void *, f32);
extern void func_L01_00441FB8(u8 *, s32, s32);
extern f32 func_0037E250(f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_L01_0044AF40(void *, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_003D22B0(u8 *);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_L01_004424B0(void *, f32, f32, void *, f32, f32);
extern f32 func_00388800(void *, void *);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern void func_00388830(vu0_v4 *, vu0_v4 *, f32);
extern s32 func_L01_00457590(void *, void *, f32);
extern void func_003BE860(void *, void *, s32, s32, f32);
extern s32 func_003D00C0(void);
extern void func_L01_0044E010(void *, void *, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
typedef struct { u8 p0[0x368]; s16 mode; } Hero_003D3100;

void func_L01_003D1728(M_003D3100 *obj)
{
    P_003D3100 *p = obj->p68;
    vu0_v4 a, b;
    f32 angle, r;
    s32 m;

    if (obj->state != 0 && D_L01_001DB02C != 0) {
        f32 mtx[16];
        {
        func_00388E38(mtx, &obj->xC0);
        func_003BF360(mtx, &a);
        func_L01_004493C0(obj, (s32)D_L01_001DB02C, &obj->pos, &a, &obj->pos, &b);
        func_00388BD0(&obj->xC0, &b);
        obj->xF0 = b;
        }
    }
    m = func_L01_00444358(obj, 0x8010000, 0);
    if (func_00388398(&p->x188) || m) {
        func_L01_003D2870(obj);
    }
    if (((R_003D3100 *)((u8 *)D_L01_002C5640 + D_001425C0[0x8F] * 0xF0))->b1 >= 2) {
        obj->x7C = 3;
    }
    angle = func_00388A28(obj->pos.x - D_001A4BE0.pos.x, obj->pos.y - D_001A4BE0.pos.y);
    if (((Hero_003D3100 *)&D_001A4BE0)->mode == 0 && D_L01_001D673C == 0) {
        func_L01_00444070(obj, 0.4f);
    }
    switch (obj->state) {
    case 0:
        func_L01_00441FB8((u8 *)obj, 1, -1);
        break;
    case 1:
        if (obj->x60 & 2) {
            r = func_0037E250(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003BE4F0(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) func_003BE4F0(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) func_003BE4F0(obj, 2, 0, 10);
        }
        if (func_L01_0044AF40(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)D_L01_002C5640 + D_001425C0[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_0039FE80(0, 0, obj);
                    func_L01_003D22B0((u8 *)obj);
                }
            }
        }
        if (obj->x42 == 2) {
            func_L01_004424B0(obj, func_00389380(obj->xF0.z, 3.1415927f), 0.000339369581f, p->x168, 0.000436332339f, 0.0261799414f);
        }
        if (func_00388800(&obj->pos, D_001A4C60) < 2.0f && D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
            func_L01_00441FB8((u8 *)obj, 2, -1);
            func_003BE4F0(obj, 3, 0, 10);
            obj->x48 = 0.75f;
        }
        if (func_00388398(&p->x180) && D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
            if (func_0037E1D8(2)) {
                func_L01_00441FB8((u8 *)obj, 5, -1);
                p->x180 = func_0037E208(400, 600);
                func_003BE4F0(obj, 3, 0, 10);
                obj->x48 = 0.75f;
            } else {
                func_L01_00441FB8((u8 *)obj, 6, -1);
                p->x180 = func_0037E208(180, 360);
                func_003BE4F0(obj, 4, 0, 10);
            }
        }
        break;
    case 6:
        if (obj->x60 & 2) {
            func_003BE4F0(obj, 4, 0, 10);
        }
        if (func_00388398(&p->x180)) {
            func_L01_00441FB8((u8 *)obj, 1, -1);
            p->x180 = func_0037E208(120, 600);
            func_003BE4F0(obj, func_0037E1D8(2), 0, 10);
        }
        break;
    case 5:
        if (obj->x60 & 2) {
            func_003BE4F0(obj, 3, 0, 10);
            obj->x48 = 0.75f;
        }
        if (func_00388800(&obj->pos, D_001A4C60) < 2.0f) {
            func_L01_00441FB8((u8 *)obj, 2, -1);
            obj->x48 = 0.1f;
            func_003BE4F0(obj, 3, 0, 10);
        }
        if (func_00388398(&p->x180)) {
            func_L01_00441FB8((u8 *)obj, 1, -1);
            p->x180 = func_0037E208(400, 600);
        }
        {
            vu0_v4 c;
            func_L01_004424B0(obj, func_00389380(obj->xF0.z, func_0037E250(-45.0f, 45.0f) * 0.017453292f), 0.000145444108f, p->x168, 0.000436332339f, 0.0130899707f);
            func_00388830(&b, &obj->xC0, 10.0f);
            vec_add_ba(&a, &obj->pos, &b);
            c = obj->pos;
            func_L01_00457590(obj, &a, obj->xF0.z);
            if (p->xB0 >= 10) {
                func_L01_004424B0(obj, func_00389380(obj->xF0.z, 3.1415927f), 0.000387850945f, p->x168, 0.000436332339f, 0.0130899707f);
            }
        }
        break;
    case 2:
        if (func_00388800(&obj->pos, D_001A4C60) < 2.0f) {
            vu0_v4 c;
            func_L01_004424B0(obj, func_00389380(obj->xF0.z, func_0037E250(-30.0f, 30.0f) * 0.017453292f), 0.000145444108f, p->x168, 0.000436332339f, 0.0130899707f);
            func_00388830(&b, &obj->xC0, 10.0f);
            vec_add_ba(&a, &obj->pos, &b);
            c = obj->pos;
            func_L01_00457590(obj, &a, obj->xF0.z);
            if (p->xB0 >= 10) {
                func_L01_004424B0(obj, func_00389380(obj->xF0.z, 3.1415927f), 5.8177644e-05f, p->x168, 0.000436332339f, 0.0130899707f);
            } else if (func_00389468(angle, obj->xF0.z) > 0.5235988f) {
                func_L01_004424B0(obj, angle, 0.000387850945f, p->x168, 0.000436332339f, 0.0130899707f);
            }
        } else {
            obj->x48 = 1.0f;
            func_L01_00441FB8((u8 *)obj, 1, -1);
        }
        break;
    case 9:
        func_003BE860(&obj->pos, &obj->pos, 0, 0, 0.5f);
        {
            s32 mode = func_003D00C0();
            if (mode > 0 && mode != 10 && mode != 7 && D_L01_001D6740 == 0) {
                func_L01_003D2870(obj);
                return;
            }
        }
        func_L01_00441FB8((u8 *)obj, 8, -1);
        break;
    case 4:
        {
            vu0_v4 d, e, f;
            func_L01_0044E010(obj, &d, 0);
            func_00388830(&d, &d, 4.0f);
            vec_add_ba(&e, &obj->pos, &d);
            func_00388830(&d, &d, -1.0f);
            vec_add_ba(&f, &obj->pos, &d);
            if (func_003CE740(&f, &e, 0, obj, 0) && D_L01_001EAA80.w18 != D_001A4BE0.hero_moby) {
                obj->pos = D_L01_001EAA80.v20;
            }
        }
        {
            s32 mode = func_003D00C0();
            if (mode > 0 && mode != 10 && mode != 7 && D_L01_001D6740 == 0) {
                func_L01_003D2870(obj);
                return;
            }
        }
        if (D_L01_001D673C != 0) {
            func_L01_00441FB8((u8 *)obj, 8, -1);
        } else {
            func_L01_00441FB8((u8 *)obj, 0, -1);
        }
        if (obj->x60 & 2) {
            r = func_0037E250(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003BE4F0(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) func_003BE4F0(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) func_003BE4F0(obj, 2, 0, 10);
        }
        if (func_L01_0044AF40(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)D_L01_002C5640 + D_001425C0[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_0039FE80(0, 0, obj);
                    func_L01_003D22B0((u8 *)obj);
                }
            }
        }
        if (func_00388398(&p->x188)) {
            func_L01_003D2870(obj);
            return;
        }
        break;
    case 7:
    case 8:
        if (obj->x60 & 2) {
            r = func_0037E250(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003BE4F0(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) func_003BE4F0(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) func_003BE4F0(obj, 2, 0, 10);
        }
        if (func_L01_0044AF40(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)D_L01_002C5640 + D_001425C0[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_0039FE80(0, 0, obj);
                    func_L01_003D22B0((u8 *)obj);
                }
            }
        }
        if (func_00388398(&p->x188)) {
            func_L01_003D2870(obj);
            return;
        }
        break;
    }
    if (D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
        vu0_v4 t;
        s32 mode;
        t = obj->pos;
        t.z += 0.5f;
        obj->pos.z = func_003BE7F0(&t, 0, 0, 0.5f);
        mode = func_003D00C0();
        if (mode > 0 && mode != 10 && mode != 7 && mode != 2 && D_L01_001D6740 == 0) {
            func_L01_003D2870(obj);
        }
    }
}
/* localdecomp:end func_L01_003D1728 */
