#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_004B98E8 (src/levels/shared/L40_004B98E8.c) */
/* localdecomp:start func_L39_005E4CD8 */
extern s32 D_L39_00243CE0;
extern s32 D_L39_00243CE4;
extern u8 D_L39_00243D48_005E4CD8[];
extern u8 D_L39_00243D58_005E4CD8[];
extern u8 mp_help_messages_enabled_us[];
extern u8 D_001A5996[];
extern s32 gui_context_index(void);
extern s32 list_widget_get_us(s32);
extern s32 gui_text_table_cell(void *, s32, s32);
extern s32 text_get_us(s32);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);

/* Builds two lines of text into buffers from the current player's mode (`gui_context_index` gives
 * 0-3): each uses text_get strings and picks one of two strings from a flag, printed through
 * `mp_sprintf_us`. */
void mp_option_rows_refresh_us(void) {
    s32 mode = 0;

    switch (gui_context_index()) {
    case 0:
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    }
    if (D_L39_00243CE0 >= 0) {
        u8 *buf = (u8 *)gui_text_table_cell((void *)list_widget_get_us(mode), 0, D_L39_00243CE0);
        u8 *fmt = D_L39_00243D48_005E4CD8;
        s32 a = text_get_us(0x142);
        s32 b = text_get_us(0x18E);
        s32 c;
        if (mp_help_messages_enabled_us[0] != 0) {
            c = text_get_us(0x175);
        } else {
            c = text_get_us(0x176);
        }
        mp_sprintf_us(buf, fmt, a, b, c);
    }
    if (D_L39_00243CE4 >= 0) {
        u8 *buf = (u8 *)gui_text_table_cell((void *)list_widget_get_us(mode), 0, D_L39_00243CE4);
        u8 *fmt = D_L39_00243D58_005E4CD8;
        s32 a = text_get_us(0x148);
        s32 c;
        if (D_001A5996[0] != 0) {
            c = text_get_us(0x175);
        } else {
            c = text_get_us(0x176);
        }
        mp_sprintf_us(buf, fmt, a, c);
    }
}
/* localdecomp:end func_L39_005E4CD8 */
