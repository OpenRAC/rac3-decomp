#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00479AB0 (src/levels/shared/L01_004792D8.c). */
#include "structs/hero.h"

extern struct Hero hero_us;

/* localdecomp:start func_L01_00476258 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D8060, 4");
__asm__(".extern D_L01_001D8068, 4");
extern f32 hud_doubler_scale_us; /* the x2's scale */
extern s32 hud_doubler_red_us; /* the x2's red; green and blue follow it */
extern void gui_element_set_colour(s32, u32);
extern void gui_element_set_size(s32, f32, f32);

/* The bolt multiplier's x2 indicator brightens, dims, and brightens around each beep.
   These windows are in 60 Hz frames. The green and blue words follow the red word. */
void hud_doubler_pulse_us(void) {
    u32 base = 0x70000000;
    u32 colour = (((&hud_doubler_red_us)[2] << 16) | (((&hud_doubler_red_us)[1] << 8) | base)) | hud_doubler_red_us;
    struct Hero *hero = &hero_us;
    s32 t = hero->bolt_mult_timer;

    if (t != 0) {
        if (t < 5) {
            hud_doubler_scale_us -= 0.3f;
        } else if (hero->bolt_mult_timer >= 61 && hero->bolt_mult_timer < 63) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 55 && hero->bolt_mult_timer < 61) {
            (&hud_doubler_red_us)[1] -= 30;
            (&hud_doubler_red_us)[2] -= 30;
            hud_doubler_scale_us -= 0.1f;
        } else if (hero->bolt_mult_timer >= 52 && hero->bolt_mult_timer < 55) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 121 && hero->bolt_mult_timer < 123) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 115 && hero->bolt_mult_timer < 121) {
            (&hud_doubler_red_us)[1] -= 30;
            (&hud_doubler_red_us)[2] -= 30;
            hud_doubler_scale_us -= 0.1f;
        } else if (hero->bolt_mult_timer >= 112 && hero->bolt_mult_timer < 115) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 181 && hero->bolt_mult_timer < 183) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 175 && hero->bolt_mult_timer < 181) {
            (&hud_doubler_red_us)[1] -= 30;
            (&hud_doubler_red_us)[2] -= 30;
            hud_doubler_scale_us -= 0.1f;
        } else if (hero->bolt_mult_timer >= 172 && hero->bolt_mult_timer < 175) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 241 && hero->bolt_mult_timer < 243) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 235 && hero->bolt_mult_timer < 241) {
            (&hud_doubler_red_us)[1] -= 30;
            (&hud_doubler_red_us)[2] -= 30;
            hud_doubler_scale_us -= 0.1f;
        } else if (hero->bolt_mult_timer >= 232 && hero->bolt_mult_timer < 235) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 301 && hero->bolt_mult_timer < 303) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else if (hero->bolt_mult_timer >= 295 && hero->bolt_mult_timer < 301) {
            (&hud_doubler_red_us)[1] -= 30;
            (&hud_doubler_red_us)[2] -= 30;
            hud_doubler_scale_us -= 0.1f;
        } else if (hero->bolt_mult_timer >= 292 && hero->bolt_mult_timer < 295) {
            (&hud_doubler_red_us)[1] += 30;
            (&hud_doubler_red_us)[2] += 30;
            hud_doubler_scale_us += 0.1f;
        } else {
            hud_doubler_red_us = 0xFF;
            (&hud_doubler_red_us)[1] = 0xD5;
            (&hud_doubler_red_us)[2] = 0x7F;
            hud_doubler_scale_us = 1.5f;
        }
    } else {
        hud_doubler_red_us = 0xFF;
        (&hud_doubler_red_us)[1] = 0xD5;
        (&hud_doubler_red_us)[2] = 0x7F;
        hud_doubler_scale_us = 1.5f;
    }
    gui_element_set_colour(0x10007, colour);
    gui_element_set_size(0x10007, hud_doubler_scale_us, hud_doubler_scale_us);
}
/* localdecomp:end func_L01_00476258 */
