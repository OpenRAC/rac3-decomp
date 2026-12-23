#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B8A38.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B98A0();
extern s32 D_001D8BBC;
extern s32 D_001D8BB8;
extern s32 D_001D8BC4;
extern s32 D_001D8BC8;
extern s32 D_001D8BCC;
extern s8 D_001D8BD0;
extern s32 D_001D8BDC;
extern s32 D_001D8BE0;

extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern void func_003910C0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_003AF408(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 D_001D8BBC;
extern s32 D_001D8BB8;
extern s32 D_001D8BC4;
extern s32 D_001D8BC8;
extern s32 D_001D8BCC;
extern s8 D_001D8BD0;
extern s32 D_001D8BDC;
extern s32 D_001D8BE0;
extern f32 D_001DA074;
extern s32 D_001DA070;
/* localdecomp:start func_003B98A0 */
__asm__(".extern D_001D8BBC, 4");
__asm__(".extern D_001D8BB8, 4");
__asm__(".extern D_001D8BC4, 4");
__asm__(".extern D_001D8BC8, 4");
__asm__(".extern D_001D8BCC, 4");
__asm__(".extern D_001D8BD0, 1");
__asm__(".extern D_001D8BDC, 4");
__asm__(".extern D_001D8BE0, 4");
extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern void func_003910C0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_003AF408(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 D_001D8BBC;
extern s32 D_001D8BB8;
extern s32 D_001D8BC4;
extern s32 D_001D8BC8;
extern s32 D_001D8BCC;
extern s8 D_001D8BD0;
extern s32 D_001D8BDC;
extern s32 D_001D8BE0;
extern f32 D_001DA074;
extern s32 D_001DA070;
/* Draws the open popup: its box, body text and button labels, using default texts for the ones
   not given. */
void func_003B98A0(void) {
    s16 box[16];
    s32 alpha;
    if (D_001D8BBC == 1) return;
    func_0038E150(1);
    switch (D_001D8BB8) {
    case 0: {
        char *left_label, *right_label, *body;
        { f32 z0 = 0.0f, z1 = 0.0f; alpha = (s32)(D_001DA074 * 100.0f + 0.5f + (D_001DA070 == 1 ? z0 : z1)); }
        func_003910C0(box, 0xF0, 0x1E0, D_001D8BDC, D_001D8BE0, 0x100, alpha, 0x10, 3);
        if ((left_label = (char *)D_001D8BC4) == 0) left_label = (char *)func_00381FF0(0x8E2);
        if ((right_label = (char *)D_001D8BC8) == 0) right_label = (char *)func_00381FF0(0x8DF);
        if ((body = (char *)D_001D8BCC) == 0) body = (char *)func_00381FF0(0x17C);
        func_003AF408(box, 0x8066CCFF, body, 1, 1, -1, 0, left_label, right_label, *(u8 *)&D_001D8BD0);
        break;
    }
    case 1: {
        char *left_label, *body;
        { f32 z0 = 0.0f, z1 = 0.0f; alpha = (s32)(D_001DA074 * 100.0f + 0.5f + (D_001DA070 == 1 ? z0 : z1)); }
        func_003910C0(box, 0xF0, 0x1E0, D_001D8BDC, D_001D8BE0, 0x100, alpha, 0x10, 3);
        if ((left_label = (char *)D_001D8BC4) == 0) left_label = (char *)func_00381FF0(0x8E2);
        if ((body = (char *)D_001D8BCC) == 0) body = (char *)func_00381FF0(0x17C);
        func_003AF408(box, 0x8066CCFF, body, 1, 1, -1, 0, left_label, 0, *(u8 *)&D_001D8BD0);
        break;
    }
    }
}
/* localdecomp:end func_003B98A0 */
