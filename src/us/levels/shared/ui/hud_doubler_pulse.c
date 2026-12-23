/* NTSC-U counterpart of func_L01_00479AB0 (src/levels/shared/L01_004792D8.c). */
#include "structs/hero.h"

extern struct Hero D_001A4BE0;

/* localdecomp:start func_L01_00476258 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D8060, 4");
__asm__(".extern D_L01_001D8068, 4");
extern f32 D_L01_001D8060; /* the x2's scale */
extern s32 D_L01_001D8068; /* the x2's red; green and blue follow it */
extern void func_L01_005130C8(s32, u32);
extern void func_L01_00513548(s32, f32, f32);

/* The bolt multiplier's x2 indicator brightens, dims, and brightens around each beep.
   These windows are in 60 Hz frames. The green and blue words follow the red word. */
void func_L01_00476258(void) {
    u32 base = 0x70000000;
    u32 colour = (((&D_L01_001D8068)[2] << 16) | (((&D_L01_001D8068)[1] << 8) | base)) | D_L01_001D8068;
    struct Hero *hero = &D_001A4BE0;
    s32 t = hero->bolt_mult_timer;

    if (t != 0) {
        if (t < 5) {
            D_L01_001D8060 -= 0.3f;
        } else if (hero->bolt_mult_timer >= 61 && hero->bolt_mult_timer < 63) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 55 && hero->bolt_mult_timer < 61) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (hero->bolt_mult_timer >= 52 && hero->bolt_mult_timer < 55) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 121 && hero->bolt_mult_timer < 123) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 115 && hero->bolt_mult_timer < 121) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (hero->bolt_mult_timer >= 112 && hero->bolt_mult_timer < 115) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 181 && hero->bolt_mult_timer < 183) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 175 && hero->bolt_mult_timer < 181) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (hero->bolt_mult_timer >= 172 && hero->bolt_mult_timer < 175) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 241 && hero->bolt_mult_timer < 243) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 235 && hero->bolt_mult_timer < 241) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (hero->bolt_mult_timer >= 232 && hero->bolt_mult_timer < 235) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 301 && hero->bolt_mult_timer < 303) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (hero->bolt_mult_timer >= 295 && hero->bolt_mult_timer < 301) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (hero->bolt_mult_timer >= 292 && hero->bolt_mult_timer < 295) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else {
            D_L01_001D8068 = 0xFF;
            (&D_L01_001D8068)[1] = 0xD5;
            (&D_L01_001D8068)[2] = 0x7F;
            D_L01_001D8060 = 1.5f;
        }
    } else {
        D_L01_001D8068 = 0xFF;
        (&D_L01_001D8068)[1] = 0xD5;
        (&D_L01_001D8068)[2] = 0x7F;
        D_L01_001D8060 = 1.5f;
    }
    func_L01_005130C8(0x10007, colour);
    func_L01_00513548(0x10007, D_L01_001D8060, D_L01_001D8060);
}
/* localdecomp:end func_L01_00476258 */
