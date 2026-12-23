#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct HudWidget HudWidget;
typedef struct {
    u8 pad[8];
    void (*fn8)(HudWidget *);
} HudWidgetMethods;
struct HudWidget {
    u8 pad[36];
    HudWidgetMethods *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D21E0 */
extern s32 quick_select_ring_slot_count __attribute__((section(".data")));
extern f32 quick_select_ring_scale_x __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB76C, 4");
extern f32 quick_select_ring_scale_y __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB770, 4");
extern f32 quick_select_ring_offset_x __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB774, 4");
extern f32 quick_select_ring_offset_y __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB778, 4");
extern s32 quick_select_ring_drop_pixels __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB77C, 4");
extern u32 quick_select_ring_drop_slot __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB780, 4");
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Places eight widgets of a row on an ellipse of radius 74 (scaled per axis) around (cx, cy),
   probably the quick select ring; the angle step is a full turn over `quick_select_ring_slot_count`, and the
   widget numbered `quick_select_ring_drop_slot` is moved down by `quick_select_ring_drop_pixels`. Does nothing when the count is
   0. */
void quick_select_ring_place(HudWidget (*widgets)[26], s32 row, s32 cx, s32 cy, s32 alpha) {
    u32 i;
    f32 angle;
    s32 x, y;

    if (quick_select_ring_slot_count != 0) {
        f32 center_x = cx;
        f32 scale_x = quick_select_ring_scale_x;
        f32 center_y = cy;
        f32 scale_y = quick_select_ring_scale_y;
        f32 offset_x = quick_select_ring_offset_x;
        f32 offset_y = quick_select_ring_offset_y;

        for (i = 0; i < 8; i++) {
            angle = (f32)i * 2.0f * 3.1415927f / (f32)quick_select_ring_slot_count - 3.1415927f + 1.5707964f;
            x = center_x + offset_x + (f32)(s32)(fast_cos(angle) * 74.0f * scale_x);
            y = center_y + offset_y + (f32)(s32)(fast_sin(angle) * 74.0f * scale_y);
            if (i == quick_select_ring_drop_slot) {
                hud_widget_place(widgets, row, i, x, y + quick_select_ring_drop_pixels, alpha);
            } else {
                hud_widget_place(widgets, row, i, x, y, alpha);
            }
        }
    }
}
/* localdecomp:end func_L01_004D21E0 */
