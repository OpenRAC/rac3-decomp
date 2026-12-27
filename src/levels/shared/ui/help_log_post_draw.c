#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* declared by functions of L01_004A1910.c, which this file was cut from */
extern void help_log_post_draw();

/* localdecomp:start func_L01_004A23F8 */
extern s32 help_log_speaker_picture_height_ready;
__asm__(".extern D_L01_001E0D20, 4");
extern s32 help_log_speaker_picture_height;
__asm__(".extern D_L01_001E0D1C, 4");
extern s32 help_log_selected_message;
__asm__(".extern D_L01_001D96C4, 4");
extern s32 help_log_speaker_picture_x;
__asm__(".extern D_L01_001D9704, 4");
extern s32 help_log_speaker_picture_y;
__asm__(".extern D_L01_001D9708, 4");
extern s32 help_log_speaker_picture_width;
__asm__(".extern D_L01_001D970C, 4");
extern u16 help_history[];
extern struct HelpTable *help_table;
extern void pause_menu_screen_post_draw(void);
extern s32 text_find(s32);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/*
 * Post-draw callback of the help log: runs the shared post-draw hook, then draws a picture chosen
 * by the selected message's value (probably who is speaking).
 */
void help_log_post_draw() {
    if (help_log_speaker_picture_height_ready == 0) {
        help_log_speaker_picture_height_ready = 1;
        help_log_speaker_picture_height = (f32)help_log_speaker_picture_width * 1.1071428f;
    }
    pause_menu_screen_post_draw();
    switch (help_table[text_find(help_history[help_log_selected_message])].icon) {
    case 0x1DC:
        fx_screen_rect_textured(help_log_speaker_picture_x, help_log_speaker_picture_y, help_log_speaker_picture_width, help_log_speaker_picture_height, 0, 0, 0x40, 0x40, 0x80808080, fx_tex0(0x5C));
        break;
    case 0xB0E:
        fx_screen_rect_textured(help_log_speaker_picture_x, help_log_speaker_picture_y, help_log_speaker_picture_width, help_log_speaker_picture_height, 0, 0, 0x40, 0x40, 0x80808080, fx_tex0(0x61));
        break;
    case 0x150E:
        fx_screen_rect_textured(help_log_speaker_picture_x, help_log_speaker_picture_y, help_log_speaker_picture_width, help_log_speaker_picture_height, 0, 0, 0x40, 0x40, 0x80808080, fx_tex0(0x5D));
        break;
    case 0x166A:
        fx_screen_rect_textured(help_log_speaker_picture_x, help_log_speaker_picture_y, help_log_speaker_picture_width, help_log_speaker_picture_height, 0, 0, 0x40, 0x40, 0x80808080, fx_tex0(0x62));
        break;
    case 0x1736:
        fx_screen_rect_textured(help_log_speaker_picture_x, help_log_speaker_picture_y, help_log_speaker_picture_width, help_log_speaker_picture_height, 0, 0, 0x40, 0x40, 0x80808080, fx_tex0(0x5E));
        break;
    }
}
/* localdecomp:end func_L01_004A23F8 */
