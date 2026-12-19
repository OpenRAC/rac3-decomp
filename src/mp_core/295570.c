#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295570 */
#include "vu0.h"

typedef struct {
    s16 key;
    s16 mode;
    s32 idx;
    s32 a;
    s32 b;
} E_0060B948;

typedef struct {
    s32 f0;
    void (*f4)(s32, s32);
    s32 f8;
    s32 fC;
    void (*f10)(void);
    void (*f14)(void);
} F_0060B948;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} P_0060B948;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad1[0x238 - 0x230];
    f32 f238;
    f32 f23C;
    u8 pad2[0x250 - 0x240];
    s32 f250;
    s32 f254;
    s32 f258;
} Q_0060B948;

typedef struct {
    u8 pad0[0x20];
    s16 f20;
    s16 f22;
    u8 pad1[0x2C - 0x24];
    s16 f2C;
    s16 f2E;
    u8 pad2[0x64 - 0x30];
    s32 f64;
} R_0060B948;

__asm__(".extern D_002442EC, 16");
__asm__(".extern D_002442C0, 16");
__asm__(".extern D_002412DC, 16");
__asm__(".extern D_00242770, 16");
__asm__(".extern D_002441E4, 16");
__asm__(".extern D_002441E5, 16");
__asm__(".extern D_002441E6, 16");
__asm__(".extern D_002441E8, 16");
__asm__(".extern D_002441EC, 16");
__asm__(".extern D_002441F0, 16");
__asm__(".extern D_002441F4, 16");
__asm__(".extern D_00240288, 16");
extern u8 D_00247380[];
extern P_0060B948 D_00247540;
extern R_0060B948 D_001FC340;
extern s32 D_001FE020[];
extern s32 D_002442EC;
extern s32 D_002442C0;
extern s32 D_002412DC;
extern s32 D_00242770;
extern E_0060B948 D_0027AE08[];
extern F_0060B948 D_0027ADC0[];
extern Q_0060B948 D_00246000;
extern u8 D_002441E4;
extern u8 D_002441E5;
extern u8 D_002441E6;
extern f32 D_002441E8;
extern f32 D_002441EC;
extern f32 D_002441F0;
extern f32 D_002441F4;
extern f32 D_00244F90[];
extern u8 D_0024F0C0[];
extern s32 D_00240288;
extern u8 D_00225660[];

extern s32 D_00243678;
extern s32 D_0024367C;
extern s32 D_0024365C;
extern s32 D_00243658;
extern void (*D_00243650)(void);
extern void (*D_00243644)(s32, s32);
extern s32 D_00243648;
extern s32 D_0024364C;
extern void (*D_00243654)(void);

extern void func_00280130(void *, s32, s32);
extern void func_0028C328(s32, s32, s32, s32, s32);
extern void func_0028C1C8(void);
extern void func_001264E0(s32);
extern void func_00194BC8(s32, s32, s32, s32, s32);
extern void func_00194670(void);
extern s32 func_00193590(void);
extern void func_00294380(void);
extern void func_0028CE58(void);
extern void func_00193B80(s32);
extern void func_00193B50(void);
extern void func_00284290(s32, s32, s32);
extern void func_00194F58(s32, void *);
extern s32 func_001959F8(void);
extern void func_00295D68(void);
extern void func_00295568_00295570(void);
extern void func_00295188(void);

s32 func_00295570(void) {
    s32 i;
    E_0060B948 *e;
    F_0060B948 *g;
    s32 mode;
    s32 saved;
    s32 v;
    s32 key;
    s32 m;

    func_00280130(D_00247380, -1, 0x80);
    func_0028C328(6, 2, 0, 0, 0);
    func_0028C1C8();
    D_00247540.f10 |= 0x80000000;
    func_001264E0(0);
    func_00194BC8(2, 0, 0, 0, 0);
    func_00194670();
    func_00193590();
    func_00294380();
    func_0028CE58();
    D_00225660[7] = 1;
    for (i = 0; i < 6; i++) {
        if (D_001FE020[0x24 + i] != 0) {
            func_00193B80(D_001FE020[0x24 + i]);
            func_00193B50();
            D_002442EC = 0;
            D_001FE020[0x24 + i] = 0;
        }
    }
    D_001FC340.f20 = 2;
    D_001FC340.f2E = -1;
    D_001FC340.f22 = -1;
    D_001FC340.f2C = 0;
    D_001FC340.f64 = -1;
    D_00242770 = 0;
    key = D_002412DC;
    m = D_002442C0;
    D_00243678 = key;
    D_0024367C = m;
    e = D_0027AE08;
    i = 0;
    do {
        if (e->key == -1) {
            if (e->mode == m) break;
        }
        if (e->key == key) {
            if (e->mode == -1) break;
            if (e->mode == m) break;
        }
        i++;
        e++;
    } while (i < 17);
    mode = 2;
    D_0024365C = 0;
    D_00243658 = 0;
    if (i < 17) {
        D_0024365C = e->b;
        D_00243658 = e->a;
        mode = e->idx;
    }
    g = &D_0027ADC0[mode];
    D_00243650 = func_00295188;
    D_00243644 = 0;
    D_00243648 = 0;
    D_0024364C = 0;
    D_00243654 = 0;
    if (g->f4) D_00243644 = g->f4;
    if (g->f8) D_00243648 = g->f8;
    if (g->fC) D_0024364C = g->fC;
    if (g->f10) D_00243650 = g->f10;
    if (g->f14) D_00243654 = g->f14;
    D_00246000.f22C = 524288.0f;
    D_00246000.f238 = 255.0f;
    D_00246000.f23C = 128.0f;
    D_00246000.f258 = 0x10;
    D_00246000.f250 = 0;
    D_00246000.f254 = 0;
    D_00246000.f228 = 0.0f;
    v = g->f0;
    D_001FC340.f2E = v;
    D_002441E4 = D_00246000.f250;
    D_002441E5 = D_00246000.f254;
    D_002441E6 = D_00246000.f258;
    D_002441E8 = D_00246000.f228;
    D_002441EC = 524288.0f;
    D_002441F0 = 255.0f;
    D_002441F4 = 128.0f;
    func_00284290(0, 0, 0);
    saved = D_002442C0;
    D_00247540.f10 |= 0x80000000;
    qzero(D_00244F90);
    D_00244F90[2] = -1.0f;
    D_002412DC = saved;
    D_00240288 = 0;
    (&D_00240288)[1] = 0;
    func_00194F58(saved, D_0024F0C0);
    func_001959F8();
    func_00295D68();
    func_00295568_00295570();
    if (D_00243644 != 0) {
        D_00243644(D_00243658, D_0024365C);
    }
    return 1;
}
/* localdecomp:end func_00295570 */

/* localdecomp:start func_002958E8 */
__asm__(".extern D_00240288, 16");
extern u8 D_00243661;
extern void (*D_00243654)(void);
extern s32 D_002445D8;
__asm__(".extern D_002445D8, 4");
extern s32 D_00240288;
__asm__(".extern D_00240288, 16");
extern s32 D_001A43E0[];
extern u8 D_00225660[];
extern void func_001264E0(s32);
extern s32 func_00139E08(s32);
extern s32 func_001959F8(void);
extern void func_00288CA8(void);
extern void func_00287B50(void);
extern s32 func_002877A8(void);
extern void func_00193B80(s32);
extern s32 func_00193590(void);
extern void func_00193B50(void);
extern s32 func_00194B88(s32);
extern s32 func_00194A38(s32);
extern void func_002994A0(void);
extern void func_0027DE18(void);

void func_002958E8(void) {
    (&D_00240288)[1] = 0;
    if (D_00243661 == 0) {
        do {
            func_001264E0(0);
            func_00139E08(0);
            func_001959F8();
            func_00288CA8();
            func_00287B50();
        } while (!(D_00243661 = func_002877A8() != 0));
    }
    while (D_001A43E0[0x57] != 2 || D_001A43E0[0x59] >= 0) {
        func_001264E0(0);
        func_00139E08(0);
        func_00288CA8();
        func_00287B50();
        func_001959F8();
    }
    if (D_002445D8 != 0) {
        func_00193B80(D_002445D8);
    }
    while (func_00193590() != 0) {
        func_001959F8();
    }
    func_00193B50();
    func_00194B88(0);
    func_00194A38(0);
    func_00194A38(0);
    D_00225660[7] = 0;
    func_002994A0();
    if (D_00243654 != 0) {
        D_00243654();
    }
    func_0027DE18();
}
/* localdecomp:end func_002958E8 */
