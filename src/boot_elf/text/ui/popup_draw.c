#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B9C58();
/* --- end of declarations from other files --- */

extern void func_0038E530(s32);
extern s32 func_003823D0(s32);
extern void func_003914A0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_003AF7C0(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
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
/* localdecomp:start func_003B9C58 */
__asm__(".extern D_001D8BBC, 4");
__asm__(".extern D_001D8BB8, 4");
__asm__(".extern D_001D8BC4, 4");
__asm__(".extern D_001D8BC8, 4");
__asm__(".extern D_001D8BCC, 4");
__asm__(".extern D_001D8BD0, 1");
__asm__(".extern D_001D8BDC, 4");
__asm__(".extern D_001D8BE0, 4");
extern void func_0038E530(s32);
extern s32 func_003823D0(s32);
extern void func_003914A0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_003AF7C0(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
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
/* Draws the open prompt: a box with the body text and, for style 0, confirm and cancel labels
   (style 1: confirm only). Missing strings fall back to default string ids. */
void func_003B9C58(void) {
    s16 box[16];
    s32 box_value;
    if (D_001D8BBC == 1) return;
    func_0038E530(1);
    switch (D_001D8BB8) {
    case 0: {
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; box_value = (s32)(D_001DA074 * 100.0f + 0.5f + (D_001DA070 == 1 ? z0 : z1)); }
        func_003914A0(box, 0xF0, 0x1E0, D_001D8BDC, D_001D8BE0, 0x100, box_value, 0x10, 3);
        if ((a = (char *)D_001D8BC4) == 0) a = (char *)func_003823D0(0x8E2);
        if ((b = (char *)D_001D8BC8) == 0) b = (char *)func_003823D0(0x8DF);
        if ((c = (char *)D_001D8BCC) == 0) c = (char *)func_003823D0(0x17C);
        func_003AF7C0(box, 0x8066CCFF, c, 1, 1, -1, 0, a, b, *(u8 *)&D_001D8BD0);
        break;
    }
    case 1: {
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; box_value = (s32)(D_001DA074 * 100.0f + 0.5f + (D_001DA070 == 1 ? z0 : z1)); }
        func_003914A0(box, 0xF0, 0x1E0, D_001D8BDC, D_001D8BE0, 0x100, box_value, 0x10, 3);
        if ((a = (char *)D_001D8BC4) == 0) a = (char *)func_003823D0(0x8E2);
        if ((c = (char *)D_001D8BCC) == 0) c = (char *)func_003823D0(0x17C);
        func_003AF7C0(box, 0x8066CCFF, c, 1, 1, -1, 0, a, 0, *(u8 *)&D_001D8BD0);
        break;
    }
    }
}
/* localdecomp:end func_003B9C58 */
