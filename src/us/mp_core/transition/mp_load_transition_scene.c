#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_00294A58 (src/mp_core/transition/scene.c): 5 -> 6 */

/* localdecomp:start func_U_00294A48 */
#include "vu0.h"
__asm__(".extern D_U_00240474, 16");
__asm__(".extern D_U_00244728, 16");
__asm__(".extern D_U_00244730, 16");
__asm__(".extern D_U_002443E4, 16");
__asm__(".extern D_U_002443E5, 16");
__asm__(".extern D_U_002443E6, 16");
__asm__(".extern D_U_002443E8, 16");
__asm__(".extern D_U_002443EC, 16");
__asm__(".extern D_U_002443F0, 16");
__asm__(".extern D_U_002443F4, 16");
__asm__(".extern D_U_00244B50, 16");
__asm__(".extern D_U_00244A90, 16");
__asm__(".extern D_U_00244738, 16");
__asm__(".extern D_U_00240470, 4");
__asm__(".extern D_U_002437E4, 4");
__asm__(".extern D_U_002437E8, 4");
__asm__(".extern D_U_002437F0, 4");
typedef struct {
    s32 f0; s32 f4; s32 f8; u8 pC[4]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; s32 f28; u8 p2C[4];
    s32 f30; u8 p34[4]; s32 f38; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C; s32 f50; s32 f54; s32 f58;
    s32 f5C; s32 f60; s32 f64; s32 f68; u8 p6C[0x28]; s32 f94; s32 f98;
} TransitionSceneHeaderMp;
typedef struct { s32 f0; u16 f4; u8 p6[0xA]; } TransitionTextureEntryMp;
typedef struct { s32 f0; s32 f4; s32 f8; u8 pC[4]; u8 f10[0x10]; } TransitionMobyClassEntryMp;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 f24; } TransitionFogSettingsMp;

extern f32 D_U_00244390[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00244390, 16");
extern s32 D_U_00244398[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00244398, 16");
extern s32 D_U_00240470;
extern s32 D_U_00240474;
extern s32 D_U_00247680[];
typedef struct { u8 p0[0x20]; s32 f20; u8 p24[0x10]; s32 f34; } VramLayoutSceneMp;
extern VramLayoutSceneMp D_U_001FC5D0;
typedef struct { u8 p0[0x2E]; s16 f2E; u8 p30[8]; unsigned long f38; } TransitionStateSceneMp;
extern TransitionStateSceneMp mp_core_transition_state_us;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1288[0x30]; struct { s32 a; s32 b; } f12B8[1]; } G_001F0A00_0060AE30;
extern G_001F0A00_0060AE30 D_U_001F0B80;
extern s32 D_U_002437E4;
extern s32 D_U_002437E8;
extern s32 D_U_002437F0;
extern s32 D_U_0025A1F0[];
extern unsigned long D_U_0024D0C0[];
extern u8 D_U_00242190[];
extern s32 D_U_00244A40;
extern s32 D_U_00244A4C;
extern s32 D_U_002443C4;
extern s32 D_U_0025A5F0[];
extern unsigned long D_U_002446B0[];
extern u8 D_U_0024CE40[];
extern u8 D_U_0024CF40[];
extern u8 D_U_0024CA40[];
extern u8 D_U_00242900[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00242900, 16");
extern u8 D_U_0024D580[];
extern s32 D_U_002448B0;
typedef struct { s32 f0; s32 f4; } P_0060AE30;
extern P_0060AE30 D_U_00244728;
extern P_0060AE30 D_U_00244730;
extern u8 D_U_00246200[];
extern u8 D_U_002443E4;
extern u8 D_U_002443E5;
extern u8 D_U_002443E6;
extern f32 D_U_002443E8;
extern f32 D_U_002443EC;
extern f32 D_U_002443F0;
extern f32 D_U_002443F4;
extern s32 D_U_00245410[];
extern f32 D_U_00244B50;
extern s32 D_U_00244A90;
extern s32 D_U_00244738;

extern void func_U_002859A0(void);
extern void func_U_0027D1D0(void);
extern void func_U_0027D328(void);
extern void func_U_00298EE8(void);
extern s32 func_U_00195AE8(void);
extern s32 func_U_0028D9D8(s32, s32, s32);
extern void func_U_0027EC58(s32);
extern void func_U_00194B28(s32);
extern void func_U_001264E0(s32);
extern s32 func_U_0028BBA0(s32, s32);
extern void func_U_00286C48(s32, s32, s32, s32);
extern void func_U_00286420(s32);
extern void func_U_002872F8(s32, s32, void *, s32);
extern void func_U_00287410(s32, s32);
extern void func_U_00286250(s32, s32, s32, s32);
extern void func_U_00286370(s32, s32);
extern void func_U_00280198(void *, s32);
extern void func_U_00280260(void *, void *, s32);
extern void func_U_002842C8(s32, s32, s32);
extern void func_U_0027C428(s32);
extern void func_U_0027DE58(void);

void func_U_00294A48(s32 a0, s32 a1) {
    s32 i;
    s32 base;
    s32 buf;
    TransitionSceneHeaderMp *h;
    s32 data;
    s32 tex;
    s32 m;
    s32 lights;

    {
        s32 k;
        for (k = 0; k < 1; k++) {
            D_U_00244390[k] = 1.0f;
            D_U_00244398[k] = 0;
        }
    }
    D_U_002448B0 = 0x100000;
    func_U_002859A0();
    D_U_00240474 = D_U_00240470 = D_U_001FC5D0.f20;
    func_U_0027D1D0();
    func_U_0027D328();
    func_U_00298EE8();
    func_U_00195AE8();
    func_U_0028D9D8(D_U_00247680[6] + 0x400000,
                      D_U_001F0B80.f12B8[mp_core_transition_state_us.f2E].a + D_U_001F0B80.f1284, D_U_001F0B80.f12B8[mp_core_transition_state_us.f2E].b);
    func_U_00195AE8();
    func_U_0027EC58(6);
    func_U_00195AE8();
    func_U_00194B28(0);
    func_U_00195AE8();
    func_U_001264E0(0);
    base = func_U_0028BBA0(D_U_00247680[6] + 0x400000, D_U_00247680[6]);
    func_U_001264E0(0);
    func_U_00195AE8();
    h = (TransitionSceneHeaderMp *)D_U_00247680[6];
    buf = (s32)h + base;
    data = (s32)h + h->f8;
    lights = (s32)h + h->f4;
    tex = data + h->f5C;
    D_U_00247680[0x12] = buf;
    D_U_002437E4 = h->f0;
    func_U_00286C48(lights, h->f10, 0, (s32)h + h->f14);
    if (D_U_002437E4 & 4) {
        TransitionTextureEntryMp *t = (TransitionTextureEntryMp *)((s32)h + h->f3C);
        s32 n = h->f38;
        D_U_00244A4C = n;
        for (i = 0; i < n; i++) {
            m = tex + t[i].f0;
            D_U_0025A1F0[i] = m + ((30 - plzcw_asm(t[i].f4)) << 28);
        }
    }
    if (D_U_002437E4 & 1) {
        func_U_00286420(data + h->f24);
    }
    func_U_00195AE8();
    if (D_U_002437E4 & 4) {
        TransitionMobyClassEntryMp *o = (TransitionMobyClassEntryMp *)((s32)h + h->f30);
        D_U_00244A40 = 0;
        for (i = 0; i < h->f28; i++, o++) {
            m = 0;
            if (o->f0 != 0) {
                m = data + o->f0;
            }
            if (o->f4 == 0xD54) {
                continue;
            }
            if (o->f8 != 0) {
                D_U_0024D0C0[1] = 0xFFA0000000E0;
                D_U_0024D0C0[0] = mp_core_transition_state_us.f38;
                D_U_0024D0C0[2] = 0x0040000400004000;
                func_U_002872F8(m, 0, D_U_00242190, o->f4);
                D_U_0025A5F0[D_U_00244A40 - 1] = 0xFFFC0000;
            } else {
                func_U_002872F8(m, (s32)h + h->f3C, o->f10, o->f4);
            }
        }
    }
    func_U_00195AE8();
    if (D_U_002437E4 & 2) {
        s32 x = data + h->f18;
        D_U_00247680[7] = x;
        func_U_00287410(x, (s32)h + h->f20);
    }
    if (D_U_002437E4 & 0x10) {
        func_U_00286250((s32)h + h->f40, data + h->f60, (s32)h + h->f48, h->f44);
    }
    D_U_002443C4 = data + h->f64;
    func_U_00286370((s32)h + h->f50, h->f4C);
    {
        unsigned long t, u;
        s32 hi;
        m = (u32)(D_U_001FC5D0.f34 + (h->f54 << 2)) >> 8;
        hi = (u32)(D_U_001FC5D0.f20 + h->f58) >> 8;
        t = (unsigned long)m | 0x1DB08000;
        u = ((unsigned long)hi << 37) | ((unsigned long)0xB800 << 19);
        D_U_002446B0[0] = (t | u) | ((unsigned long)-1 << 63);
        D_U_002446B0[1] = 0xFFA0000000E0;
        D_U_002446B0[2] = 0x0040000400004000;
    }
    func_U_00280198(D_U_0024CE40, 0x100);
    func_U_00280198(D_U_0024CF40, 0x180);
    func_U_00280198(D_U_0024CA40, 0x400);
    func_U_00280260(D_U_0024CA40, D_U_00242900, 0x40);
    if (D_U_002437E4 & 8) {
        D_U_002448B0 -= 0x60000;
        D_U_002437E8 = h->f68;
    }
    buf += 0x400;
    D_U_00247680[0x19] = buf;
    D_U_00244728.f0 = buf;
    buf += 0x20000;
    D_U_00244730.f0 = -1;
    D_U_00244728.f4 = 0;
    D_U_00244730.f4 = 0;
    func_U_00280198(D_U_0024D580, 0x200);
    D_U_002437F0 = h->f98;
    if (h->f94 != 0) {
        TransitionFogSettingsMp *s = (TransitionFogSettingsMp *)((s32)h + h->f94);
        u8 *b = D_U_00246200;
        *(s32 *)(b + 0x25C) = s->f0;
        *(s32 *)(b + 0x260) = s->f4;
        *(s32 *)(b + 0x264) = s->f8;
        *(s32 *)(b + 0x250) = s->fC;
        *(s32 *)(b + 0x254) = s->f10;
        *(s32 *)(b + 0x258) = s->f14;
        *(f32 *)(b + 0x228) = s->f18;
        *(f32 *)(b + 0x22C) = s->f1C;
        *(f32 *)(b + 0x238) = s->f20;
        *(f32 *)(b + 0x23C) = s->f24;
        D_U_002443E6 = b[0x258];
        D_U_002443E4 = b[0x250];
        D_U_002443E5 = b[0x254];
        D_U_002443E8 = *(f32 *)(b + 0x228);
        D_U_002443EC = *(f32 *)(b + 0x22C);
        D_U_002443F0 = *(f32 *)(b + 0x238);
        D_U_002443F4 = *(f32 *)(b + 0x23C);
        func_U_002842C8(*(s32 *)(b + 0x25C), *(s32 *)(b + 0x260), *(s32 *)(b + 0x264));
        D_U_00245410[0] = 0;
        func_U_0027C428(0);
    }
    func_U_0027DE58();
    D_U_00247680[0x1A] = buf;
    D_U_00244B50 = 983040.0f;
    D_U_00244A90 = 0x3C0;
    D_U_00244738 = 0x7D0000;
}
/* localdecomp:end func_U_00294A48 */
