#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0028B380();
extern s32 func_0028B438();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028B380 */
typedef struct { u8 b[8]; } V8_399948;
typedef struct { s32 f0, f4, f8, fC; V8_399948 f10; s32 f18; } E_399948;
typedef struct { u8 p0[0x30]; E_399948 e[4]; } R_399948;
extern R_399948 D_001A43E0_0028B380[];
extern s32 func_0028B228();
void func_0028B380(u8 *a, s32 i, s32 j) {
    s32 r = func_0028B228(a) == 0;
    a += 0x10;
    D_001A43E0_0028B380[i].e[j].f18 = r;
    D_001A43E0_0028B380[i].e[j].f0 = *(s32 *)a;
    a += 0xC;
    D_001A43E0_0028B380[i].e[j].f4 = *(s32 *)a;
    D_001A43E0_0028B380[i].e[j].f8 = a[0x32];
    a += 0x88;
    D_001A43E0_0028B380[i].e[j].fC = *(s32 *)a;
    *(V8_399948 *)((u8 *)D_001A43E0_0028B380 + 0x40 + j * 0x1C + i * 0xA0) = *(V8_399948 *)(a + 0xC);
}
/* localdecomp:end func_0028B380 */

/* localdecomp:start func_0028B438 */
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 f10;   s32 f14;   s16 f18;   s16 f1A;   s32 f1C;
    s32 f20;   s32 f24;   s32 f28;   s32 f2C;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} MC_397490;
typedef struct {
    MC_397490 c[2];
    s32 f140, f144, f148, f14C, f150, f154, f158, f15C, f160, f164, f168, f16C, f170, f174, f178, f17C, f180, f184, f188;
} S_397490;
extern S_397490 D_001A43E0_0028B438;
typedef struct { u8 *f0; s32 f4, f8, fC; } E_399A00;
extern s32 D_00242380;
extern s32 func_0028B228();
extern s32 func_0028B148();
extern s32 func_0011D2EC();
extern void func_00280180();
s32 func_0028B438(u8 *p, u8 *end, s32 idx, E_399A00 *tab) {
    s32 fail, total, i, n;
    u8 *dst, *data;
    s32 *slot;
    s32 val;

    if (func_0028B228(p) == 0) return 1;
    p += 8;
    fail = 0;
    total = 8;
    for (i = 0; tab[i].f0 != 0; i++) tab[i].fC = 0;
    while (p < end && *(s32 *)p != -1) {
        for (i = 0; tab[i].f0 != 0; i++) {
            if (tab[i].f8 == *(s32 *)p) break;
        }
        if (tab[i].f0 != 0) {
            dst = tab[i].f0 + idx * tab[i].f4;
            if (((s32 *)p)[1] == tab[i].f4) {
                tab[i].fC = 1;
                n = tab[i].f4;
            } else if (((s32 *)p)[1] < tab[i].f4) {
                n = ((s32 *)p)[1];
                tab[i].fC = -1;
            } else {
                tab[i].fC = -2;
                n = tab[i].f4;
            }
            data = p + 8;
            if (func_0011D2EC(dst, data, n)) D_00242380++;
            if (tab[i].f8 != 0x1770) {
                func_00280180(dst, data, n);
                total += 8 + ((n + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)p)[1] + 3) & ~3);
            }
        } else {
            fail++;
        }
        p += 8 + ((((s32 *)p)[1] + 3) & ~3);
    }
    total += 8;
    if (total != func_0028B148(tab)) fail++;
    p += 8;
    for (i = 0; tab[i].f0 != 0 && tab[i].f8 != *(s32 *)p; i++) {
        if (tab[i].fC <= 0) fail++;
    }
    slot = &D_001A43E0_0028B438.c[D_001A43E0_0028B438.f14C].f24;
    val = *slot;
    val += fail;
    *slot = val;
    return fail;
}
/* localdecomp:end func_0028B438 */
