#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00584E70 (src/levels/shared/L39_00584698.c) */
typedef struct {
    s32 w[2];
    s32 w8;
    u8 padC[0x1C - 0xC];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    s16 f24;
    s16 f26;
    s16 f28;
    u8 pad2A[2];
    s32 f2C;
    u8 pad30[0x370 - 0x30];
    s32 f370;
    s32 f374;
    f32 f378;
    f32 f37C;
    s32 f380;
    f32 f384;
    s32 f388;
} TextScreen;
extern TextScreen info_slideshow_state_mp_us;
extern f32 screen_fade_mp_us;

/* localdecomp:start func_L39_00584120 */
typedef struct {
    u8 pad0[0x18];
    s32 type;
    s32 count;
    u8 pad20[4];
    s32 end;
} TextPage;
extern TextPage info_slideshow_pages_mp_us[];
extern s32 mp_draw_frame_base_us[];
extern s32 D_001D6D80_sda_00584120;
__asm__(".extern D_001D6D80_sda_00584120, 4");
extern void texture_paging_begin_mp(s32);
extern void display_list_add_image_upload(s32, s32, s32, s32);
extern void text_screen_draw_title(void);
extern void text_screen_draw_fading_line(s32, f32);
extern void text_screen_draw_sliding_line(s32, f32);
extern void func_00384C98(void);
extern void screen_fill_rgba_mp_us(s32, s32, s32, s32);
void info_slideshow_draw_mp(void) {
    s32 i;
    s32 a;
    s32 j;
    s32 k;
    s32 b;
    f32 f;
    if (info_slideshow_state_mp_us.f26 != 0) {
        texture_paging_begin_mp(0);
        display_list_add_image_upload(info_slideshow_state_mp_us.w[(s16)(info_slideshow_state_mp_us.f1C ^ 1)] + 0x10, mp_draw_frame_base_us[0], 0x200, 0x1A0);
        text_screen_draw_title();
        switch (info_slideshow_pages_mp_us[info_slideshow_state_mp_us.f22].type) {
        case 0:
            for (i = 0; i < info_slideshow_pages_mp_us[info_slideshow_state_mp_us.f22].count; i++) {
                a = info_slideshow_state_mp_us.f2C;
                b = D_001D6D80_sda_00584120;
                if (a < b) {
                    f = (f32)a / (f32)b;
                } else if (info_slideshow_pages_mp_us[info_slideshow_state_mp_us.f22].end - b < a) {
                    f = (f32)(info_slideshow_pages_mp_us[info_slideshow_state_mp_us.f22].end - a) / (f32)b;
                } else {
                    f = 1.0f;
                }
                text_screen_draw_fading_line(i, f);
            }
            break;
        case 1:
        case 2:
            k = 0;
            while (k < info_slideshow_pages_mp_us[info_slideshow_state_mp_us.f22].count) {
                j = k + 1;
                text_screen_draw_sliding_line(k, 1.0f - ((f32)info_slideshow_state_mp_us.f2C - (f32)(info_slideshow_pages_mp_us[info_slideshow_state_mp_us.f22].count - j) * (f32)info_slideshow_state_mp_us.f370) / (f32)info_slideshow_state_mp_us.f374);
                k = j;
            }
            break;
        }
        func_00384C98();
    }
    screen_fill_rgba_mp_us(0, 0, 0, (s32)(screen_fade_mp_us * 128.0f));
}
/* localdecomp:end func_L39_00584120 */
