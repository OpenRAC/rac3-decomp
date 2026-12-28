#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern s32 mp_strlen_us(char *);
extern void mp_memset_us(void *, s32, s32);
extern char *mp_strcpy_us(void *, void *);
extern void mp_chat_text_add_us(s32, char *);

/* localdecomp:start func_L39_0067C898 */
extern s32 font_index_mp_us;
extern f32 mp_text_screen_width_us;
extern s32 mp_city_chat_count_us;
extern s32 mp_city_chat_pending_us;
extern char mp_chat_log_lines_us[128][0x70];
extern s32 mp_city_chat_line_owners_us[128];
extern void func_00389920(s32);
extern s32 galaxy_map_screen_pre_draw(char *, s32, f32);
extern void mp_strncpy_us(char *, char *, s32);

/* Word-wraps `text` into lines of at most 0.38 of a width value (measured with `galaxy_map_screen_pre_draw`)
 * and appends them to a 128-line log with the given owner, dropping the oldest lines when full. */
void mp_chat_text_add_us(s32 owner, char *text) {
    char buf[10][0x70];
    s32 i;
    char *line;
    s32 len;
    s32 total;
    s32 k;
    s32 space;
    s32 saved;
    s32 maxw;
    s32 n;
    s32 lines;

    if (text == 0) {
        return;
    }
    n = 1;
    len = mp_strlen_us(text);
    total = 0;
    saved = font_index_mp_us;
    k = 1;
    lines = 0;
    space = -1;
    func_00389920(1);
    galaxy_map_screen_pre_draw(text, len, 1.0f);
    maxw = mp_text_screen_width_us * 0.38f;
    if (len > 0) {
        line = buf[0];
        do {
            if (((u8 *)text)[k - 1] == ' ') {
                space = k;
            }
#ifdef VERSION_ASIA
            n = lines + 1;
#endif
            mp_memset_us(line, 0, 0x70);
            mp_strncpy_us(line, text, k);
            if (galaxy_map_screen_pre_draw(line, len, 1.0f) >= maxw) {
                if (space != -1) {
                    k = space;
                }
                mp_memset_us(line, 0, 0x70);
                total += k;
                space = -1;
                mp_strncpy_us(line, text, k);
                text += k;
                line += 0x70;
                lines++;
                k = 1;

            } else {
                k++;
            }
#ifndef VERSION_ASIA
            n = lines + 1;
#endif
        } while (total + k <= len);
    }
    func_00389920(saved);
    if (mp_city_chat_count_us + n >= 0x80) {
        for (i = 0; i < 0x80 - n; i++) {
            mp_strncpy_us(mp_chat_log_lines_us[i], mp_chat_log_lines_us[i + n], 0x6F);
            mp_chat_log_lines_us[i][0x6F] = 0;
        }
        mp_city_chat_count_us -= n;
    }
    for (k = 0; k < n; k++) {
        mp_city_chat_line_owners_us[mp_city_chat_count_us] = owner;
        mp_strcpy_us(mp_chat_log_lines_us[mp_city_chat_count_us], buf[k]);
        mp_chat_log_lines_us[mp_city_chat_count_us][0x6F] = 0;
        mp_city_chat_count_us++;
        mp_city_chat_pending_us++;
    }
}
/* localdecomp:end func_L39_0067C898 */
