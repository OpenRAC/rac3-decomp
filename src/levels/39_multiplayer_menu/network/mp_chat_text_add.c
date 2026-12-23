#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct S_0067EF00 {
    s32 f0;
    s32 f4;
    s32 f8;
} S_0067EF00;

/* declared by functions of L39_0067EF00.c, which this file was cut from */
extern s32 mp_strlen(char *);
extern void mp_memset(void *, s32, s32);
extern char *mp_strcpy(void *, void *);
extern void mp_chat_text_add(s32, char *);

/* localdecomp:start func_L39_0067F3B8 */
/*
 * mp_chat_text_add: Word-wraps text into lines and appends them to the chat log. A line is as
 * long as fits in 0.38 of the screen width `mp_text_screen_width` at the font size of
 * `galaxy_map_screen_pre_draw`; the break goes at the last space seen, else at the character that
 * overflowed. The text is cut into at most 10 lines of 0x70 bytes. When the log
 * (`mp_chat_log_lines`, 0x80 lines of 0x70 bytes) would overflow it first scrolls up by the number
 * of new lines. Each new line gets the owner id in `mp_city_chat_line_owners` and is counted in
 * `mp_city_chat_count` (lines) and `mp_city_chat_pending` (added since the last read). Does nothing for a
 * null text.
 */
extern s32 font_index_mp;
extern f32 mp_text_screen_width;
extern s32 mp_city_chat_count;
extern s32 mp_city_chat_pending;
extern char mp_chat_log_lines[128][0x70];
extern s32 mp_city_chat_line_owners[128];
extern void font_select(s32);
extern s32 galaxy_map_screen_pre_draw(char *, s32, f32);
extern void mp_strncpy(char *, char *, s32);

void mp_chat_text_add(s32 owner, char *text) {
    char lines_buf[10][0x70];
    s32 scroll_row;
    char *line_ptr;
    s32 text_len;
    s32 consumed;
    s32 line_len;
    s32 last_space;
    s32 saved_font;
    s32 max_width;
    s32 line_count;
    s32 lines_done;

    if (text == 0) {
        return;
    }
    line_count = 1;
    text_len = mp_strlen(text);
    consumed = 0;
    saved_font = font_index_mp;
    line_len = 1;
    lines_done = 0;
    last_space = -1;
    font_select(1);
    galaxy_map_screen_pre_draw(text, text_len, 1.0f);
    max_width = mp_text_screen_width * 0.38f;
    if (text_len > 0) {
        line_ptr = lines_buf[0];
        do {
            line_count = lines_done + 1;
            if (((u8 *)text)[line_len - 1] == ' ') {
                last_space = line_len;
            }
            mp_memset(line_ptr, 0, 0x70);
            mp_strncpy(line_ptr, text, line_len);
            if (galaxy_map_screen_pre_draw(line_ptr, text_len, 1.0f) >= max_width) {
                if (last_space != -1) {
                    line_len = last_space;
                }
                mp_memset(line_ptr, 0, 0x70);
                consumed += line_len;
                last_space = -1;
                mp_strncpy(line_ptr, text, line_len);
                text += line_len;
                line_ptr += 0x70;
                lines_done = line_count;
                line_len = 1;
            } else {
                line_len++;
            }
        } while (consumed + line_len <= text_len);
    }
    font_select(saved_font);
    if (mp_city_chat_count + line_count >= 0x80) {
        for (scroll_row = 0; scroll_row < 0x80 - line_count; scroll_row++) {
            mp_strncpy(mp_chat_log_lines[scroll_row], mp_chat_log_lines[scroll_row + line_count], 0x6F);
            mp_chat_log_lines[scroll_row][0x6F] = 0;
        }
        mp_city_chat_count -= line_count;
    }
    for (line_len = 0; line_len < line_count; line_len++) {
        mp_city_chat_line_owners[mp_city_chat_count] = owner;
        mp_strcpy(mp_chat_log_lines[mp_city_chat_count], lines_buf[line_len]);
        mp_chat_log_lines[mp_city_chat_count][0x6F] = 0;
        mp_city_chat_count++;
        mp_city_chat_pending++;
    }
}
/* localdecomp:end func_L39_0067F3B8 */
