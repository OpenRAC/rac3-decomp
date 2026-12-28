#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_radial_menu_draw.h"

/* localdecomp:start func_L39_006070C0 */
__asm__(".extern D_001D9FC4_sda, 4");
__asm__(".extern D_001D9FC8_sda, 4");
__asm__(".extern D_001D9FCC_sda, 4");
__asm__(".extern D_001D9FD0_sda, 4");
__asm__(".extern D_001D9FD4_sda, 4");
__asm__(".extern D_001D9FD8_sda, 4");
extern f32 D_001D9FC4_sda;
extern f32 D_001D9FC8_sda;
extern f32 D_001D9FCC_sda;
extern f32 D_001D9FD0_sda;
extern s32 D_001D9FD4_sda;
extern s32 D_001D9FD8_sda;
extern s32 D_L40_00248240;
__asm__(".extern D_L40_00241120, 16");
extern s32 *D_L40_00241120;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004D2118(void *, void *, s32, s32, s32, s32);

/* Draws up to eight widgets of one row in a ring around a point, spaced by 360 degrees /
   D_L40_00248240 (probably the quick select wheel); nothing when that count is 0. The selected
   one (D_001D9FD8_sda) is shifted down by D_001D9FD4_sda, and the ring is made smaller and offset
   differently with two or with more local players. */
void func_L39_006070C0(void *widgets, void *row, s32 center_x, s32 center_y, s32 alpha) {
    u32 i;
    f32 scale_x, scale_y, offset_x, offset_y;
    f32 angle, pi;
    s32 x, y;

    if (D_L40_00248240 != 0) {
        scale_x = D_001D9FC4_sda;
        scale_y = D_001D9FC8_sda;
        offset_x = D_001D9FCC_sda;
        offset_y = D_001D9FD0_sda;
        if ((*D_L40_00241120) >= 2) {
            if ((*D_L40_00241120) >= 3) {
                scale_x = scale_y = 0.65f;
                offset_x = 60.0f;
                offset_y = 17.5f;
            } else {
                scale_x = scale_y = 0.727f;
                offset_x = 110.0f;
                offset_y = -2.0f;
            }
        }
        pi = 3.1415927f;
        for (i = 0; i < 8; i++) {
            angle = (f32)i * 2.0f * pi / (f32)D_L40_00248240 - pi + 1.5707964f;
            x = (s32)((f32)center_x + offset_x + (f32)(s32)(func_0038D098(angle) * 74.0f * scale_x));
            y = (s32)((f32)center_y + offset_y + (f32)(s32)(func_0038D0B0(angle) * 74.0f * scale_y));
            if (i == D_001D9FD8_sda)
                func_L01_004D2118(widgets, row, i, x, y + D_001D9FD4_sda, alpha);
            else
                func_L01_004D2118(widgets, row, i, x, y, alpha);
        }
    }
}
/* localdecomp:end func_L39_006070C0 */
