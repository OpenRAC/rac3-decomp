#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/vector.h"

/* localdecomp:start func_L39_006015C0 */
typedef struct {
    /* 0x00 */ Vec2f *position;
    /* 0x04 */ Vec2f *size;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 *unk_0C;
    /* 0x10 */ f32 *unk_10;
    /* 0x14 */ u8 unk_14[0x18];
    /* 0x2C */ f32 *unk_2C;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 model;
    /* 0x38 */ u8 unk_38[2];
    /* 0x3A */ u8 unk_3A;
} ModelWidgetViewMp;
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

/*
 * Draws a model widget from its position, size, color and animation blocks, unless it is hidden or
 * has no model. A widget flagged is offset for split screen.
 */
void model_widget_draw_mp(ModelWidgetViewMp *widget) {
    f32 zero = 0.0f;

    if (*widget->unk_10 != zero && widget->model != 0) {
        f32 y = zero;
        f32 x = y;
        f32 z0, z1;
        if (widget->unk_3A) {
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
            Vec2f *size = widget->size;
            Vec2f *position = widget->position;
            f32 px = position->x + x;
            f32 py = position->y + y;
            s32 color = *widget->unk_0C;
            f32 height = size->y * model_widget_height_scale_mp + (D_L39_0024CBD0_006015C0 == 1 ? z0 : z1);
            widget3d_draw_scaled(widget->model, color, px, py, size->x, height, *widget->unk_2C);
        }
    }
}
/* localdecomp:end func_L39_006015C0 */
