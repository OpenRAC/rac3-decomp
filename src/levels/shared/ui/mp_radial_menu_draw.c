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
extern s32 mp_radial_menu_drop_pixels;
extern s32 mp_radial_menu_drop_slot;
extern s32 mp_radial_menu_slot_count;
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void hud_widget_place(void *, void *, s32, s32, s32, s32);

/* Draws up to eight widgets of one row in a ring around a point, spaced by 360 degrees /
   `mp_radial_menu_slot_count` (probably the quick select wheel); nothing when that count is 0. The selected
   one (`mp_radial_menu_drop_slot`) is shifted down by `mp_radial_menu_drop_pixels`, and the ring is made smaller and offset
   differently with two or with more local players. */
void mp_radial_menu_draw(void *widgets, void *row, s32 center_x, s32 center_y, s32 alpha) {
    u32 i;
    s32 view_count;
    f32 scale_x, scale_y, offset_x, offset_y;
    f32 angle, pi, half, radius;
    s32 x, y;

    if (mp_radial_menu_slot_count != 0) {
        view_count = *mp_local_player_count;
        scale_x = D_001D9FC4_sda;
        scale_y = D_001D9FC8_sda;
        offset_x = D_001D9FCC_sda;
        offset_y = D_001D9FD0_sda;
        if (view_count >= 2) {
            if (view_count >= 3) {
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
        half = 1.5707964f;
        radius = 74.0f;
        for (i = 0; i < 8; i++) {
            angle = (f32)i * 2.0f * pi / (f32)mp_radial_menu_slot_count - pi + half;
            x = (s32)((f32)center_x + offset_x + (f32)(s32)(fast_cos(angle) * radius * scale_x));
            y = (s32)((f32)center_y + offset_y + (f32)(s32)(fast_sin(angle) * radius * scale_y));
            if (i == mp_radial_menu_drop_slot)
                hud_widget_place(widgets, row, i, x, y + mp_radial_menu_drop_pixels, alpha);
            else
                hud_widget_place(widgets, row, i, x, y, alpha);
        }
    }
}
/* localdecomp:end func_L39_006070C0 */
