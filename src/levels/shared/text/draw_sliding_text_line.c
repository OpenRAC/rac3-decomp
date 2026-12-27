#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/draw_sliding_text_line.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_00585620 */


extern struct InfoSlideshowStateMp info_slideshow_state_mp;
extern struct InfoSlideshowPagesMp info_slideshow_pages_mp[];
extern s32 mp_screen_width;
extern s32 mp_strlen(char *);
extern s32 font_string_width_unscaled(char *, s32);
extern s32 text_screen_slide_ease(f32, f32, f32);
extern void font_set_window_forward(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font_print_window_mp(void *, f32, f32, s32, char *, s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);

/* from rac2-decomp's func_L00_002E30B8 */
void draw_sliding_text_line(char *text, f32 t, s32 mode, s32 color, s32 y, s32 pass) {
    s32 box[8];
    s32 x = 0;
    f32 alpha = 0.0f;
    s32 width = font_string_width_unscaled(text, mp_strlen(text));
    switch (mode) {
    case 1:
        x = (s32)t;
    case 0:
        alpha = 1.0f;
        x += mp_screen_width / 2;
        break;
    case 2:
        x = text_screen_slide_ease(info_slideshow_state_mp.slide, (f32)(mp_screen_width / 2) + (f32)width, t) - width;
        alpha = t;
        break;
    case 3:
        x = width + mp_screen_width - text_screen_slide_ease(info_slideshow_state_mp.slide, (f32)(mp_screen_width / 2) + (f32)width, 1.0f - t);
        alpha = 1.0f - t;
        break;
    }
    if (pass == 0) {
        font_set_window_forward(box, y, y + info_slideshow_pages_mp[info_slideshow_state_mp.page].height, -mp_screen_width, mp_screen_width * 2,
                      x, y + info_slideshow_pages_mp[info_slideshow_state_mp.page].height / 2, info_slideshow_state_mp.style, 3);
        font_print_window_mp(box, 1.0f, 1.0f, color, text, -1, 0x80000000UL);
    } else if (pass == 1) {
        s32 shade = (s32)(alpha * 96.0f) << 24;
        fx_screen_rect(y + 2, y + info_slideshow_pages_mp[info_slideshow_state_mp.page].height - 2, -mp_screen_width,
                      mp_screen_width * 2, shade);
    }
}
/* localdecomp:end func_L39_00585620 */
