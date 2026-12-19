#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00294A58 */
#include "vu0.h"
__asm__(".extern D_002402F4, 16");
__asm__(".extern D_00244528, 16");
__asm__(".extern D_00244530, 16");
__asm__(".extern D_002441E4, 16");
__asm__(".extern D_002441E5, 16");
__asm__(".extern D_002441E6, 16");
__asm__(".extern D_002441E8, 16");
__asm__(".extern D_002441EC, 16");
__asm__(".extern D_002441F0, 16");
__asm__(".extern D_002441F4, 16");
__asm__(".extern D_00244950, 16");
__asm__(".extern D_00244890, 16");
__asm__(".extern D_00244538, 16");
__asm__(".extern D_002402F0, 4");
__asm__(".extern D_00243664, 4");
__asm__(".extern D_00243668, 4");
__asm__(".extern D_00243670, 4");
typedef struct {
    s32 f0; s32 f4; s32 f8; u8 pC[4]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; s32 f28; u8 p2C[4];
    s32 f30; u8 p34[4]; s32 f38; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C; s32 f50; s32 f54; s32 f58;
    s32 f5C; s32 f60; s32 f64; s32 f68; u8 p6C[0x28]; s32 f94; s32 f98;
} Hdr_0060AE30;
typedef struct { s32 f0; u16 f4; u8 p6[0xA]; } Tex_0060AE30;
typedef struct { s32 f0; s32 f4; s32 f8; u8 pC[4]; u8 f10[0x10]; } Obj_0060AE30;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 f24; } Env_0060AE30;

extern f32 D_00244190[] __attribute__((section(".sdata")));
__asm__(".extern D_00244190, 16");
extern s32 D_00244198[] __attribute__((section(".sdata")));
__asm__(".extern D_00244198, 16");
extern s32 D_002402F0;
extern s32 D_002402F4;
extern s32 D_00247480[];
typedef struct { u8 p0[0x20]; s32 f20; u8 p24[0x10]; s32 f34; } G_001FC450_0060AE30;
extern G_001FC450_0060AE30 D_001FC450;
typedef struct { u8 p0[0x2E]; s16 f2E; u8 p30[8]; unsigned long f38; } G_001FC340_0060AE30;
extern G_001FC340_0060AE30 D_001FC340;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1288[0x30]; struct { s32 a; s32 b; } f12B8[1]; } G_001F0A00_0060AE30;
extern G_001F0A00_0060AE30 D_001F0A00;
extern s32 D_00243664;
extern s32 D_00243668;
extern s32 D_00243670;
extern s32 D_0025A030[];
extern unsigned long D_0024CEC0[];
extern u8 D_00242010[];
extern s32 D_00244840;
extern s32 D_0024484C;
extern s32 D_002441C4;
extern s32 D_0025A430[];
extern unsigned long D_002444B0[];
extern u8 D_0024CC40[];
extern u8 D_0024CD40[];
extern u8 D_0024C840[];
extern u8 D_00242780[] __attribute__((section(".sdata")));
__asm__(".extern D_00242780, 16");
extern u8 D_0024D380[];
extern s32 D_002446B0;
typedef struct { s32 f0; s32 f4; } P_0060AE30;
extern P_0060AE30 D_00244528;
extern P_0060AE30 D_00244530;
extern u8 D_00246000[];
extern u8 D_002441E4;
extern u8 D_002441E5;
extern u8 D_002441E6;
extern f32 D_002441E8;
extern f32 D_002441EC;
extern f32 D_002441F0;
extern f32 D_002441F4;
extern s32 D_00245210[];
extern f32 D_00244950;
extern s32 D_00244890;
extern s32 D_00244538;

extern void func_00285960(void);
extern void func_0027D190(void);
extern void func_0027D2E8(void);
extern void func_00298F08(void);
extern s32 func_001959F8(void);
extern s32 func_0028DA18(s32, s32, s32);
extern void func_0027EC18(s32);
extern void func_00194A38(s32);
extern void func_001264E0(s32);
extern s32 func_0028BBE0(s32, s32);
extern void func_00286C80(s32, s32, s32, s32);
extern void func_00286458(s32);
extern void func_00287330(s32, s32, void *, s32);
extern void func_00287448(s32, s32);
extern void func_00286288(s32, s32, s32, s32);
extern void func_002863A8(s32, s32);
extern void func_00280158(void *, s32);
extern void func_00280220(void *, void *, s32);
extern void func_00284290(s32, s32, s32);
extern void func_0027C3E8(s32);
extern void func_0027DE18(void);

void func_00294A58(s32 a0, s32 a1) {
    s32 i;
    s32 base;
    s32 buf;
    Hdr_0060AE30 *h;
    s32 data;
    s32 tex;
    s32 m;
    s32 lights;

    {
        s32 k;
        for (k = 0; k < 1; k++) {
            D_00244190[k] = 1.0f;
            D_00244198[k] = 0;
        }
    }
    D_002446B0 = 0x100000;
    func_00285960();
    D_002402F4 = D_002402F0 = D_001FC450.f20;
    func_0027D190();
    func_0027D2E8();
    func_00298F08();
    func_001959F8();
    func_0028DA18(D_00247480[6] + 0x400000,
                      D_001F0A00.f12B8[D_001FC340.f2E].a + D_001F0A00.f1284, D_001F0A00.f12B8[D_001FC340.f2E].b);
    func_001959F8();
    func_0027EC18(5);
    func_001959F8();
    func_00194A38(0);
    func_001959F8();
    func_001264E0(0);
    base = func_0028BBE0(D_00247480[6] + 0x400000, D_00247480[6]);
    func_001264E0(0);
    func_001959F8();
    h = (Hdr_0060AE30 *)D_00247480[6];
    buf = (s32)h + base;
    data = (s32)h + h->f8;
    lights = (s32)h + h->f4;
    tex = data + h->f5C;
    D_00247480[0x12] = buf;
    D_00243664 = h->f0;
    func_00286C80(lights, h->f10, 0, (s32)h + h->f14);
    if (D_00243664 & 4) {
        Tex_0060AE30 *t = (Tex_0060AE30 *)((s32)h + h->f3C);
        s32 n = h->f38;
        D_0024484C = n;
        for (i = 0; i < n; i++) {
            m = tex + t[i].f0;
            D_0025A030[i] = m + ((30 - plzcw_asm(t[i].f4)) << 28);
        }
    }
    if (D_00243664 & 1) {
        func_00286458(data + h->f24);
    }
    func_001959F8();
    if (D_00243664 & 4) {
        Obj_0060AE30 *o = (Obj_0060AE30 *)((s32)h + h->f30);
        D_00244840 = 0;
        for (i = 0; i < h->f28; i++, o++) {
            m = 0;
            if (o->f0 != 0) {
                m = data + o->f0;
            }
            if (o->f4 == 0xD54) {
                continue;
            }
            if (o->f8 != 0) {
                D_0024CEC0[1] = 0xFFA0000000E0;
                D_0024CEC0[0] = D_001FC340.f38;
                D_0024CEC0[2] = 0x0040000400004000;
                func_00287330(m, 0, D_00242010, o->f4);
                D_0025A430[D_00244840 - 1] = 0xFFFC0000;
            } else {
                func_00287330(m, (s32)h + h->f3C, o->f10, o->f4);
            }
        }
    }
    func_001959F8();
    if (D_00243664 & 2) {
        s32 x = data + h->f18;
        D_00247480[7] = x;
        func_00287448(x, (s32)h + h->f20);
    }
    if (D_00243664 & 0x10) {
        func_00286288((s32)h + h->f40, data + h->f60, (s32)h + h->f48, h->f44);
    }
    D_002441C4 = data + h->f64;
    func_002863A8((s32)h + h->f50, h->f4C);
    {
        unsigned long t, u;
        s32 hi;
        m = (u32)(D_001FC450.f34 + (h->f54 << 2)) >> 8;
        hi = (u32)(D_001FC450.f20 + h->f58) >> 8;
        t = (unsigned long)m | 0x1DB08000;
        u = ((unsigned long)hi << 37) | ((unsigned long)0xB800 << 19);
        D_002444B0[0] = (t | u) | ((unsigned long)-1 << 63);
        D_002444B0[1] = 0xFFA0000000E0;
        D_002444B0[2] = 0x0040000400004000;
    }
    func_00280158(D_0024CC40, 0x100);
    func_00280158(D_0024CD40, 0x180);
    func_00280158(D_0024C840, 0x400);
    func_00280220(D_0024C840, D_00242780, 0x40);
    if (D_00243664 & 8) {
        D_002446B0 -= 0x60000;
        D_00243668 = h->f68;
    }
    buf += 0x400;
    D_00247480[0x19] = buf;
    D_00244528.f0 = buf;
    buf += 0x20000;
    D_00244530.f0 = -1;
    D_00244528.f4 = 0;
    D_00244530.f4 = 0;
    func_00280158(D_0024D380, 0x200);
    D_00243670 = h->f98;
    if (h->f94 != 0) {
        Env_0060AE30 *s = (Env_0060AE30 *)((s32)h + h->f94);
        u8 *b = D_00246000;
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
        D_002441E6 = b[0x258];
        D_002441E4 = b[0x250];
        D_002441E5 = b[0x254];
        D_002441E8 = *(f32 *)(b + 0x228);
        D_002441EC = *(f32 *)(b + 0x22C);
        D_002441F0 = *(f32 *)(b + 0x238);
        D_002441F4 = *(f32 *)(b + 0x23C);
        func_00284290(*(s32 *)(b + 0x25C), *(s32 *)(b + 0x260), *(s32 *)(b + 0x264));
        D_00245210[0] = 0;
        func_0027C3E8(0);
    }
    func_0027DE18();
    D_00247480[0x1A] = buf;
    D_00244950 = 983040.0f;
    D_00244890 = 0x3C0;
    D_00244538 = 0x7D0000;
}
/* localdecomp:end func_00294A58 */
