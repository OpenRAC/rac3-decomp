#include "common.h"

/* declared by functions of L39_00689610.c, which this file was cut from */
extern s32 D_L39_003D2880[];
extern u8 D_001DC30A_sda;

/* localdecomp:start func_L39_00689BD8 */
/*
 * mp_menu_set_title: Sets a screen's title text (a1) in the title bar of the shared frame. The
 * text is drawn at scale 1.2; if it is wider than the bar (D_001DC368_sda) it is shrunk to fit.
 * The four title bar pieces are then stretched to a width between the minimum and maximum
 * (D_001DC364_sda and D_001DC36C_sda) in proportion to the text's width. a0 is not used.
 */
extern s32 D_L39_003D2880[];
extern u8 D_L39_0024D7F0[8];
extern f32 D_001DC360_sda;
extern f32 D_001DC364_sda;
extern f32 D_001DC368_sda;
extern f32 D_001DC36C_sda;
__asm__(".extern D_001DC30A_sda, 1");
__asm__(".extern D_001DC360_sda, 4");
__asm__(".extern D_001DC364_sda, 4");
__asm__(".extern D_001DC368_sda, 4");
__asm__(".extern D_001DC36C_sda, 4");
extern s32 func_001206F4(void *, s32);
extern void func_L01_00516FD8();
extern s32 func_L01_00517538(s32, f32, f32);
extern void func_L39_00611628(s32, s32 *);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L01_005169C8(s32, f32);
void func_L39_00689BD8(s32 unused, s32 title) {
    f32 rect[4];
    f32 text_width;
    f32 bar_width;
    if (D_001DC30A_sda) {
        func_001206F4(D_L39_0024D7F0, title);
        func_L01_00516FD8(D_L39_003D2880[0x30 / 4], D_L39_0024D7F0);
        func_L01_00517538(D_L39_003D2880[0x30 / 4], 1.2f, 1.2f);
        func_L39_00611628(D_L39_003D2880[0x30 / 4], (s32 *)rect);
        text_width = rect[2] - rect[0];
        if (D_001DC368_sda < text_width) {
            f32 scale = D_001DC368_sda * 1.2f / text_width;
            func_L01_00517538(D_L39_003D2880[0x30 / 4], scale, scale);
            text_width = D_001DC368_sda;
        }
        bar_width = func_003C4088(D_001DC364_sda, D_001DC36C_sda,
                          (text_width - D_001DC360_sda) / (D_001DC368_sda - D_001DC360_sda));
        if (D_001DC36C_sda < bar_width) {
            bar_width = D_001DC36C_sda;
        } else if (bar_width < D_001DC364_sda) {
            bar_width = D_001DC364_sda;
        }
        func_L01_005169C8(D_L39_003D2880[0x18 / 4], bar_width);
        func_L01_005169C8(D_L39_003D2880[0x1C / 4], bar_width);
        func_L01_005169C8(D_L39_003D2880[0x20 / 4], bar_width);
        func_L01_005169C8(D_L39_003D2880[0x24 / 4], bar_width);
    }
}
/* localdecomp:end func_L39_00689BD8 */
