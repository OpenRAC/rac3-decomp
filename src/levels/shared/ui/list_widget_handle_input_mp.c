#include "common.h"

/* localdecomp:start func_L39_005E89A0 */
extern u8 *func_L39_005E7FF8(u8 *a0, s32 a1, s32 a2);
extern s32 func_L39_005F3548(s32, s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern void func_003BB590(s32);
typedef struct { u8 p0[4]; s32 first_row; s32 cursor; s32 row_count; s32 visible_rows; u8 p14[8]; s32 scroll_state; u8 p20[0x30]; f32 top_y; f32 row_height; u8 p58[4]; f32 highlight_x; u8 p60[0x18]; f32 highlight_y_offset; } O_005E89A0;
/* Moves the list cursor on Up or Down, skipping rows whose first cell has state 4 and scrolling
   when the cursor would leave the visible rows, then places the highlight on the cursor. */
void func_L39_005E89A0(O_005E89A0 *list, s32 buttons) {
    f32 top_y = list->top_y;
    f32 row_height = list->row_height;
    if (buttons & 0x1000) {
        s32 a = list->first_row + list->cursor;
        if (a > 0) {
            s32 b = a - 1;
            while (b > 0 && *(s32 *)(func_L39_005E7FF8((u8 *)list, 0, b) + 0x20) == 4) b--;
            if (*(s32 *)(func_L39_005E7FF8((u8 *)list, 0, b) + 0x20) != 4) {
                if (list->cursor + 1 >= a - b) {
                    list->cursor = b - list->first_row;
                } else {
                    list->first_row += 1 - ((a - b) - list->cursor);
                    list->cursor = -1;
                }
            }
        }
        func_L39_005F3548(3, 0, 0);
        if (list->cursor < 0) {
            list->cursor = 0;
            if (list->first_row - 1 >= 0) list->scroll_state = 2;
        }
    } else if (buttons & 0x4000) {
        s32 c = list->first_row + list->cursor;
        if (c < list->row_count - 1) {
            s32 b = c + 1;
            while (b < list->row_count - 1 && *(s32 *)(func_L39_005E7FF8((u8 *)list, 0, b) + 0x20) == 4) b++;
            if (*(s32 *)(func_L39_005E7FF8((u8 *)list, 0, b) + 0x20) != 4) {
                if (list->visible_rows - list->cursor >= b - c) {
                    list->cursor = b - list->first_row;
                } else {
                    list->cursor = list->visible_rows;
                    list->first_row = b - list->visible_rows;
                }
            }
        }
        func_L39_005F3548(3, 0, 0);
        if (list->visible_rows - 1 < list->cursor) {
            list->cursor = list->visible_rows - 1;
            if (list->first_row + 1 <= list->row_count - list->visible_rows) list->scroll_state = 1;
        }
    }
    func_L01_00516470(0x4F00AF, list->highlight_x, top_y + (f32)list->cursor * row_height - list->highlight_y_offset);
    func_003BB590(0x4F00AF);
}
/* localdecomp:end func_L39_005E89A0 */
