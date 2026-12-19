#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00297978(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00297720 */
extern s32 D_00240300[] __attribute__((section(".sdata")));
extern s32 D_00244634;
__asm__(".extern D_00244634, 4");
extern f32 D_00244630;
__asm__(".extern D_00244630, 4");
extern s32 D_0024463C;
__asm__(".extern D_0024463C, 4");
extern f32 D_00244638;
__asm__(".extern D_00244638, 4");
extern s32 D_00244644;
__asm__(".extern D_00244644, 4");
extern f32 D_00244640;
__asm__(".extern D_00244640, 4");
extern s32 D_0024464C;
__asm__(".extern D_0024464C, 4");
extern f32 D_00244648;
__asm__(".extern D_00244648, 4");
extern s32 D_00244654;
__asm__(".extern D_00244654, 4");
extern f32 D_00244650;
__asm__(".extern D_00244650, 4");
extern f32 D_00243AA0;
__asm__(".extern D_00243AA0, 4");
extern f32 D_00243A9C;
__asm__(".extern D_00243A9C, 4");
extern long func_0027E360(s32);
/* The float parameters come first here: EABI passes them in $f12-$f15 either way, and only this
   order gives retail's argument moves (27F5E8.c's definition lists them last). */
extern void func_0027F5E8(f32 fx, f32 fy, f32 fw, f32 fh, s32 x, s32 y, s32 w, s32 h, unsigned long rgba, unsigned long tex);

void func_00297720(s32 tex)
{
    f32 h1;
    f32 h2;

    if (tex < 0)
        return;
    if (!D_00244634) {
        D_00244634 = 1;
        D_00244630 = (f32)D_00240300[0] + (f32)D_00240300[0];
    }
    if (!D_0024463C) {
        D_0024463C = 1;
        D_00244638 = (f32)D_00240300[0];
    }
    if (!D_00244644) {
        D_00244644 = 1;
        D_00244640 = (f32)D_00240300[1];
    }
    if (!D_0024464C) {
        D_0024464C = 1;
        D_00244648 = D_00244630;
    }
    if (!D_00244654) {
        D_00244654 = 1;
        D_00244650 = (f32)D_00240300[1] * 0.5f;
    }
    D_00243A9C += D_00243AA0;
    D_00244648 += D_00243AA0;
    if (fabs(D_00243A9C) > D_00244630)
        D_00243A9C = D_00244648 + D_00244630;
    if (fabs(D_00244648) > D_00244630)
        D_00244648 = D_00243A9C + D_00244630;
    h1 = (f32)D_00240300[1];
    func_0027F5E8(D_00243A9C, 0.0f, D_00244630, h1, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(tex));
    h2 = (f32)D_00240300[1];
    func_0027F5E8(D_00244648, 0.0f, D_00244630, h2, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(tex));
}
/* localdecomp:end func_00297720 */
/* localdecomp:start func_00297978 */
extern s32 D_0024465C;
__asm__(".extern D_0024465C, 4");
extern f32 D_00244658;
__asm__(".extern D_00244658, 4");
extern f32 D_00243AA4;
__asm__(".extern D_00243AA4, 4");
extern f32 D_00243AA8;
__asm__(".extern D_00243AA8, 4");
extern f32 D_00243AAC;
__asm__(".extern D_00243AAC, 4");
extern f32 D_00243AB0;
__asm__(".extern D_00243AB0, 4");
extern f32 D_00243AB4;
__asm__(".extern D_00243AB4, 4");
extern f32 D_00243AB8;
__asm__(".extern D_00243AB8, 4");
extern f32 D_00243ABC;
__asm__(".extern D_00243ABC, 4");
extern f32 D_00243AC0;
__asm__(".extern D_00243AC0, 4");
extern f32 D_00243AC4;
__asm__(".extern D_00243AC4, 4");
extern f32 D_00244684;
/* The frame counter, read through %hi/%lo here (other files store it through $gp). */
extern s32 D_00244188_00297978;
__asm__(".extern D_00244188_00297978, 16");
extern void func_00299158(s32, unsigned long);
extern void func_0027EDA8(s32, s32, s32, s32);
/* Floats first, as func_0027F5E8 above: EABI passes them in $f12-$f16 either way, and only this
   order evaluates them before the texture call, as retail does (284F58.c lists them last). */
extern void func_00285318(f32 x, f32 y, f32 w, f32 h, f32 ang, s32 tw, s32 th, unsigned long tex);

/* The scrolling backdrop: two copies of a 2x2 tiled picture side by side, then a full-screen
   tint and a turning sprite. */
void func_00297978(void) {
    f32 w;
    f32 h;
    f32 w2;
    /* x0, y0 and x1 serve both sprites: set twice, they are not tied to their loads. */
    f32 x0, y0, x1, y1;

    h = (f32)D_00240300[1] * 0.5f;
    w = (f32)D_00240300[0];
    w2 = w + w;
    if (!D_0024465C) {
        D_00244658 = w2;
        D_0024465C = 1;
    }
    D_00243AA4 += D_00243AA8;
    D_00244658 += D_00243AA8;
    if (fabs(D_00243AA4) > w2)
        D_00243AA4 = D_00244658 + w2;
    if (fabs(D_00244658) > w2)
        D_00244658 = D_00243AA4 + w2;
    func_00299158(8, 5);
    func_00299158(0x42, 0x8000000044UL);
    func_00299158(0x47, 0x3004B);
    func_0027F5E8(D_00243AA4, 0.0f, w, h, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(0x2D));
    func_0027F5E8(D_00243AA4 + w, 0.0f, w, h, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(0x2C));
    func_0027F5E8(D_00243AA4, h, w, h, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(0x2F));
    func_0027F5E8(D_00243AA4 + w, h, w, h, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(0x2E));
    func_0027F5E8(D_00244658, 0.0f, w, h, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(0x2D));
    func_0027F5E8(D_00244658 + w, 0.0f, w, h, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(0x2C));
    func_0027F5E8(D_00244658, h, w, h, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(0x2F));
    func_0027F5E8(D_00244658 + w, h, w, h, 0, 0, 0x100, 0x100, 0x69696969, func_0027E360(0x2E));
    func_0027EDA8(0, 0, 0, (s32)((D_00244684 * 0.5f + 0.5f) * 128.0f));
    x0 = D_00243AAC * (f32)D_00240300[0];
    y0 = D_00243AB0 * (f32)D_00240300[1];
    x1 = D_00243AB4 * (f32)D_00240300[0];
    y1 = D_00243AB8 * (f32)D_00240300[1];
    func_0027F5E8(x0, y0, x1, y1, 0, 0, 0x100, 0x100, 0x8066CCFF, func_0027E360(0x30));
    x0 = D_00243ABC * (f32)D_00240300[0] * 16.0f;
    y0 = D_00243AC0 * (f32)D_00240300[1] * 16.0f;
    x1 = D_00243AC4 * (f32)D_00240300[0] * 16.0f;
    func_00285318(x0, y0, x1, x1, (f32)(D_00244188_00297978 % 120) * -6.2831855f / 120.0f, 0x80, 0x80, func_0027E360(0x31));
}
/* localdecomp:end func_00297978 */
