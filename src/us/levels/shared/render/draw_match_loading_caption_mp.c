#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00679AE0 (src/levels/shared/L39_00677F28.c) */
extern void font_print_centered_mp(s32, s32, s32, s32, s32, f32);
extern s32 D_L39_00246780_006770E8[] __attribute__((section(".sdata")));
extern s32 D_L39_00240484;
extern u8 mp_menu_language_index_us[];
extern s32 D_L39_00240484;

/* localdecomp:start func_L39_006770E8 */
extern void font_print_centered_mp(s32, s32, s32, s32, s32, f32);
extern s32 D_L39_00246780_006770E8[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00246780_006770E8, 4");
extern s32 D_L39_00240484;
extern u8 mp_menu_language_index_us[];
extern s32 mp_match_loading_caption_alpha_us;
__asm__(".extern D_L39_00246820, 4");
extern s32 mp_match_loading_caption_pulse_dir_us;
__asm__(".extern D_L39_00246824, 4");
extern f32 mp_match_loading_caption_height_fraction_us;
__asm__(".extern D_L39_00246828, 4");

/* Pulses an alpha value between 32 and 128 and draws text through `font_print_centered_mp` using that
 * alpha, a scaled position and a string chosen by the current index. */
void draw_match_loading_caption_mp_us(s32 *p) {
    s32 col = (mp_match_loading_caption_alpha_us << 24) | 0x66CCFF;
    mp_match_loading_caption_alpha_us += mp_match_loading_caption_pulse_dir_us * 2;
    if (mp_match_loading_caption_alpha_us < 32) { mp_match_loading_caption_pulse_dir_us = 1; } else if (mp_match_loading_caption_alpha_us > 128) { mp_match_loading_caption_pulse_dir_us = -1; }
    font_print_centered_mp(*p, (s32)(mp_match_loading_caption_height_fraction_us * (f32)D_L39_00240484), col, D_L39_00246780_006770E8[mp_menu_language_index_us[0]], -1, 1.2f);
}
/* localdecomp:end func_L39_006770E8 */
