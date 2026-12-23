#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void *func_003B46B0(s32);
extern void *func_003B46B0();
extern void func_003B55D8();
/* --- end of declarations from other files --- */


extern s32 D_001D89BC;
extern s32 D_001D89E4;
extern u8 D_0037F880[];
extern f32 D_001D9698_003B55D8;
extern void func_003B5EF0();
extern void func_0038E530(s32);
extern s32 func_003823D0();
extern s32 func_0038E928(f32, s32, s32);
extern f32 func_003C4440(f32, f32, f32);
extern void func_003B9650(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E85A8(s32, f32, f32);
extern void func_003B5C10();
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7CE0(s32, s32, s32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E8700(s32, s32);
extern s32 func_003E7DD0(s32, s32);
extern s32 func_003E8AC8(s32, s32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E8B70(s32, s32, s32);
extern void func_003B6128();
/* localdecomp:start func_003B55D8 */
/* the copy of func_003B5220 */
__asm__(".extern D_001D89BC, 4");
__asm__(".extern D_001D89E4, 4");
extern void func_003B63D0(void);
/* Enter callback of the options screen: resets the selection and popup state, sets up the
   preview player, builds the frame and layout, shrinks the title if text 0x107 is too wide, then
   fills the option list. */
void func_003B55D8(void) {
    s32 title_shrunk = 0;
    f32 max_width = 0.49f;
    f32 scale = 0.0f;
    f32 base = 0.0f;
    f32 min_frame_width = 6.0f;
    f32 max_frame_width = 11.0f;
    f32 title_width, frame_width;
    D_001D89BC = -1;
    D_001D89E4 = 0;
    func_003B5EF0();
    func_0038E530(0);
    title_width = (f32)func_0038E928(1.2f, func_003823D0(0x107), -1) / D_001D9698_003B55D8;
    if (max_width < title_width) {
        title_shrunk = 1;
        scale = 0.588000059f / title_width;
        title_width = max_width;
    }
    frame_width = func_003C4440(min_frame_width, max_frame_width, (title_width - base) / max_width);
    if (max_frame_width < frame_width) frame_width = max_frame_width;
    else if (frame_width < min_frame_width) frame_width = min_frame_width;
    func_003B9650(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, frame_width, 0xD0008, func_003823D0(0x107), 0xD0006, 0xFF, 0xD0007, 0xCD5);
    if (title_shrunk) func_003E85A8(0xD0005, scale, scale);
    func_003B5C10(D_0037F880);
    func_003E93A0(0x1C0004, func_003823D0(0x1EBD), 0x8066CCFF, 0.5f, 0.932f, 0.9f, 0.9f);
    func_003E7CE0(0x1C0004, 3, 3);
    func_003E7BF0(0x1C0004, 0x2040, 1);
    func_003E89E8(0x1C0000, 0x1C0004);
    func_003E8700(0x11, 0x1C0000);
    func_003E7DD0(0x1C0003, 0);
    func_003E8AC8(0x1C0003, func_003B46B0(0));
    func_003E8200(0x1C0003, 5);
    func_003E8B70(0x1C0003, 1, 8);
    func_003B6128();
    func_003B63D0();
}
/* localdecomp:end func_003B55D8 */
