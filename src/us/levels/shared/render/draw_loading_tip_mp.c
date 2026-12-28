#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern s32 D_L39_00240480;
extern s32 D_L39_00240484;

/* localdecomp:start func_L39_00676910 */
extern u8 text_box_loading_tip;
__asm__(".extern text_box_loading_tip, 16");
extern s32 mp_strlen_us(char *);
extern void draw_text_in_box_mp(s32, s32, s32, s32, unsigned long, char *, s32);
extern f32 mp_loading_tip_box_x_us;
__asm__(".extern D_L39_002467E4, 4");
extern f32 mp_loading_tip_box_y_us;
__asm__(".extern D_L39_002467E8, 4");
extern f32 mp_loading_tip_box_width_us;
__asm__(".extern D_L39_002467EC, 4");
extern f32 mp_loading_tip_box_height_us;
__asm__(".extern D_L39_002467F0, 4");
extern char mp_loading_tip_text_us[];

/* Scales four stored fractions by two screen-size values and draws a rectangle with
 * `draw_text_in_box_mp`, using colour 0x8066CCFF and the text `mp_loading_tip_text_us`. */
void draw_loading_tip_mp_us(void) {
    f32 w = (f32)D_L39_00240480;
    f32 h = (f32)D_L39_00240484;
    s32 x = (s32)(mp_loading_tip_box_x_us * w);
    s32 y = (s32)(mp_loading_tip_box_y_us * h);
    s32 ww = (s32)(mp_loading_tip_box_width_us * w);
    s32 hh = (s32)(mp_loading_tip_box_height_us * h);
#ifdef VERSION_ASIA
    text_box_loading_tip = 1;
#endif
    draw_text_in_box_mp(x, y, ww, hh, 0x8066CCFF, mp_loading_tip_text_us, mp_strlen_us(mp_loading_tip_text_us));
#ifdef VERSION_ASIA
    text_box_loading_tip = 0;
#endif
}
/* localdecomp:end func_L39_00676910 */
