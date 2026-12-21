#include "common.h"

/* declared by functions of L39_0068A8F8.c, which this file was cut from */
s32 func_L39_0068B3C0();

/* localdecomp:start func_L39_0068B058 */
/*
 * Per-frame update of a menu screen. While the screens' fade-in condition holds (D_L39_00241128
 * is 12 and D_L39_00242910 is -2) it fades the two backdrop strips toward their colour
 * (D_001DC328_sda) or away from it, depending on the flag D_001DC324_sda. Then it runs every
 * widget's update method (+0x18).
 */
typedef struct S_0068B058_C S_0068B058_C;
typedef struct {
    char _p0[0x18];
    void (*f18)(S_0068B058_C *);
} S_0068B058_V;
struct S_0068B058_C {
    char _p0[0x60];
    S_0068B058_V *f60;
};
typedef struct {
    char _p0[0x10C];
    s32 widget_count;
    S_0068B058_C *widgets[1];
} S_0068B058_A;

__asm__(".extern D_001DC320_sda, 4");
__asm__(".extern D_001DC324_sda, 1");
__asm__(".extern D_001DC328_sda, 4");
extern s32 D_L39_00241128;
extern s32 D_L39_00242910;
extern s32 D_L39_003D2880[];
extern f32 D_001DC320_sda;
extern u8 D_001DC324_sda;
extern s32 D_001DC328_sda;
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_005170B8(s32, s32);

void func_L39_0068B058(S_0068B058_A *menu) {
    s32 colour;
    s32 *ids;
    s32 i;

    if (D_L39_00241128 == 12 && D_L39_00242910 == -2) {
        if (D_001DC324_sda) {
            func_003C4138(&D_001DC320_sda, 0.0f, 0.077922083f);
        } else {
            func_003C4138(&D_001DC320_sda, 1.0f, 0.077922083f);
        }
        colour = func_0038DBD8(D_001DC328_sda & 0xFFFFFF, D_001DC328_sda, D_001DC320_sda);
        ids = D_L39_003D2880;
        func_L01_005170B8(ids[4], colour);
        func_L01_005170B8(ids[5], colour);
    }
    for (i = 0; i < menu->widget_count; i++) {
        menu->widgets[i]->f60->f18(menu->widgets[i]);
    }
}
/* localdecomp:end func_L39_0068B058 */
