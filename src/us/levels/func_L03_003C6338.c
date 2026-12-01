/* NTSC-U counterpart of func_L03_003C81D0 (src/levels/shared/L03_003C81D0.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L03_003C6338 */
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x98 - 0x90];
    f32 f98;
    u8 pad9C[0x238 - 0x9C];
    s32 f238;
    u8 pad23C[0x360 - 0x23C];
    s32 f360;
    u8 pad364[0x1228 - 0x364];
    s32 f1228;
    u8 pad122C[0x1318 - 0x122C];
    s32 f1318;
    u8 pad131C[0x25C0 - 0x131C];
    u8 *moby;
    s32 state;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 body_kind;
    u8 pad25E5[0x25F8 - 0x25E5];
    s32 f25F8;
    u8 pad25FC[0x2604 - 0x25FC];
    s32 f2604;
    u8 pad2608[0x288C - 0x2608];
    s16 f288C;
    u8 pad288E[0x2920 - 0x288E];
} Hero_003C81D0;
extern Hero_003C81D0 D_001A4BE0;
extern u8 *D_001D52FC;
extern u8 D_001A30B0[];
extern u8 D_001425C0[];
extern s32 D_001427F0[];
extern s16 D_001426A0[];
extern s32 D_L03_00242940[];
extern s32 D_L03_002E5330[];
extern f32 D_L03_001DEEE0[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEE0, 4");
typedef struct {
    u8 pad0[0x8A];
    u16 max;
    u8 pad8C[0xF0 - 0x8C];
} __attribute__((aligned(16))) R_003C81D0;
extern R_003C81D0 D_L03_002C4A00[];
typedef struct {
    s32 list[4];
    s32 timer;
    s32 f14;
    u8 f18[4];
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} M_003C81D0;

extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_004FC518(s32, s32);
extern s32 func_00388398(void *);
extern f32 func_L01_0040C040(void *, void *);
extern void func_L01_0044F2E8(s32, s32, s32, s32, s32, s32, s32);
extern f32 func_L01_004C5828(void);
extern void func_L01_004C5900(void);
extern s32 func_L01_00452EC8(void *);
extern void func_L03_003C6A68(void);
extern void func_L03_003C6A80(u8 *m);
extern void func_003888C8(void *, void *, void *);
extern void func_L01_0050DA68(void *, s32, f32);
extern s32 func_L01_0050DAC0(void);
extern void func_L01_00500F10(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_0037DC58(void);
extern s32 func_L01_005107D0(s32);
extern void func_L01_00422BD0(s32);
extern void func_0039BEC0_003C6338(s32, s32, s32, s32, s32);
extern void func_L02_003C3A40(s32);
extern void func_L01_003EAB30(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void func_L01_0044EB38(void *, void *, s32, s32, f32);

void func_L03_003C6338(u8 *a0) {
    M_003C81D0 *m = *(M_003C81D0 **)(a0 + 0x68);
    s32 r;
    s32 t;
    u8 *e;
    s32 idx;
    f32 f;

    switch (a0[0x20]) {
    case 0:
        *(f32 *)(a0 + 0x2C) = *(f32 *)(*(u8 **)(a0 + 0x24) + 0x24) * 1.65f;
        *(f32 *)(a0 + 0x48) = 0.5f;
        m->timer = 0;
        func_L01_00441FB8(a0, 1, -1);
        break;
    case 1:
        if (m->f14 != 0 && D_001A4BE0.state != 0x74) {
            m->f14 = 0;
            func_L01_004FC518(0, 0);
            D_001A4BE0.f25F8 = m->f1C;
            D_001A4BE0.f2604 = m->f20;
        }
        if (D_001A4BE0.body_kind == 0 && D_001A4BE0.f288C == 0 && func_00388398(&m->timer) &&
            D_L03_002E5330[0] == 0 && D_L03_002E5330[9] == -1 &&
            func_L01_0040C040(a0 + 0x10, &D_001A4BE0.pos) < 1.5f && D_001A4BE0.f360 != 0) {
            f = D_001A4BE0.f98;
            if (-1.5707964f < f && f < 1.5707964f) {
                func_L01_0044F2E8(0, 1, 0x8BB, 1, 0, 0, 0);
                if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                    if (func_L01_004C5828() != 0.0f) {
                        R_003C81D0 t;
                        func_L01_004C5900();
                        D_001427F0[0x16]++;
                        t = D_L03_002C4A00[D_001425C0[0x16]];
                        if (t.max < D_001427F0[0x16]) {
                            D_001427F0[0x16] = t.max;
                        }
                    }
                    func_L01_00441FB8(a0, 3, -1);
                }
            }
        }
        break;
    case 2:
        if (func_L01_00452EC8(a0)) {
            *(vu0_v4 *)(&D_001A4BE0.pos) = *(vu0_v4 *)(a0 + 0x10);
            D_001A4BE0.pos.z += 0.2f;
            func_L01_004FC518(0x74, 1);
            m->timer = 0x32;
        }
        ((void (*)(u8 *))func_L03_003C6A68)(a0);
        if (func_00388398(&m->timer)) {
            func_L01_00441FB8(a0, 3, -1);
        }
        break;
    case 3:
        D_001A4BE0.f238 = 0x25;
        if (func_L01_00452EC8(a0)) {
            vu0_v4 v;
            m->f1C = D_001A4BE0.f1228;
            m->f20 = D_001A4BE0.f1318;
            func_003888C8(&v, D_L03_001DEEE0, a0 + 0xC0);
            vec_add_ab(&v, &v, a0 + 0x10);
            func_L01_0050DA68(&v, 0, *(f32 *)(a0 + 0xF8));
        }
        r = func_L01_0050DAC0();
        if (r == 2 && D_001A4BE0.moby[0x42] == D_001A4BE0.moby[0x43]) {
            D_001A4BE0.f2604 = r;
            D_001A4BE0.f25F8 = 1;
            func_L01_00441FB8(a0, 4, -1);
            break;
        }
        if ((*(u16 *)(a0 + 0x96))++ >= 0x12D) {
            func_L01_00500F10(0);
            D_001A4BE0.f25F8 = m->f1C;
            D_001A4BE0.f2604 = m->f20;
            func_L01_00441FB8(a0, 1, -1);
        } else if (r == 0) {
            D_001A4BE0.f25F8 = m->f1C;
            D_001A4BE0.f2604 = m->f20;
            func_L01_00441FB8(a0, 1, -1);
        }
        break;
    case 4:
        if (func_L01_00452EC8(a0)) {
            func_L01_004FC518(0x74, 1);
            if (a0[0x43] != 1) {
                func_003BE4F0(a0, 1, 0, 0);
            }
            a0[0xBC] = 0;
        }
        ((void (*)(u8 *))func_L03_003C6A68)(a0);
        if (a0[0x60] & 2) {
            if (a0[0x43] != 2) {
                func_003BE4F0(a0, 2, 0, 0);
            }
            m->f28 = func_0037DC58();
            func_L01_005107D0(0);
            if (func_0037DC58() != m->f28) {
                func_L01_00422BD0(D_001426A0[0]);
            }
            ((s32 (*)(s32, s32, s32, s32, s32))func_0039BEC0_003C6338)(5, 1, 3, 0, 0);
            a0[0xBC] = 1;
        } else if ((t = a0[0xBC]) == 1) {
            func_L01_004FC518(0x74, 1);
            if (D_L03_00242940[0x768 / 4] != 0) {
                func_L02_003C3A40(m->list[D_L03_00242940[0x768 / 4] - 1]);
                func_L01_003EAB30(m->list[D_L03_00242940[0x768 / 4] - 1]);
                D_L03_00242940[0x768 / 4] = 0;
                m->f14 = t;
                if (m->f24 == -1 || *(u8 **)((e = D_001A30B0 + (m->f24 << 7)) + 0xDC) != a0 || e[0xD0] == 0) {
                    m->f24 = func_0039FE80(4, 4, a0);
                }
                func_0039FE80(5, 0, a0);
                func_L01_00441FB8(a0, 5, -1);
            } else {
                if (a0[0x43] != 3) {
                    func_003BE4F0(a0, 3, 0, 0);
                }
                m->f14 = 0;
                if (func_0037DC58() != m->f28) {
                    func_L01_005107D0(m->f28);
                    func_L01_00422BD0(D_001426A0[0]);
                }
                func_L01_00441FB8(a0, 6, -1);
            }
        }
        break;
    case 5:
        if (func_L01_00452EC8(a0)) {
            func_L01_00422BD0(D_001426A0[0]);
            m->timer = 0xDC;
        }
        ((void (*)(u8 *))func_L03_003C6A68)(a0);
        func_L03_003C6A80(a0);
        if (func_00388398(&m->timer)) {
            idx = m->f24;
            if (idx != -1 && *(u8 **)((e = D_001A30B0 + (idx << 7)) + 0xDC) == a0 && e[0xD0] != 0) {
                func_0039FB08(idx);
            }
            m->f24 = -1;
            if (a0[0x43] != 3) {
                func_003BE4F0(a0, 3, 0, 0);
            }
            func_L01_00441FB8(a0, 6, -1);
        }
        break;
    case 6:
        ((void (*)(u8 *))func_L03_003C6A68)(a0);
        if (a0[0x60] & 2) {
            if (a0[0x43] != 0) {
                func_003BE4F0(a0, 0, 0, 0);
            }
            m->timer = m->f14 ? 240 : 120;
            if (m->f14 == 0) {
                func_L01_004FC518(0, 0);
                D_001A4BE0.f25F8 = m->f1C;
                D_001A4BE0.f2604 = m->f20;
            }
            func_L01_00441FB8(a0, 1, -1);
        }
        break;
    }
    if (a0[0x31] != 0) {
        func_L01_0044EB38(a0, m->f18, 0x7FA0A0A0, 0x7F505050, 0.139626354f);
    }
}
/* localdecomp:end func_L03_003C6338 */
