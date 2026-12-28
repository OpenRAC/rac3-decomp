#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern void draw_splash_caption_mp_us(void);

/* localdecomp:start func_L39_00675540 */
extern u8 mp_caption_1_ucs2[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_1_ucs2, 4");
extern u8 mp_caption_1_text[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_1_text, 4");
extern u8 mp_caption_2_ucs2[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_2_ucs2, 4");
extern u8 mp_caption_2_text[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_2_text, 4");
#ifdef VERSION_ASIA
extern void ucs2_to_charset(void *, void *);
#endif
extern void font_print_centered_mp(s32, s32, s32, s32, s32, f32);
extern s32 mp_splash_caption_alpha_us;
__asm__(".extern D_L39_00246798, 4");
extern s32 mp_splash_caption_pulse_dir_us;
__asm__(".extern D_L39_0024679C, 4");
extern f32 mp_splash_caption_height_fraction_us;
__asm__(".extern D_L39_002467A0, 4");
extern s32 D_L39_00246780_00675540[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00246780_00675540, 4");
extern s32 D_L39_00240480;
extern s32 D_L39_00240484;
extern u8 mp_menu_language_index_us[];

/* Draws a pulsing text line: steps an alpha value between 32 and 128, then calls `font_print_centered_mp`
 * with a light blue colour at half the screen width. */
void draw_splash_caption_mp_us(void) {
    s32 col = (mp_splash_caption_alpha_us << 24) | 0x66CCFF;
    s32 half = D_L39_00240480 >> 1;
    mp_splash_caption_alpha_us += mp_splash_caption_pulse_dir_us * 2;
    if (mp_splash_caption_alpha_us < 32) { mp_splash_caption_pulse_dir_us = 1; } else if (mp_splash_caption_alpha_us > 128) { mp_splash_caption_pulse_dir_us = -1; }
#ifdef VERSION_ASIA
    ucs2_to_charset(mp_caption_1_ucs2, mp_caption_1_text);
    ucs2_to_charset(mp_caption_2_ucs2, mp_caption_2_text);
#endif
    font_print_centered_mp(half, (s32)(mp_splash_caption_height_fraction_us * (f32)D_L39_00240484), col, D_L39_00246780_00675540[mp_menu_language_index_us[0]], -1, 1.2f);
}
/* localdecomp:end func_L39_00675540 */
