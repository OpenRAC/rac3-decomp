#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B9BD0.c's earlier functions */
extern void func_003B9EC8();
extern s32 func_003B9E30(void *p, s32 x, s32 y);
extern s32 func_003B9E50(void *p, s32 x, s32 y);
extern s32 func_003B9E70(s32 a0, s32 a1);
extern s32 func_003B9E80(s32 a0, s32 a1);
extern s32 func_003B9E90(u8 *p);

typedef struct { u8 p0[0x10]; s32 f10; s32 f14; s32 f18; u8 p1C[4]; f32 a20[4]; f32 a30[4]; f32 a40[4]; f32 f50; f32 f54; u8 p58[4]; f32 f5C; f32 f60; u8 p64[8]; f32 f6C; f32 f70; u8 p74[0x28]; u32 f9C; f32 fA0; f32 fA4; u8 pA8[4]; f32 fAC; } S_3B49E8;
extern void func_003E9450();
extern s32 func_003E81F0(s32, f32, f32);
extern void func_003E8E18_003B9EC8(s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8898(s32, f32, f32);
extern s32 func_003E8958(s32, s32);
extern s32 func_003E7AC8(s32, s32);
extern s32 func_003E9138_003B9EC8(s32, u32, f32, f32, f32, f32, s32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E8A08(s32, s32, s32);
extern s32 func_003E7A18(s32, s32);
extern s32 func_003E8348(s32, s32);
/* localdecomp:start func_003B9EC8 */
/* Builds a list's GUI elements (column groups of text rows, row panels, the selection highlight
   with its two end images and a dimming overlay) and attaches them to its GUI slot. */
void func_003B9EC8(S_3B49E8 *list) {
    s32 column, row;
    u32 k;
    f32 panel_width;
    func_003B9E90((u8 *)list);
    func_003E9450(0x4F00A8);
    func_003E81F0(0x4F00A8, 0.5f, 0.5f);
    func_003E8E18_003B9EC8(0x4F00A8, 1);
    func_003E9450(0x4F00AE);
    func_003E8630(0x4F00A8, 0x4F00AE);
    for (column = 0; column < list->f14; column++) {
        func_003E9450(func_003B9E80((s32)list, column));
        func_003E8630(0x4F00A8, func_003B9E80((s32)list, column));
        for (row = 0; row < list->f10 + 2; row++) {
            func_003E8FE8(func_003B9E50(list, column, row), func_003B9E30(list, column, row), 0x8066CCFF, list->a20[column], list->f50 + (f32)row * list->f54, list->fAC, list->fAC);
            func_003E8898(func_003B9E50(list, column, row), list->a40[column], list->a30[column]);
            func_003E8958(func_003B9E50(list, column, row), 1);
            func_003E7AC8(func_003B9E50(list, column, row), 1);
            func_003E8630(func_003B9E80((s32)list, column), func_003B9E50(list, column, row));
        }
    }
    panel_width = list->f60 - list->fA0;
    if (panel_width < 0.0f) panel_width = 0.0f;
    func_003E9450(0x4F00AD);
    func_003E8630(0x4F00A8, 0x4F00AD);
    list->f9C = list->f10 + 3;
    for (k = 0; k < list->f9C; k++) {
        func_003E9138_003B9EC8(func_003B9E70((s32)list, k), 0x331465B7, list->f5C, list->f50 + (f32)(k - 1) * list->f54 + list->f70, panel_width, list->fA4, 0);
        func_003E8630(0x4F00AD, func_003B9E70((s32)list, k));
    }
    func_003E9138_003B9EC8(0x4F00AF, 0x706EC8FF, 0.5f, 0.5f, 1.0f, 0.1f, 0);
    func_003E8630(0x4F00AE, 0x4F00AF);
    func_003E8EF0(0x4F00B0, 0x80, 0x331465B7, 0.5f, 0.5f, 1.0f, 0.6f, list->f6C);
    func_003E8EF0(0x4F00B1, 0x80, 0x331465B7, 0.5f, 0.5f, 1.0f, -0.6f, list->f6C);
    func_003E8A08(0x4F00AE, 0x4F00B0, 0x4F00B1);
    func_003E9138_003B9EC8(0x4F00B3, 0x70000000, 0.5f, 0.5f, 0.25f, 0.25f, 0);
    func_003E7A18(0x4F00B3, 0);
    func_003E8630(0x4F00A8, 0x4F00B3);
    func_003E8348(list->f18, 0x4F00A8);
}
/* localdecomp:end func_003B9EC8 */
