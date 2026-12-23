#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006015C0 */
typedef struct { f32 x, y; } ModelWidgetVec2Mp;
typedef struct { ModelWidgetVec2Mp *f0; ModelWidgetVec2Mp *f4; u8 p8[4]; s32 *fC; f32 *f10; u8 p14[0x18]; f32 *f2C; u8 p30[4]; s32 f34; u8 p38[2]; u8 f3A; } ModelWidgetViewMp;
extern void widget3d_draw_scaled(s32, s32, f32, f32, f32, f32, f32);
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern f32 D_001D9AF8_sda;
__asm__(".extern D_001D9AF8_sda, 4");
extern f32 D_001D9AFC_sda;
__asm__(".extern D_001D9AFC_sda, 4");
extern f32 D_001D9B00_sda;
__asm__(".extern D_001D9B00_sda, 4");
extern f32 D_001D9B04_sda;
__asm__(".extern D_001D9B04_sda, 4");
extern f32 model_widget_height_scale_mp;
__asm__(".extern D_L39_0024CBD8, 16");
extern s32 D_L39_0024CBD0_006015C0;
__asm__(".extern D_L39_0024CBD0_006015C0, 16");

/* Draws a model widget from its position, size, color and animation blocks, unless it is hidden
   or has no model. A widget flagged at +0x3A is offset for split screen. */
void model_widget_draw_mp(ModelWidgetViewMp *widget) {
    f32 zero = 0.0f;

    if (*widget->f10 != zero && widget->f34 != 0) {
        f32 y = zero;
        f32 x = y;
        f32 z0, z1;
        if (widget->f3A) {
            if (*mp_local_player_count >= 2) {
                if (*mp_local_player_count >= 3) {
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
            ModelWidgetVec2Mp *size = widget->f4;
            ModelWidgetVec2Mp *position = widget->f0;
            f32 px = position->x + x;
            f32 py = position->y + y;
            s32 color = *widget->fC;
            f32 height = size->y * model_widget_height_scale_mp + (D_L39_0024CBD0_006015C0 == 1 ? z0 : z1);
            widget3d_draw_scaled(widget->f34, color, px, py, size->x, height, *widget->f2C);
        }
    }
}
/* localdecomp:end func_L39_006015C0 */
