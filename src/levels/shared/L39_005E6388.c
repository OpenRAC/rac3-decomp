#include "common.h"

/* localdecomp:start func_L39_005E6388 */
typedef struct Ent_005E6388 {
    s32 id;
    u8 pad4[0x2C];
} Ent_005E6388;

extern Ent_005E6388 D_L39_0049A318[];
extern s32 D_L39_00243B74[2];
extern f32 D_L39_00245C38;
extern s32 D_001D8470_sda __attribute__((section(".sdata")));
__asm__(".extern D_001D8470_sda, 4");
extern s32 D_001D8448_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8448_sda, 8");

extern s32 func_L01_00517688(void);
extern void func_L39_005E3A10(s32);
extern void func_L39_0061C0E0(s32, s32);
extern void func_L01_0047E4B0_005E6388(void);
extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern s32 func_0038E548(f32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L39_005E7598(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00491AF0(void *);
extern s32 func_003E8348(s32, s32);
extern void func_L39_005E6D80(void);
extern void func_L39_005E7248(void);
extern void func_L01_00516D60(s32, s32);
extern s32 func_003E87B8(s32, s32, s32);
extern s32 func_003B9BD0(s32);
extern void func_L01_004986A8(void *, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* Start callback of a multiplayer menu (probably the in-game pause menu): clears its state,
   builds the titled frame with the title scale and angle fitted to the text width, creates the
   menu's elements and fills its option list with the last selected row. */
void func_L39_005E6388(void) {
    s32 list;
    s32 j;
    s32 *slot;
    f32 title_fit;
    f32 angle;
    f32 min_width = 0.0f;
    f32 max_width = 0.49f;
    f32 min_angle = 6.0f;
    f32 max_angle = 11.0f;
    Ent_005E6388 *element;

    func_L39_005E3A10(func_L01_00517688());
    func_L39_0061C0E0(func_L01_00517688(), 1);
    D_001D8470_sda = 0;
    for (j = 3, slot = D_L39_00243B74; j >= 0; j--) {
        *slot-- = -1;
    }
    func_L01_0047E4B0_005E6388();
    func_0038E150(0);
    title_fit = (f32)func_0038E548(1.2f, func_00381FF0(0x107), -1) / D_L39_00245C38;
    if (max_width < title_fit) {
        title_fit = max_width;
    }
    title_fit = (title_fit - min_width) / (max_width - min_width);
    angle = func_003C4088(min_angle, max_angle, title_fit);
    if (max_angle < angle) {
        angle = max_angle;
    } else if (angle < min_angle) {
        angle = min_angle;
    }
    func_L39_005E7598(0x10, angle, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                      func_00381FF0(0x107), 0xD0006, 0x124, 0xD0007, 0xCD5);
    element = D_L39_0049A318;
    func_L01_00491AF0(element);
    func_003E8348(0x11, 0x1C0000);
    for (; element->id != 0; element++) {
        func_L01_00516AA0(element->id, 0x2000, 1);
    }
    func_L39_005E6D80();
    func_L39_005E7248();
    func_L01_00516D60(0x1C0003, 0);
    func_003E87B8(0x1C0003, 1, 8);
    list = func_003B9BD0(func_L01_00517688());
    func_L01_004986A8((void *)list, D_001D8448_sda[func_L01_00517688()]);
}
/* localdecomp:end func_L39_005E6388 */
