#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287448 */
typedef struct
{
  u8 p0[0x20];
  s32 x20;
} R_394C58;
extern R_394C58 D_001FC450_00287448;
#include "vu0.h"
typedef struct { u8 p0[4]; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; } T_0039A260;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[8]; u16 h1C; u8 p1E[0xA]; u8 b28; u8 p29[0x17]; } E_0039A260;
extern s32 D_00244924;
extern f32 D_0024492C;
extern f32 D_00244930[];
extern s32 D_0024D058 __attribute__((section(".data")));
extern E_0039A260 *D_00244920;
extern void func_0029F780(void);
void func_00287448(s32 *a0, T_0039A260 *tab)
{
    s32 i, j, n, m;
    E_0039A260 *p;
    f32 f;
    D_00244924 = a0[1];
    f = ((f32 *)a0)[2];
    D_0024492C = f;
    D_0024D058 = a0[3];
    D_00244930[0] = f * 6.0f;
    D_00244930[1] = f * 4.0f;
    D_00244930[2] = f + f;
    func_0029F780();
    p = (E_0039A260 *)((u8 *)a0 + a0[0]);
    D_00244920 = p;
    n = D_00244924;
    for (m = 0; m < n; m++) {
        p[m].x10 = (s32)p + p[m].x10;
    }
    for (i = 0; i < D_00244924; i++) {
        for (j = 0; j < D_00244920[i].b28; j++) {
            unsigned long *pk = (unsigned long *)(D_00244920[i].x10 + D_00244920[i].h1C + j * 0x50);
            s32 base = D_001FC450_00287448.x20 >> 8;
            s32 idx = ((s32 *)pk)[0];
            s32 k = ((s32 *)pk)[4];
            s32 mmin = ((s32 *)pk)[5];
            s32 c0 = ((s32 *)pk)[8];
            s32 c1 = ((s32 *)pk)[9];
            T_0039A260 *t = &tab[idx];
            s32 w = t->h4;
            s32 h = t->h6;
            s32 mxl = t->h8;
            s32 cbp = t->hA + base;
            s32 tbp2 = t->hC + base;
            s32 tbp3 = t->hE + base;
            s32 tw, th;
            tw = plzcw_asm(w);
            th = plzcw_asm(h);
            /* TEX0: TBW, PSM 0x13, TW, TH, TCC, CBP, CLD 4 */
            *pk = ((unsigned long)((w >> 6) > 0 ? (w >> 6) : 1) << 14) | ((unsigned long)0x13 << 20) |
                  ((unsigned long)(30 - tw) << 26) | ((unsigned long)(30 - th) << 30) | ((unsigned long)1 << 34) |
                  ((unsigned long)cbp << 37) | ((unsigned long)4 << 61);
            pk += 2;
            /* TEX1: MXL, MMAG, MMIN, K */
            *pk = ((unsigned long)(mxl - 1) << 2) | ((unsigned long)1 << 5) | ((long)mmin << 6) | ((long)k << 32);
            pk += 2;
            *pk = c0 | ((long)c1 << 2) | ((long)idx << 24);
            pk += 2;
            /* MIPTBP1: TBW1, TBP2, TBW2, TBP3, TBW3 */
            *pk = ((unsigned long)((w >> 7) > 0 ? (w >> 7) : 1) << 14) | ((unsigned long)tbp2 << 20) |
                  ((unsigned long)1 << 34) | ((unsigned long)tbp3 << 40) | ((unsigned long)1 << 54);
            pk[2] = 0;
        }
    }
}
/* localdecomp:end func_00287448 */
