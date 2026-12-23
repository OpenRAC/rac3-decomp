#include "common.h"

/* localdecomp:start func_L39_00605878 */
typedef struct {
    u32 rgb : 24;
    u32 alpha : 8;
} C_00605878;

typedef struct {
    u8 pad0[0x5C8];
    u32 col0;
    u8 pad5CC[0x2C];
    u32 col1;
    u8 pad5FC[0x68];
    u8 elem[8][0x30];
} S_00605878;

extern s32 *D_L39_00241120;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003AAED0(void *, f32, f32, f32, f32);
extern void func_003AAFF8(void *, f32, f32, f32, f32);
extern s32 func_L39_006010E0(void *);

extern f32 D_001D9F60_sda;
__asm__(".extern D_001D9F60_sda, 4");
extern s32 D_001D9F64_sda;
__asm__(".extern D_001D9F64_sda, 4");
extern s32 D_001D9F68_sda;
__asm__(".extern D_001D9F68_sda, 4");
extern f32 D_001D9F6C_sda;
__asm__(".extern D_001D9F6C_sda, 4");
extern f32 D_001D9F70_sda;
__asm__(".extern D_001D9F70_sda, 4");
extern f32 D_001D9F74_sda;
__asm__(".extern D_001D9F74_sda, 4");
extern s32 D_001D9F78_sda;
__asm__(".extern D_001D9F78_sda, 4");
extern s32 D_001D9F7C_sda;
__asm__(".extern D_001D9F7C_sda, 4");
extern s32 D_001D9F80_sda;
__asm__(".extern D_001D9F80_sda, 4");
extern s32 D_001D9F84_sda;
__asm__(".extern D_001D9F84_sda, 4");
extern f32 D_001D9F88_sda;
__asm__(".extern D_001D9F88_sda, 4");
extern f32 D_001D9F8C_sda;
__asm__(".extern D_001D9F8C_sda, 4");
extern f32 D_001D9F90_sda;
__asm__(".extern D_001D9F90_sda, 4");
extern s32 D_001D9F94_sda;
__asm__(".extern D_001D9F94_sda, 4");
extern s32 D_001D9F98_sda;
__asm__(".extern D_001D9F98_sda, 4");
extern s32 D_001D9F9C_sda;
__asm__(".extern D_001D9F9C_sda, 4");

/* Positions, sizes and colors the eight ring sprites of the radial menu, with a smaller layout
   when three or more players share the screen. */
void func_L39_00605878(S_00605878 *menu) {
    s32 i;
    s32 a;
    s32 b;
    s32 h;
    s32 d;
    f32 e;
    f32 f;
    f32 g;
    f32 angle;
    f32 x;
    f32 y;

    for (i = 0; i < 8; i++) {
        a = D_001D9F80_sda;
        if (*D_L39_00241120 >= 3) {
            D_001D9F60_sda = 18.0f;
            a = D_001D9F64_sda;
            b = D_001D9F68_sda;
            e = D_001D9F6C_sda;
            f = D_001D9F70_sda;
            g = D_001D9F74_sda;
            h = D_001D9F78_sda;
            d = D_001D9F7C_sda;
        } else {
            b = D_001D9F84_sda;
            e = D_001D9F88_sda;
            f = D_001D9F8C_sda;
            g = D_001D9F90_sda;
            h = D_001D9F94_sda;
            d = D_001D9F98_sda;
        }
        angle = func_0038DAB8((f32)i * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(h + a + (s32)(e * func_0038D098(angle) * f));
        y = (f32)(d + b + (s32)(e * func_0038D0B0(angle) * g));
        func_003AAED0(&menu->elem[i], x, y, 0.0f, 0.0f);
        func_003AAFF8(&menu->elem[i], D_001D9F60_sda, D_001D9F60_sda, 0.0f, 0.0f);
        ((C_00605878 *)func_L39_006010E0(&menu->elem[i]))->rgb = D_001D9F9C_sda;
    }
    ((C_00605878 *)func_L39_006010E0(&menu->col0))->rgb = 0x6EC8FF;
    ((C_00605878 *)func_L39_006010E0(&menu->col1))->rgb = 0x6EC8FF;
}
/* localdecomp:end func_L39_00605878 */

/* localdecomp:start func_L39_00605AA8 */
/* from the frontend's func_003AEB48 (first half) */
extern s32 *D_L39_00241120;
extern void func_003AAF00(void *, s32);
extern void func_003AD590(void *, s32);
extern void func_003AD500(void *);
extern void func_003AAED0(void *, f32, f32, f32, f32);
extern void func_003AAFF8(void *, f32, f32, f32, f32);

/* Stores arg1 as the menu's state and, if an entry was selected, clears it, plays the six tweens
   backwards and repositions the side widgets for the number of players. */
void func_L39_00605AA8(u8 *menu, s32 state) {
    u8 *fx_f;
    u8 *fx_e;
    u8 *fx_d;
    u8 *fx_c;
    u8 *fx_a;
    u8 *fx_b;

    *(s32 *)(menu + 0xB38) = state;
    if (*(s32 *)(menu + 0xB3C) != 0) {
        *(s32 *)(menu + 0xB3C) = 0;
        func_003AAF00(menu + 0x628, 0);
        fx_a = menu + 0x7E8;
        func_003AD590(fx_a, 1);
        fx_b = menu + 0x870;
        func_003AD590(fx_b, 1);
        fx_c = menu + 0x8F8;
        func_003AD590(fx_c, 1);
        fx_d = menu + 0x980;
        func_003AD590(fx_d, 1);
        fx_e = menu + 0xA08;
        func_003AD590(fx_e, 1);
        fx_f = menu + 0xA90;
        func_003AD590(fx_f, 1);
        func_003AD500(fx_a);
        func_003AD500(fx_b);
        func_003AD500(fx_c);
        func_003AD500(fx_d);
        func_003AD500(fx_e);
        func_003AD500(fx_f);
        if (*D_L39_00241120 >= 3) {
            func_003AAED0(menu + 0x550, 89.0f, 245.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x58C, 89.0f, 245.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x5C8, 24.0f, 161.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x5F8, 23.0f, 161.0f, 0.0f, 0.0f);
            func_003AAFF8(menu + 0x5C8, 20.0f, 20.0f, 0.0f, 0.0f);
            func_003AAFF8(menu + 0x5F8, 20.0f, 20.0f, 0.0f, 0.0f);
        } else if (*D_L39_00241120 >= 2) {
            func_003AAED0(menu + 0x550, 78.0f, 256.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x58C, 78.0f, 256.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x5C8, 59.0f, 151.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x5F8, 59.0f, 151.0f, 0.0f, 0.0f);
            func_003AAFF8(menu + 0x5C8, 24.0f, 24.0f, 0.0f, 0.0f);
            func_003AAFF8(menu + 0x5F8, 24.0f, 24.0f, 0.0f, 0.0f);
        } else {
            func_003AAED0(menu + 0x550, 52.0f, 281.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x58C, 52.0f, 281.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x5C8, 24.0f, 278.0f, 0.0f, 0.0f);
            func_003AAED0(menu + 0x5F8, 23.0f, 277.0f, 0.0f, 0.0f);
            func_003AAFF8(menu + 0x5C8, 32.0f, 32.0f, 0.0f, 0.0f);
            func_003AAFF8(menu + 0x5F8, 32.0f, 32.0f, 0.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_L39_00605AA8 */
