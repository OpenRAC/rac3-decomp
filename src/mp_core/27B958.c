#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027B958 */
#include "vu0.h"
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; u8 pE[6]; s32 f14; } Img_003820F0;
typedef struct {
    u8 *f0; u8 *f4; u8 p8[0xC]; s32 f14; s32 f18; u8 p1C[0x10]; s32 f2C; u8 p30[0xC]; s32 f3C;
    u8 p40[0xC]; s32 f4C; s32 f50;
} Tex_003820F0;
extern void func_00280130(void *, s32, s32);
extern void func_00139EA0(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_001264E0(s32);
extern void func_0013A1C8(void *, void *);
extern s32 func_001331A0(s32, s32);
void func_0027B958(Img_003820F0 *img, unsigned long *out, s32 tbp, s32 cbp) {
    Tex_003820F0 t;
    u8 buf[0x60];
    s32 w, h, lz, lz2, c;
    func_00280130(&t, 0, sizeof(t));
    t.f0 = (u8 *)img + 0x20;
    if (img->f14 == 0) t.f14 = 0x400; else t.f14 = 0x200;
    w = *(s32 *)((u8 *)img + 8);
    h = *(s32 *)((u8 *)img + 0xC);
    lz = plzcw_asm(w);
    t.f4C = 30 - lz;
    lz2 = plzcw_asm(h);
    t.f50 = 30 - lz2;
    t.f4 = (u8 *)img + (t.f14 + 0x20);
    t.f18 = w * h;
    c = cbp >> 8;
    func_00139EA0(buf, c, 1, img->f14, 0, 0, 0x10, 0x10);
    func_001264E0(0);
    func_0013A1C8(buf, t.f0);
    func_001331A0(0, 0);
    t.f3C = *(s32 *)((u8 *)img + 8) >> 6;
    if (t.f3C <= 0) t.f3C = 1;
    t.f2C = tbp >> 8;
    func_00139EA0(buf, t.f2C, t.f3C, 0x1B, 0, 0, img->h8, img->hC);
    func_001264E0(0);
    func_0013A1C8(buf, t.f4);
    func_001331A0(0, 0);
    out[0] = ((unsigned long)t.f2C << 0) | ((unsigned long)t.f3C << 14) | ((unsigned long)0x1B << 20)
        | ((unsigned long)t.f4C << 26) | ((unsigned long)t.f50 << 30) | ((unsigned long)1 << 34)
        | ((unsigned long)0 << 35) | ((unsigned long)c << 37) | ((unsigned long)img->f14 << 51)
        | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) | ((unsigned long)4 << 61);
    out[1] = 1;
    out[2] = 0;
}
/* localdecomp:end func_0027B958 */

/* localdecomp:start func_0027BB30 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern unsigned long D_00240460_0027BB30;
__asm__(".extern D_00240460_0027BB30, 16");
typedef struct { u8 p0[0x64C]; s32 f64C; s32 f650; s32 f654; } S_160C40_3826C8;
extern S_160C40_3826C8 D_001F0A00_0027BB30;
extern u8 D_0024F0C0[];
extern s32 D_001FC48C[];
extern s32 func_0028DA88(s32, s32, s32);
extern void func_0027B958_0027BB30(void *, unsigned long *, s32, s32);
void func_0027BB30(void) {
    unsigned long out[4];
    S_160C40_3826C8 *g = &D_001F0A00_0027BB30;
    func_0028DA88((s32)D_0024F0C0, g->f650 + g->f64C, g->f654);
    func_0027B958_0027BB30(D_0024F0C0, out, D_001FC48C[0], 0x3FFC00);
    D_00240460_0027BB30 = out[0];
}
/* localdecomp:end func_0027BB30 */
