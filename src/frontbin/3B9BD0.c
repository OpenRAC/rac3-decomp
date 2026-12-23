#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 *func_003B9BD0(s32);
extern s32 func_003B9C58(s32 *);
extern s32 func_003B9C68();
extern s32 func_003B9E30(void *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B9BD0 */
typedef struct { u8 b[0xB4]; } E_3B46F0;
extern E_3B46F0 D_00280CF0[];
extern s32 D_001DA1A8;
extern void *func_003B9A90(E_3B46F0 *);
/* Returns one of the four list widgets, constructing all four on first use. */
s32 *func_003B9BD0(s32 index) {
    s32 i;
    E_3B46F0 *p;
    if (D_001DA1A8 == 0) {
        p = D_00280CF0;
        i = 3;
        do { func_003B9A90(p); i--; p++; } while (i != -1);
        D_001DA1A8 = 1;
    }
    return (s32 *)&D_00280CF0[index];
}
/* localdecomp:end func_003B9BD0 */

/* localdecomp:start func_003B9C58 */
/* Returns the sum of the words at +4 and +8, on a list widget the selected row (first visible
   row plus cursor). */
s32 func_003B9C58(s32 *list) {
    return list[1] + list[2];
}
/* localdecomp:end func_003B9C58 */

/* localdecomp:start func_003B9C68 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } S_3B4788;
typedef struct { u8 f0; u8 p1[3]; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; f32 a20[4]; f32 a30[4]; f32 a40[4]; f32 f50; f32 f54; s32 f58; u8 p5C[0x4C]; u8 fA8; u8 fA9; u8 pAA[2]; f32 fAC; s32 fB0; } O_3B4788;
extern void func_003B9EC8();
extern void func_0038CB78();
extern void func_003BA340();
/* Sets up a list from a descriptor (rows, visible rows, columns, positions, cell buffer), builds
   its GUI elements and default colors, and clears every cell's state. Returns 0 if the cells do
   not fit in the buffer, in which case the elements are not built. */
s32 func_003B9C68(O_3B4788 *list, S_3B4788 *desc) {
    s32 cells_size;
    s32 ok = 1;
    s32 i, j, k;
    list->fA8 = 0;
    list->fA9 = 0;
    { s32 t = desc->fC * 0x44; cells_size = desc->f14 * t; }
    if (cells_size >= desc->f0) {
        ok = 0;
    } else {
        list->f4 = 0;
        list->f8 = 0;
        list->fC = desc->fC;
        list->f10 = desc->f10;
        list->f14 = desc->f14;
        list->f18 = desc->f8;
        list->f1C = 0;
        for (k = 0; k < 4; k++) {
            list->a20[k] = desc->a24[k];
            list->a30[k] = desc->a44[k];
            list->a40[k] = desc->a34[k];
        }
        list->f50 = desc->f1C;
        list->f54 = desc->f20;
        list->fAC = desc->f18;
        list->fB0 = desc->f4;
        func_003B9EC8(list);
        list->f0 = 1;
    }
    func_0038CB78(list->fB0, 0, cells_size);
    for (i = 0; i < list->f14; i++) {
        for (j = 0; j < list->fC; j++) {
            *(s32 *)((u8 *)func_003B9E30(list, i, j) + 0x40) = 0;
        }
    }
    func_003BA340(list, 0x8066CCFF, 0x80808080, 0x666690CC, 0x80FFFFFF);
    list->f58 = 0;
    return ok;
}
/* localdecomp:end func_003B9C68 */

/* localdecomp:start func_003B9E30 */
/* Returns the address of the cell at (column x, row y). Cells are 0x44 bytes each, stored row by
   row from the list's cell buffer. */
s32 func_003B9E30(void *list, s32 column, s32 row) {
    return *(s32 *)((u8 *)list + 0xB0) + (*(s32 *)((u8 *)list + 0x14) * row + column) * 0x44;
}
/* localdecomp:end func_003B9E30 */

/* localdecomp:start func_003B9E50 */
/* Returns the GUI element id of the text in column x, visible row y. */
s32 func_003B9E50(void *list, s32 column, s32 row) {
    row += 0x4F0000;
    return column * (*(s32 *)((u8 *)list + 0x14) * *(s32 *)((u8 *)list + 0x10)) + row;
}
/* localdecomp:end func_003B9E50 */

/* localdecomp:start func_003B9E70 */
/* Returns the GUI element id of the panel behind a visible row. */
s32 func_003B9E70(s32 list, s32 row) {
    return row + 0x4F0048;
}
/* localdecomp:end func_003B9E70 */

/* localdecomp:start func_003B9E80 */
/* Returns the GUI element id of the group that holds a column. */
s32 func_003B9E80(s32 list, s32 column) {
    return column + 0x4F00A9;
}
/* localdecomp:end func_003B9E80 */

/* localdecomp:start func_003B9E90 */
extern s32 func_003E85A8();
 
/* If the list is active, marks it inactive and releases its GUI slot. Returns 1 if it did. */
s32 func_003B9E90(u8 *list) {
    s32 released = 0;
    if (list[0] != 0) {
        list[0] = 0;
        func_003E85A8(*(s32 *)(list + 0x18));
        released = 1;
    }
    return released;
}
/* localdecomp:end func_003B9E90 */
