#include "common.h"

/* localdecomp:start func_L39_006015C0 */
typedef struct { f32 x, y; } V2_006015C0;
typedef struct { V2_006015C0 *f0; V2_006015C0 *f4; u8 p8[4]; s32 *fC; f32 *f10; u8 p14[0x18]; f32 *f2C; u8 p30[4]; s32 f34; u8 p38[2]; u8 f3A; } O_006015C0;
extern void func_003AA320(s32, s32, f32, f32, f32, f32, f32);
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern f32 D_001D9AF8_sda;
__asm__(".extern D_001D9AF8_sda, 4");
extern f32 D_001D9AFC_sda;
__asm__(".extern D_001D9AFC_sda, 4");
extern f32 D_001D9B00_sda;
__asm__(".extern D_001D9B00_sda, 4");
extern f32 D_001D9B04_sda;
__asm__(".extern D_001D9B04_sda, 4");
extern f32 D_L39_0024CBD8;
__asm__(".extern D_L39_0024CBD8, 16");
extern s32 D_L39_0024CBD0_006015C0;
__asm__(".extern D_L39_0024CBD0_006015C0, 16");

/* Draws a model widget from its position, size, color and animation blocks, unless it is hidden
   or has no model. A widget flagged at +0x3A is offset for split screen. */
void func_L39_006015C0(O_006015C0 *widget) {
    f32 zero = 0.0f;

    if (*widget->f10 != zero && widget->f34 != 0) {
        f32 y = zero;
        f32 x = y;
        f32 z0, z1;
        if (widget->f3A) {
            if (*D_L39_00241120 >= 2) {
                if (*D_L39_00241120 >= 3) {
                    x = D_001D9B00_sda;
                    y = D_001D9B04_sda;
                } else {
                    x = D_001D9AF8_sda;
                    y = D_001D9AFC_sda;
                }
            }
        }
        z0 = 0.0f;
        z1 = 0.0f;
        {
            V2_006015C0 *size = widget->f4;
            V2_006015C0 *position = widget->f0;
            f32 px = position->x + x;
            f32 py = position->y + y;
            s32 color = *widget->fC;
            f32 height = size->y * D_L39_0024CBD8 + (D_L39_0024CBD0_006015C0 == 1 ? z0 : z1);
            func_003AA320(widget->f34, color, px, py, size->x, height, *widget->f2C);
        }
    }
}
/* localdecomp:end func_L39_006015C0 */
