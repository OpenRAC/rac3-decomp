#include "common.h"

typedef struct S_0067EF00 {
    s32 f0;
    s32 f4;
    s32 f8;
} S_0067EF00;

/* declared by functions of L39_0067EF00.c, which this file was cut from */
extern s32 func_00120884(char *);
extern void func_0011D534(void *, s32, s32);
extern char *func_001206F4(void *, void *);
extern void func_L39_0067F3B8(s32, char *);

/* localdecomp:start func_L39_0067F3B8 */
/*
 * mp_chat_text_add: Word-wraps text into lines and appends them to the chat log. A line is as
 * long as fits in 0.38 of the screen width D_L39_00245C38 at the font size of
 * func_L01_0048AA30; the break goes at the last space seen, else at the character that
 * overflowed. The text is cut into at most 10 lines of 0x70 bytes. When the log
 * (D_L39_003CE740, 0x80 lines of 0x70 bytes) would overflow it first scrolls up by the number
 * of new lines. Each new line gets the owner id in D_L39_003D1F40 and is counted in
 * D_L39_0024D768 (lines) and D_L39_0024D76C (added since the last read). Does nothing for a
 * null text.
 */
extern s32 D_L39_00241470;
extern f32 D_L39_00245C38;
extern s32 D_L39_0024D768;
extern s32 D_L39_0024D76C;
extern char D_L39_003CE740[128][0x70];
extern s32 D_L39_003D1F40[128];
extern void func_0038E150(s32);
extern s32 func_L01_0048AA30(char *, s32, f32);
extern void func_00120D28(char *, char *, s32);

void func_L39_0067F3B8(s32 owner, char *text) {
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
    text_len = func_00120884(text);
    consumed = 0;
    saved_font = D_L39_00241470;
    line_len = 1;
    lines_done = 0;
    last_space = -1;
    func_0038E150(1);
    func_L01_0048AA30(text, text_len, 1.0f);
    max_width = D_L39_00245C38 * 0.38f;
    if (text_len > 0) {
        line_ptr = lines_buf[0];
        do {
            line_count = lines_done + 1;
            if (((u8 *)text)[line_len - 1] == ' ') {
                last_space = line_len;
            }
            func_0011D534(line_ptr, 0, 0x70);
            func_00120D28(line_ptr, text, line_len);
            if (func_L01_0048AA30(line_ptr, text_len, 1.0f) >= max_width) {
                if (last_space != -1) {
                    line_len = last_space;
                }
                func_0011D534(line_ptr, 0, 0x70);
                consumed += line_len;
                last_space = -1;
                func_00120D28(line_ptr, text, line_len);
                text += line_len;
                line_ptr += 0x70;
                lines_done = line_count;
                line_len = 1;
            } else {
                line_len++;
            }
        } while (consumed + line_len <= text_len);
    }
    func_0038E150(saved_font);
    if (D_L39_0024D768 + line_count >= 0x80) {
        for (scroll_row = 0; scroll_row < 0x80 - line_count; scroll_row++) {
            func_00120D28(D_L39_003CE740[scroll_row], D_L39_003CE740[scroll_row + line_count], 0x6F);
            D_L39_003CE740[scroll_row][0x6F] = 0;
        }
        D_L39_0024D768 -= line_count;
    }
    for (line_len = 0; line_len < line_count; line_len++) {
        D_L39_003D1F40[D_L39_0024D768] = owner;
        func_001206F4(D_L39_003CE740[D_L39_0024D768], lines_buf[line_len]);
        D_L39_003CE740[D_L39_0024D768][0x6F] = 0;
        D_L39_0024D768++;
        D_L39_0024D76C++;
    }
}
/* localdecomp:end func_L39_0067F3B8 */
