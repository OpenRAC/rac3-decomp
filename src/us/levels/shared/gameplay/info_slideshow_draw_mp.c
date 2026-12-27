#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"

extern struct InfoSlideshowStateMp info_slideshow_state_mp_us;
extern f32 screen_fade_mp_us;

/* localdecomp:start func_L39_00584120 */
extern struct InfoSlideshowPagesMp info_slideshow_pages_mp_us[];
extern s32 mp_draw_frame_base_us[];
extern s32 D_001D6D80_sda_00584120;
__asm__(".extern D_001D6D80_sda_00584120, 4");
extern void texture_paging_begin_mp(s32);
extern void display_list_add_image_upload(s32, s32, s32, s32);
extern void text_screen_draw_title(void);
extern void text_screen_draw_fading_line(s32, f32);
extern void text_screen_draw_sliding_line(s32, f32);
extern void dma_close_draw_section_us(void);
extern void screen_fill_rgba_mp_us(s32, s32, s32, s32);
/* Draws the slideshow: once a picture is ready it copies it to the frame, draws the page title
   and then the lines, fading them in and out together (style 0) or sliding them through one after
   another (styles 1 and 2). The fade to black is drawn on top. */
void info_slideshow_draw_mp_us(void) {
    s32 i;
    s32 a;
    s32 j;
    s32 k;
    s32 b;
    f32 f;
    if (info_slideshow_state_mp_us.image_ready != 0) {
        texture_paging_begin_mp(0);
        display_list_add_image_upload(info_slideshow_state_mp_us.w[(s16)(info_slideshow_state_mp_us.image_buffer ^ 1)] + 0x10, mp_draw_frame_base_us[0], 0x200, 0x1A0);
        text_screen_draw_title();
        switch (info_slideshow_pages_mp_us[info_slideshow_state_mp_us.page].type) {
        case 0:
            for (i = 0; i < info_slideshow_pages_mp_us[info_slideshow_state_mp_us.page].count; i++) {
                a = info_slideshow_state_mp_us.timer;
                b = D_001D6D80_sda_00584120;
                if (a < b) {
                    f = (f32)a / (f32)b;
                } else if (info_slideshow_pages_mp_us[info_slideshow_state_mp_us.page].duration - b < a) {
                    f = (f32)(info_slideshow_pages_mp_us[info_slideshow_state_mp_us.page].duration - a) / (f32)b;
                } else {
                    f = 1.0f;
                }
                text_screen_draw_fading_line(i, f);
            }
            break;
        case 1:
        case 2:
            k = 0;
            while (k < info_slideshow_pages_mp_us[info_slideshow_state_mp_us.page].count) {
                j = k + 1;
                text_screen_draw_sliding_line(k, 1.0f - ((f32)info_slideshow_state_mp_us.timer - (f32)(info_slideshow_pages_mp_us[info_slideshow_state_mp_us.page].count - j) * (f32)info_slideshow_state_mp_us.unk_370) / (f32)info_slideshow_state_mp_us.unk_374);
                k = j;
            }
            break;
        }
        dma_close_draw_section_us();
    }
    screen_fill_rgba_mp_us(0, 0, 0, (s32)(screen_fade_mp_us * 128.0f));
}
/* localdecomp:end func_L39_00584120 */
