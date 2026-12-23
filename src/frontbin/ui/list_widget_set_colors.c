#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BA4F8(void *, s32);
extern void func_003BA4E0(void *, s32, f32, f32, f32);
extern void func_003BA358();
/* --- end of declarations from other files --- */

/* declarations of 3B9BD0.c's earlier functions */
extern void func_003BA340();
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E7A18(s32, s32);
extern s32 func_003B9E50(void *p, s32 x, s32 y);
extern s32 func_003B9E70(s32 a0, s32 a1);

/* localdecomp:start func_003BA340 */
/* Sets the list's four cell colors, one per cell state 0 to 3. */
void func_003BA340(void *list, s32 color0, s32 color1, s32 color2, s32 color3) {
    *(s32 *)((u8 *)list + 0x8c) = color0;
    *(s32 *)((u8 *)list + 0x90) = color1;
    *(s32 *)((u8 *)list + 0x94) = color2;
    *(s32 *)((u8 *)list + 0x98) = color3;
}
/* localdecomp:end func_003BA340 */

/* localdecomp:start func_003BA358 */
extern s32 func_003B9E50(void *, s32, s32);
extern s32 func_003E7928(s32, s32, s32);
typedef struct { u8 p[0x10]; s32 n; } S_B4E78;
/* Sets the alignment (probably) of every row's text in the first two columns: mode 1 for column
   0 and mode 2 for column 1. */
void func_003BA358(S_B4E78 *list) {
    s32 i, row_count;
    for (i = 0; ; ) {
        row_count = list->n + 2;
        if (i >= row_count) break;
        func_003E7928(func_003B9E50(list, 0, i), 1, 3);
        func_003E7928(func_003B9E50(list, 1, i), 2, 3);
        i++;
    }
}
/* localdecomp:end func_003BA358 */

LINKER_REMNANT("asm/remnants", func_003BA3E8);

/* localdecomp:start func_003BA3F0 */
extern s32 func_003E7A18(s32 arg0, s32 arg1);
/* Shows or hides the highlight's two end images according to the byte at +0xA8. */
void func_003BA3F0(u8 *list) {
    func_003E7A18(0x4F00B0, list[0xA8]);
    func_003E7A18(0x4F00B1, list[0xA8]);
}
/* localdecomp:end func_003BA3F0 */

/* localdecomp:start func_003BA430 */
extern s32 func_003B9E70(s32, s32);
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E7A18(s32, s32);
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x4C]; f32 x60; u8 p64[0x10]; u8 x74; u8 p75[0x2B]; f32 xA0; f32 xA4; } S_4F;
/* Sizes and shows or hides the row panels: their width is the list width less the margin at
   +0xA0 (never below 0), their height is the value at +0xA4. */
void func_003BA430(S_4F *list) {
    f32 width = list->x60 - list->xA0;
    s32 i;
    if (width < 0.0f) width = 0.0f;
    for (i = 0; i < list->x10 + 2; i++) {
        func_003E81F0(func_003B9E70((s32)list, i), width, list->xA4);
        func_003E7A18(func_003B9E70((s32)list, i), list->x74);
    }
}
/* localdecomp:end func_003BA430 */

/* localdecomp:start func_003BA4E0 */
/* Stores the row panel settings: whether they are shown (+0x74), their vertical offset (+0x70),
   height (+0xA4) and margin (+0xA0). */
void func_003BA4E0(void *list, s32 visible, f32 y_offset, f32 height, f32 margin) {
    __asm__ volatile (
        "sb $5, 0x74($4)\n"
        "swc1 $12, 0x70($4)\n"
        "swc1 $13, 0xa4($4)\n"
        :: "r"(list), "r"(visible)
    );
    *(f32 *)((u8 *)list + 0xa0) = margin;
}
/* localdecomp:end func_003BA4E0 */

/* localdecomp:start func_003BA4F8 */
extern void func_003BA430();
extern void func_003BA6D0(void *);
extern void func_003BA790(void *);
extern void func_003BA920(void *, s32);
extern void func_003BACD8(void *);
extern void func_003BB5D0();
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003E7760(s32, f32);
extern s32 func_003E7A18(s32 arg0, s32 arg1);
extern s32 func_003E81F0(s32, f32, f32);

/* Per-frame update of a list: animates and applies scrolling, refreshes texts, positions and
   panels, handles up and down when no scroll is in progress, and places the list's rectangle and
   highlight. */
void func_003BA4F8(void *list, s32 pressed) {
    func_003BA3F0(list);
    func_003BA608(list);
    func_003BA6D0(list);
    func_003BA790(list);
    func_003BACD8(list);
    func_003BA430(list);
    func_003BB5D0();
    if ((*(s32 *)((u8 *)(list) + 0x1C)) == 0) {
        func_003BA920(list, pressed);
    }
    func_003E73B8(0x4F00A8, (*(f32 *)((u8 *)(list) + 0x7C)), (*(f32 *)((u8 *)(list) + 0x80)));
    func_003E81F0(0x4F00A8, (*(f32 *)((u8 *)(list) + 0x84)), (*(f32 *)((u8 *)(list) + 0x88)));
    func_003E73B8(0x4F00B3, (*(f32 *)((u8 *)(list) + 0x7C)), (*(f32 *)((u8 *)(list) + 0x80)));
    func_003E81F0(0x4F00B3, (*(f32 *)((u8 *)(list) + 0x84)), (*(f32 *)((u8 *)(list) + 0x88)));
    func_003E7A18(0x4F00B3, (*(u8 *)((u8 *)(list) + 0xA9)));
    func_003E7760(0x4F00B0, (*(f32 *)((u8 *)(list) + 0x6C)));
    func_003E7760(0x4F00B1, (*(f32 *)((u8 *)(list) + 0x6C)));
    func_003E81F0(0x4F00AF, (*(f32 *)((u8 *)(list) + 0x60)), (*(f32 *)((u8 *)(list) + 0x64)));
}
/* localdecomp:end func_003BA4F8 */
