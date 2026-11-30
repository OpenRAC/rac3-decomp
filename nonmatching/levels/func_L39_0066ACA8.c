/* r2e (2026-11-30, nobetter): 14 stays. The -da dumps show gcse already PREs the final halfword as a HImode pseudo (movhi lhu + sll/sra); combine then drops the extension because every set of that pseudo is an lhu (nonzero bits 0xFFFF). Retail keeps the sll, so there one set is not a plain load (or the pseudo is live at entry). New forms: the final if/else in an inline helper taking an s16 mode (11, but the model load moves above the test), s16 local at the top for all tests (57), s16/u16 field x five final-test spellings (14 each), a signed 16-bit bitfield (14), an unsigned one (32). */
/* func_L39_0066ACA8 (Claude wave w3b, 2026-11-30). Replaces the r41 draft (31 diff). */
/* PAL near miss: 14 differences (tools/check.py, level 39, the file's line). The fix against r41: the
 * else-branch callee is level 39's 0x005AC528 = func_L01_0043B9E8(void *, s32 r, s32 g, s32 b) (the
 * functional draft's callee, matched callers in L02_003A0EE8.c and L36_00353598.c), not a one-argument
 * func_L39_005AC528: with r, g, b live into the call, global allocation gives retail's a1/a2/a3 for them
 * and t0 for self, and plain s32 locals with (b << 16) | (g << 8) | r give retail's whole body.
 * Left (one instruction): retail tests the final halfword with `sll $v0, $v1, 16; bnez $v0` (a HImode
 * value: the PRE'd lhu reaches the test in a pseudo whose upper bits are not known), here `bnez $v1`
 * on the lhu result, so the tail is shifted by one word. Tried without change (14): a u16 field with
 * (s16) casts on the early tests, (u16) / (s16)(u16) casts on the final test, a switch on the halfword,
 * an inline s16 getter, a u16 local, u8/s16/u16 colour locals; worse: u16 field + switch (30), inline u16
 * getter (54), the inverted final test (11 diff but the store/call blocks swap places, not closer).
 * A 14-minute permuter run (-j2) found a function-scope zero variable for the tests (and b = zero):
 * with `self->h2FC == zero` (s32 or s16 zero) the final test becomes `sll 16; sra 16; bnez`, retail's
 * sll without the sra (still 14); (u16)self->h2FC == zero: 54. */
#include "common.h"

/* localdecomp:start func_L39_0066ACA8 */
typedef struct { u8 r, g, b; } RGB_0066ACA8;
typedef struct {
    u8 pad0[0x2D0];
    u8 *w2D0;
    u8 pad2D4[0x2FC - 0x2D4];
    s16 h2FC;
} S_0066ACA8;
extern RGB_0066ACA8 D_L39_002462A8[1];
extern void func_L01_0043B9E8(void *, s32, s32, s32);
void func_L39_0066ACA8(S_0066ACA8 *self, s32 idx) {
    s32 r, g, b;
    if (idx == 0) {
        if (self->h2FC == 0) {
            r = 10; g = 10; b = 250;
        } else {
            r = 60; g = 60; b = 100;
        }
    } else if (idx == 1) {
        if (self->h2FC == idx) {
            r = 120; g = 15; b = 0;
        } else if (self->h2FC == 0) {
            r = 250; g = 10; b = 10;
        } else {
            r = 100; g = 60; b = 60;
        }
    } else {
        r = D_L39_002462A8[idx].r;
        g = D_L39_002462A8[idx].g;
        b = D_L39_002462A8[idx].b;
    }
    if (self->h2FC == 0) {
        *(s32 *)(self->w2D0 + 0x78) = (b << 16) | (g << 8) | r;
    } else {
        func_L01_0043B9E8(self->w2D0, r, g, b);
    }
}
/* localdecomp:end func_L39_0066ACA8 */
