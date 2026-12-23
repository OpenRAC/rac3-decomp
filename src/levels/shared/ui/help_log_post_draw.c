#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} GameModeHandlerLeaveMoby;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} S_2EC760_0049E648;

/* declared by functions of L01_004A1910.c, which this file was cut from */
extern void help_log_post_draw();

/* localdecomp:start func_L01_004A23F8 */
typedef struct {
    char *text;
    s32 id;
    s32 voice;
    s16 fC;
    s16 fE;
} HelpTableRow;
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
extern HelpTableRow *help_table;
extern void pause_menu_screen_post_draw(void);
extern s32 text_find(s32);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Post-draw callback of the help log: runs the shared post-draw hook, then draws a picture
   chosen by the selected message's value at +0xE (probably who is speaking). */
void help_log_post_draw() {
    if (help_log_speaker_picture_height_ready == 0) {
        help_log_speaker_picture_height_ready = 1;
        help_log_speaker_picture_height = (f32)help_log_speaker_picture_width * 1.1071428f;
    }
    pause_menu_screen_post_draw();
    switch (help_table[text_find(help_history[help_log_selected_message])].fE) {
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
