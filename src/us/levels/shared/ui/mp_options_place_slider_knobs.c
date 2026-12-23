#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005E5CD8 (src/levels/shared/L39_005E5678.c) */
/* localdecomp:start func_L39_005E3768 */
extern s32 mp_player_settings_us[];
extern f32 D_001D837C_sda_005E3768;
extern f32 D_001D8380_sda_005E3768;
extern f32 D_001D8384_sda_005E3768;
__asm__(".extern D_001D837C_sda_005E3768, 4");
__asm__(".extern D_001D8380_sda_005E3768, 4");
__asm__(".extern D_001D8384_sda_005E3768, 4");
extern void gui_element_get_position(s32, f32 *, f32 *);
extern void gui_element_set_position(s32, f32, f32);

/* Reads two values (indices 3 and 4) from `mp_player_settings_us`, scales them by 1/1024, and uses them to set
 * the x positions of two UI elements (ids 0x1E0009 and 0x1E000C) between two global bounds, keeping
 * their y. */
void mp_options_place_slider_knobs(void) {
    f32 y1, x1, y0, x0;
    f32 a, b, base, d;
    f32 e = 0.008f;
    f32 z = 0.0f;

    b = (f32)mp_player_settings_us[3] * (1.0f / 1024.0f);
    a = (f32)mp_player_settings_us[4] * (1.0f / 1024.0f);
    x0 = z;
    y0 = z;
    x1 = z;
    y1 = z;
    gui_element_get_position(0x1E0009, &x0, &y0);
    gui_element_get_position(0x1E000C, &x1, &y1);
    base = D_001D837C_sda_005E3768 + D_001D8384_sda_005E3768;
    d = D_001D8380_sda_005E3768 - base - e;
    base = base + e;
    x0 = base + d * b;
    x1 = base + d * a;
    gui_element_set_position(0x1E0009, x0, y0);
    gui_element_set_position(0x1E000C, x1, y1);
}
/* localdecomp:end func_L39_005E3768 */
