#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006025F0 */
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 font_index_mp;
extern f32 mp_split_text_width_table[] __attribute__((section(".sdata")));

typedef struct {
    u8 *l[30];
} MpMessageBoxLines;

typedef struct {
    f32 *pos;
    f32 *scale;
    u8 pad8[0x80];
    u8 text[0x100];
    u8 pad188[0x8];
    s32 line_count;
    u8 pad194[0x4];
    s32 duration;
    u8 pad19C[0x8];
    s32 mode;
    u8 pad1A8[0xC];
    s32 max_width;
    MpMessageBoxLines lines;
} MpMessageBoxLayout;

/* Places a message box at (x, y) and breaks its text into lines at bytes of value 1, recording
   the line count and widest line width. mode picks how width is measured (split screen scales
   it); a4 is stored at +0x198, probably a display time. */
void message_box_layout_mp(MpMessageBoxLayout *box, s32 mode, f32 x, f32 y, s32 duration) {
    extern void mp_memset(void *, s32, s32);
    extern void font_select(s32);
    extern s32 text_width_font1(u8 *, s32);
    extern s32 font_string_width_unscaled(u8 *, s32);
    extern s32 cheats_menu_pre_draw(u8 *, s32, f32);
    u8 line[256];
    s32 saved_font;
    s32 line_width = 1;
    s32 line_len = 0;
    s32 i;
    s32 nobreak = 1;
    s32 k;
    s32 c;
    u8 *ch;
    MpMessageBoxLines *lines = &box->lines;

    box->pos[0] = x;
    box->pos[1] = y;
    box->duration = duration;
    box->mode = mode;
    box->text[0xFF] = 0;
    box->line_count = 1;
    box->max_width = 0;
    mp_memset(line, 0, 0x100);
    mp_memset(lines, 0, 0x78);
    saved_font = font_index_mp;
    ch = box->text;
    lines->l[box->line_count - 1] = ch;
    font_select(1);
    for (i = 0; i < 0xFF && *ch != 0; i++, ch++) {
        c = *ch;
        if ((u8)c == 1) {
            *ch = 0;
            line[line_len] = 0;
            nobreak = 0;
            {
                MpMessageBoxLines *lp = &box->lines;
                lp->l[box->line_count] = &box->text[i + 1];
            }
            box->line_count += 1;
            if (box->mode != 1) {
                if (box->mode < 2) {
                    if (box->mode == 0) {
                        line_width = text_width_font1(line, -1);
                    }
                }
            } else {
                k = *mp_local_player_count;
                if (k >= 2) {
                    line_width = cheats_menu_pre_draw(line, -1, mp_split_text_width_table[k - 1] / mp_split_text_width_table[0]);
                } else {
                    line_width = font_string_width_unscaled(line, -1);
                }
            }
            line_len = 0;
            box->max_width = box->max_width < line_width ? line_width : box->max_width;
        } else {
            line[line_len] = c;
            line_len++;
        }
    }
    if (nobreak != 0) {
        switch (box->mode) {
        case 0:
            box->max_width = text_width_font1(line, -1);
            break;
        case 1:
            k = *mp_local_player_count;
            if (k >= 2) {
                box->max_width = cheats_menu_pre_draw(line, -1, mp_split_text_width_table[k - 1] / mp_split_text_width_table[0]);
            } else {
                box->max_width = font_string_width_unscaled(line, -1);
            }
            break;
        case 2:
            break;
        }
    } else {
        switch (box->mode) {
        case 0:
            line_width = text_width_font1(line, -1);
            break;
        case 1:
            k = *mp_local_player_count;
            if (k >= 2) {
                line_width = cheats_menu_pre_draw(line, -1, mp_split_text_width_table[k - 1] / mp_split_text_width_table[0]);
            } else {
                line_width = font_string_width_unscaled(line, -1);
            }
            break;
        case 2:
            break;
        }
        box->max_width = box->max_width < line_width ? line_width : box->max_width;
    }
    font_select(saved_font);
    box->scale[0] = 1.0f;
}
/* localdecomp:end func_L39_006025F0 */
