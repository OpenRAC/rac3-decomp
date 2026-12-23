#include "common.h"

/* localdecomp:start func_L39_005E8108 */
typedef struct O_005E8108 {
    u8 pad0[0x10];
    s32 visible_rows;
    s32 column_count;
    s32 gui_slot;
    s32 f1C;
    f32 column_x[4];
    u8 pad30[0x20];
    f32 top_y;
    f32 row_height;
    u8 pad58[0x44];
    s32 f9C;
    u8 padA0[0xC];
    f32 text_scale;
} O_005E8108;

extern s32 func_003B9E90(u8 *);
extern void func_L01_00484A80_005E8108(s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern void func_003E8E18_005E8108(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_L01_00498938(s32, s32);
extern s32 func_003B9E50(void *, s32, s32);
extern s32 func_L39_005E7FF8(void *, s32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7AC8(s32, s32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8348(s32, s32);

/* Creates a list widget's GUI elements: the root and highlight containers, one container per
   column, a shadowed text element for each column and visible row plus two spare rows for
   scrolling, and the highlight sprite; then puts the root in the list's GUI slot. */
void func_L39_005E8108(O_005E8108 *list) {
    s32 column;
    s32 row;

    func_003B9E90((u8 *)list);
    func_L01_00484A80_005E8108(0x4F00A8);
    func_L01_00517538(0x4F00A8, 0.5f, 0.5f);
    func_003E8E18_005E8108(0x4F00A8, 1);
    func_L01_00516AA0(0x4F00A8, 0x2000, 1);
    func_L01_00484A80_005E8108(0x4F00AE);
    func_003E8630(0x4F00A8, 0x4F00AE);
    func_L01_00516AA0(0x4F00AE, 0x2000, 1);
    for (column = 0; column < list->column_count; column++) {
        func_L01_00484A80_005E8108(func_L01_00498938((s32)list, column));
        func_003E8630(0x4F00A8, func_L01_00498938((s32)list, column));
        for (row = 0; row < list->visible_rows + 2; row++) {
            func_003E8FE8(func_003B9E50(list, column, row), func_L39_005E7FF8(list, column, row), 0x8066CCFF, list->column_x[column],
                          list->top_y + (f32)row * list->row_height, list->text_scale, list->text_scale);
            func_L01_00516AA0(func_003B9E50(list, column, row), 0x2000, 1);
            func_003E7AC8(func_003B9E50(list, column, row), 1);
            func_003E8630(func_L01_00498938((s32)list, column), func_003B9E50(list, column, row));
        }
    }
    list->f9C = 0;
    func_003E9138(0x4F00AF, 0x706EC8FF, 0, 0.5f, 0.5f, 1.0f, 0.1f);
    func_003E8630(0x4F00AE, 0x4F00AF);
    func_L01_00516AA0(0x4F00AF, 0x2000, 1);
    func_003E8348(list->gui_slot, 0x4F00A8);
}
/* localdecomp:end func_L39_005E8108 */
