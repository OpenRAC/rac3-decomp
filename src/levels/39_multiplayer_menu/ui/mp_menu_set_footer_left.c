#include "common.h"

/* declared by functions of L39_00688400.c, which this file was cut from */
extern s32 D_L39_003D2880[];
extern void func_L01_00516AA0();
extern u8 D_001DC30A_sda;
extern void func_L01_00516470(int);
void func_L01_00516AA0(s32);

/* localdecomp:start func_L39_00689D28 */
/*
 * mp_menu_set_footer_left: Sets the left footer text of the shared frame (at most 31
 * characters) and places it near the bottom (y 0.93); it is clipped to 0.24 width. a0 is not
 * used.
 */
extern s32 D_L39_003D2880[];
extern u8 D_L39_0024D830[8];
extern f32 D_001DC330_sda;
__asm__(".extern D_001DC330_sda, 4");
__asm__(".extern D_001DC30A_sda, 1");
extern void func_00120D28();
extern void func_L01_00516FD8();
extern void func_L01_00518010();
extern void func_003E8898(s32, f32, f32);
void func_L39_00689D28(s32 unused, s32 text) {
    if (D_001DC30A_sda) {
        func_00120D28(D_L39_0024D830, text, 0x1F);
        D_L39_0024D830[0x1F] = 0;
        func_L01_00516FD8(D_L39_003D2880[0x34 / 4], D_L39_0024D830);
        ((void (*)(s32, f32, f32))func_L01_00516470)(D_L39_003D2880[0x34 / 4], D_001DC330_sda, 0.93f);
        func_L01_00518010(D_L39_003D2880[0x34 / 4], 1);
        func_003E8898(D_L39_003D2880[0x34 / 4], 0.24f, 0.0f);
    }
}
/* localdecomp:end func_L39_00689D28 */

/* localdecomp:start func_L39_00689DB8 */
/*
 * mp_menu_set_footer_right: Sets the right footer text of the shared frame (at most 31
 * characters), shows it near the bottom (y 0.93) and clips it to 0.24 width. a0 is not used.
 */
extern s32 D_L39_003D2880[];
extern u8 D_L39_0024D850[8];
extern f32 D_001DC32C_sda;
extern void func_00120D28();
extern void func_L01_00516FD8();
extern void func_L01_00518010();
extern void func_003E8898(s32, f32, f32);
__asm__(".extern D_001DC32C_sda, 4");
__asm__(".extern D_001DC30A_sda, 1");
void func_L39_00689DB8(s32 unused, s32 text) {
    if (D_001DC30A_sda) {
        func_00120D28(D_L39_0024D850, text, 0x1F);
        D_L39_0024D850[0x1F] = 0;
        func_L01_00516FD8(D_L39_003D2880[0x38 / 4], D_L39_0024D850);
        ((void (*)(s32, s32, s32))func_L01_00516AA0)(D_L39_003D2880[0x38 / 4], 1, 1);
        ((void (*)(s32, f32, f32))func_L01_00516470)(D_L39_003D2880[0x38 / 4], D_001DC32C_sda, 0.93f);
        func_L01_00518010(D_L39_003D2880[0x38 / 4], 1);
        func_003E8898(D_L39_003D2880[0x38 / 4], 0.24f, 0.0f);
    }
}
/* localdecomp:end func_L39_00689DB8 */

/* localdecomp:start func_L39_00689E58 */
/*
 * mp_menu_footer_centre_set: Sets the centre footer text of the shared frame (at most 63
 * characters) with colour a2, shows it and clips it to 0.37 width. a0 is not used.
 */
extern s32 D_L39_003D2880[];
extern u8 D_L39_0024D870[8];
extern void func_00120D28();
extern void func_L01_00516FD8();
extern void func_L01_00518010();
extern void func_L01_005170B8(s32, s32);
extern void func_003E8898(s32, f32, f32);
__asm__(".extern D_001DC30A_sda, 1");
void func_L39_00689E58(s32 unused, s32 text, s32 colour) {
    if (D_001DC30A_sda) {
        func_00120D28(D_L39_0024D870, text, 0x3F);
        D_L39_0024D870[0x3F] = 0;
        ((void (*)(s32, s32, s32))func_L01_00516AA0)(D_L39_003D2880[0x3C / 4], 1, 1);
        func_L01_00516FD8(D_L39_003D2880[0x3C / 4], D_L39_0024D870);
        func_L01_005170B8(D_L39_003D2880[0x3C / 4], colour);
        func_L01_00518010(D_L39_003D2880[0x3C / 4], 1);
        func_003E8898(D_L39_003D2880[0x3C / 4], 0.37f, 0.0f);
    }
}
/* localdecomp:end func_L39_00689E58 */
