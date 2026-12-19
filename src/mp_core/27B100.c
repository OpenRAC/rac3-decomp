#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027B100 */
typedef unsigned int U128_0027B100 __attribute__((mode(TI)));
extern u8 *D_002446A8_0027B100;
extern u8 *D_002446A8;
__asm__(".extern D_002446A8_0027B100, 16");
extern U128_0027B100 D_00242D50;

void func_0027B100(void) {
    *(u32 *)(D_002446A8_0027B100 + 0) = 0x10000003;
    *(u32 *)(D_002446A8_0027B100 + 4) = 0;
    *(u32 *)(D_002446A8_0027B100 + 8) = 0;
    *(u32 *)(D_002446A8_0027B100 + 12) = 0x50000003;
    { u8 *p = D_002446A8_0027B100; D_002446A8_0027B100 = p + 16; *(U128_0027B100 *)(p + 16) = D_00242D50; }
    { u8 *p = D_002446A8_0027B100; u8 *q = p + 16; D_002446A8_0027B100 = q;
    *(unsigned long *)(p + 16) = 0x101;
    *(unsigned long *)(q + 8) = 0x80000000UL;
    *(unsigned long *)(q + 16) = 0x8FE86FF8UL;
    *(unsigned long *)(q + 24) = 0x8FE88FF8UL;
    }
    D_002446A8 = D_002446A8_0027B100 + 32;
}
/* localdecomp:end func_0027B100 */
/* localdecomp:start func_0027B1C0 */
typedef struct {
    u8 pad[0xB7];
    u8 fB7;
} Cfg_0027B1C0;
extern u8 D_00241DAC;
__asm__(".extern D_00241DAC, 1");
extern s32 D_00244188;
__asm__(".extern D_00244188, 4");
extern s32 D_00244188_0027B1C0;
__asm__(".extern D_00244188_0027B1C0, 16");
extern s32 D_00241A08;
__asm__(".extern D_00241A08, 4");
extern u8 D_00241A0C;
__asm__(".extern D_00241A0C, 1");
extern s32 D_002402F0;
__asm__(".extern D_002402F0, 4");
extern s32 D_002442C0;
__asm__(".extern D_002442C0, 4");
extern s32 D_00241D44;
__asm__(".extern D_00241D44, 16");
extern u8 D_0024139D;
__asm__(".extern D_0024139D, 16");
extern unsigned long D_00240200;
__asm__(".extern D_00240200, 16");
extern s32 D_00240304;
__asm__(".extern D_00240304, 16");
extern s32 D_00240300;
__asm__(".extern D_00240300, 16");
extern char *D_00243A28[] __attribute__((section(".sdata")));
extern Cfg_0027B1C0 D_001A5810;
extern s32 D_001FC450[];
extern void func_00285A68(void);
extern void func_0027DE90(void);
extern s16 func_0028DAE8(s32);
extern void func_0027B6F8(void);
extern void func_00294890(void);
extern void func_0027EC18(s32);
extern s32 func_00139E08(s32);
extern void func_002842C0(void);
extern void func_00298FD0(void);
extern void func_00298F50(void);
extern void func_00284400(void);
extern void func_002844D0(s32);
extern void func_0027B100(void);
extern void func_002842E8(void);
extern void func_00284380(s32);
extern void func_0028EED0(void);
extern void func_0027B410(void);
extern void func_00283030(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 p);
extern void func_00288CA8(void);
extern void func_00287B50(void);
extern void func_002990F0(s32 a);
extern void func_0027E060(void);
extern s32 func_0012B9B0(s32 a0, s32 a1, s32 a2);
extern s32 func_00198248(s32, s32);
extern s32 func_00136D58(void);
extern s32 func_001371F8(void);
extern s32 func_0012BA30(s32 value);
extern void func_00294560(void);

void func_0027B1C0(void) {
    s32 done = 0;
    s32 mem;

    D_00241DAC = 1;
    func_00285A68();
    func_0027DE90();
    func_0028DAE8(1);
    func_0027B6F8();
    func_00294890();
    func_0027EC18(2);
    D_00244188 = 0;
    func_00139E08(0);
    func_002842C0();
    if (D_0024139D < 2) {
        D_00241A08 = 0;
    }
    do {
        D_00240200 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        func_00298FD0();
        func_00298F50();
        func_00284400();
        func_002844D0(1);
        func_0027B100();
        func_002842E8();
        func_00284380(0);
        D_002402F0 = D_001FC450[3];
        func_0028EED0();
        if (D_00241A08 != 0) {
            func_0027B410();
        } else {
            /* The colour as a 64-bit value, as func_00282470 takes it: an SImode constant is
               split into lui/ori before scheduling, retail's DImode one stays one li issued last. */
            ((void (*)(s32, s32, long, s32, s32, f32))func_00283030)(D_00240300 >> 1, (s32)((f32)D_00240304 * 0.61f), (s32)0x8066CCFF,
                          (s32)D_00243A28[D_001A5810.fB7], -1, 1.2f);
            if ((u8)++D_00241A0C >= 5) {
                done = 1;
            }
        }
        func_00288CA8();
        func_00287B50();
        func_002990F0(1);
        func_0027E060();
        D_00244188 = D_00244188_0027B1C0 + 1;
        func_00139E08(0);
    } while (done == 0);
    mem = func_0012B9B0(0, 0x26000, 0);
    func_00198248(0x1000000, mem);
    func_00136D58();
    func_001371F8();
    func_0012BA30(mem);
    D_00241D44 = 1;
    D_002442C0 = 0x27;
    func_00294560();
}
/* localdecomp:end func_0027B1C0 */

/* localdecomp:start func_0027B408 */
void func_0027B408(void) {
}
/* localdecomp:end func_0027B408 */

/* localdecomp:start func_0027B410 */
typedef struct {
    u8 p0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s16 f18;
    u8 p1A[0x15C - 0x1A];
    s32 f15C;
    u8 p160[4];
    s32 f164;
    s32 f168;
} S_1A43E0_0027B410;
typedef struct {
    u8 p0[0x1A4];
    s32 f1A4;
} S_pad_0027B410;
extern S_1A43E0_0027B410 D_001A43E0_0027B410;
extern S_pad_0027B410 *D_00241164_0027B410;
__asm__(".extern D_00241164_0027B410, 16");
extern s32 D_00241A00;
__asm__(".extern D_00241A00, 4");
extern s32 D_00241A04;
__asm__(".extern D_00241A04, 4");
extern char D_00244A00[];
extern char D_00241A10[];
extern void func_00280D98(s32);
extern s32 func_0027B918(s32 id);
extern s32 func_00120048(char *dst, const char *format, ...);
extern void func_002831A0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_00282470(void *arg, f32 sx, f32 sy, long color, char *text, s32 len, unsigned long arg6);

void func_0027B410(void) {
    s16 buf[16];
    s32 x;
    s32 state;

    if (D_00241A04 < 0x4B) {
        x = (D_00241A04 - 0xC) * 0xE0 / 0x19;
    } else {
        x = (0x8A - D_00241A04) * 0xE0 / 0x19;
    }
    if (x < 0) x = 0;
    if (x > 0xE0) x = 0xE0;
    D_00241A04++;
    func_00280D98(1);
    switch (D_00241A00) {
    case 0:
        D_00241A08 = 1;
        if (D_001A43E0_0027B410.f15C != 2 || D_001A43E0_0027B410.f164 >= 0) {
            D_00241A00 = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        D_00241A08 = 1;
        if (D_001A43E0_0027B410.f15C == 2 && D_001A43E0_0027B410.f164 < 0) {
            if (D_001A43E0_0027B410.f8 != 2 || (D_001A43E0_0027B410.f14 != 0 && D_001A43E0_0027B410.f18 < -1 && D_001A43E0_0027B410.fC < 600)) {
                if (D_001A43E0_0027B410.f8 != 2) {
                    D_00241A00 = 2;
                } else if (D_001A43E0_0027B410.f18 != -4) {
                    D_00241A00 = 3;
                }
                D_001A43E0_0027B410.f10 = 0;
                if (D_001A43E0_0027B410.f164 < 0) {
                    D_001A43E0_0027B410.f168 = 0;
                    D_001A43E0_0027B410.f164 = 7;
                }
            } else {
                D_001A43E0_0027B410.f10 = 0;
                if (D_001A43E0_0027B410.f164 < 0) {
                    D_001A43E0_0027B410.f168 = 0;
                    D_001A43E0_0027B410.f164 = 7;
                }
                D_00241A08 = 0;
                D_00241A04 = 0;
            }
        }
    check:
        if (D_00241A04 >= 0x4C && (D_00241164_0027B410->f1A4 & 0xFFFF0FFF)) {
            D_001A43E0_0027B410.f10 = 0;
            if (D_001A43E0_0027B410.f164 < 0) {
                D_001A43E0_0027B410.f168 = 0;
                D_001A43E0_0027B410.f164 = 7;
            }
            D_00241A08 = 0;
            D_00241A04 = 0;
        }
        state = D_00241A00;
        if (state == 2) {
            func_00120048(D_00244A00, D_00241A10, func_0027B918(0x19E), func_0027B918(0x24F));
            func_002831A0(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            func_00282470(buf, 1.0f, 1.0f, 0x80B0B0B0UL, D_00244A00, -1, 0x80000000UL);
        } else if (state == 3) {
            func_00120048(D_00244A00, D_00241A10, func_0027B918(0x199), func_0027B918(0x24F));
            func_002831A0(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            func_00282470(buf, 1.0f, 1.0f, 0x80B0B0B0UL, D_00244A00, -1, 0x80000000UL);
        }
        break;
    }
}
/* localdecomp:end func_0027B410 */
/* localdecomp:start func_0027B6F8 */
/* The loaded multiplayer data: a table of { offset, size } parts at its start. */
typedef struct { s32 off; s32 size; } Part_0027B6F8;
typedef struct { u8 pad00[0x18]; u8 *f18; } Load_0027B6F8;
typedef struct { u8 pad000[0x64C]; s32 f64C; u8 pad650[0x688 - 0x650]; s32 f688; s32 f68C; } Disc_0027B6F8;
typedef struct { u8 pad00[0x2C]; s32 count; } Table_0027B6F8;
extern Load_0027B6F8 D_00247480;
extern Disc_0027B6F8 D_001F0A00;
extern Table_0027B6F8 D_00278E80;
extern u8 D_00278ED0[];
extern s32 D_00241D68;
__asm__(".extern D_00241D68, 16");
extern void *D_002442EC;
/* The multiplayer header pointer is the third word of a small-data run at 0x00240288; as a field
   at an offset its store stays out of the call's delay slot (docs/build/globals.md). */
typedef struct { s32 f0; s32 f4; u8 *hdr; } MpRun_0027B6F8;
extern MpRun_0027B6F8 D_00240288_0027B6F8 __attribute__((section(".sdata")));
extern s32 *D_00243F80;
__asm__(".extern D_00243F80, 16");
extern s32 func_0028D978(s32, s32, s32);
extern void func_0028BBE0(u8 *, u32);
extern void func_0028C4D8(s32, s32);
extern void func_002865F8(void);

void func_0027B6F8(void) {
    u8 *base;
    u8 *buf;
    u8 *p;
    s32 *q;
    s32 i;
    Part_0027B6F8 *parts;

    base = D_00247480.f18 + 0x400000;
    func_0028D978((s32)base, D_001F0A00.f688 + D_001F0A00.f64C, D_001F0A00.f68C);
    buf = base + 0x200000;
    func_0028DAE8(1);
    parts = (Part_0027B6F8 *)base;
    func_0028BBE0(base + parts[12].off, (u32)buf);
    func_0028C4D8((s32)buf, 0);
    D_00241D68 = 0x13;
    D_002442EC = D_00278ED0;
    func_0028BBE0(base + parts[11].off, (u32)(buf + 0x32000));
    for (i = 5; i < 11; i++) {
        parts[i].off -= 0x10;
    }
    D_00240288_0027B6F8.hdr = base + 0x10;
    func_002865F8();
    p = 0;
    switch (D_001A5810.fB7) {
    case 0:
    case 1:
        p = base + parts[0].off;
        break;
    case 2:
        p = base + parts[1].off;
        break;
    case 3:
        p = base + parts[2].off;
        break;
    case 4:
        p = base + parts[3].off;
        break;
    case 5:
        p = base + parts[4].off;
        break;
    }
    func_0028BBE0(p, (u32)D_00247480.f18);
    q = (s32 *)D_00247480.f18;
    D_00278E80.count = (u32)q[0] >> 4;
    D_00243F80 = q;
    for (i = 0; i < D_00278E80.count; i++) {
        q[i * 4] += (s32)q;
    }
}
/* localdecomp:end func_0027B6F8 */
