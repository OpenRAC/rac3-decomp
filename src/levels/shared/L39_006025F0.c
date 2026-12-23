#include "common.h"

/* localdecomp:start func_L39_006025F0 */
__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
extern s32 D_L39_00241470;
extern f32 D_L39_00241150[] __attribute__((section(".sdata")));

typedef struct {
    u8 *l[30];
} Lines_006025F0;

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
    Lines_006025F0 lines;
} S_006025F0;

/* Places a message box at (x, y) and breaks its text into lines at bytes of value 1, recording
   the line count and widest line width. mode picks how width is measured (split screen scales
   it); a4 is stored at +0x198, probably a display time. */
void func_L39_006025F0(S_006025F0 *box, s32 mode, f32 x, f32 y, s32 duration) {
    extern void func_0011D534(void *, s32, s32);
    extern void func_0038E150(s32);
    extern s32 func_L01_00412750(u8 *, s32);
    extern s32 func_L01_00412708(u8 *, s32);
    extern s32 func_L01_00480A78(u8 *, s32, f32);
    u8 line[256];
    s32 saved_font;
    s32 line_width = 1;
    s32 line_len = 0;
    s32 i;
    s32 nobreak = 1;
    s32 k;
    s32 c;
    u8 *ch;
    Lines_006025F0 *lines = &box->lines;

    box->pos[0] = x;
    box->pos[1] = y;
    box->duration = duration;
    box->mode = mode;
    box->text[0xFF] = 0;
    box->line_count = 1;
    box->max_width = 0;
    func_0011D534(line, 0, 0x100);
    func_0011D534(lines, 0, 0x78);
    saved_font = D_L39_00241470;
    ch = box->text;
    lines->l[box->line_count - 1] = ch;
    func_0038E150(1);
    for (i = 0; i < 0xFF && *ch != 0; i++, ch++) {
        c = *ch;
        if ((u8)c == 1) {
            *ch = 0;
            line[line_len] = 0;
            nobreak = 0;
            {
                Lines_006025F0 *lp = &box->lines;
                lp->l[box->line_count] = &box->text[i + 1];
            }
            box->line_count += 1;
            if (box->mode != 1) {
                if (box->mode < 2) {
                    if (box->mode == 0) {
                        line_width = func_L01_00412750(line, -1);
                    }
                }
            } else {
                k = *D_L39_00241120;
                if (k >= 2) {
                    line_width = func_L01_00480A78(line, -1, D_L39_00241150[k - 1] / D_L39_00241150[0]);
                } else {
                    line_width = func_L01_00412708(line, -1);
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
            box->max_width = func_L01_00412750(line, -1);
            break;
        case 1:
            k = *D_L39_00241120;
            if (k >= 2) {
                box->max_width = func_L01_00480A78(line, -1, D_L39_00241150[k - 1] / D_L39_00241150[0]);
            } else {
                box->max_width = func_L01_00412708(line, -1);
            }
            break;
        case 2:
            break;
        }
    } else {
        switch (box->mode) {
        case 0:
            line_width = func_L01_00412750(line, -1);
            break;
        case 1:
            k = *D_L39_00241120;
            if (k >= 2) {
                line_width = func_L01_00480A78(line, -1, D_L39_00241150[k - 1] / D_L39_00241150[0]);
            } else {
                line_width = func_L01_00412708(line, -1);
            }
            break;
        case 2:
            break;
        }
        box->max_width = box->max_width < line_width ? line_width : box->max_width;
    }
    func_0038E150(saved_font);
    box->scale[0] = 1.0f;
}
/* localdecomp:end func_L39_006025F0 */
