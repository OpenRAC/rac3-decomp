#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00497580 */
__asm__(".extern D_L01_001D9210, 4");
__asm__(".extern D_L01_001D9214, 4");
__asm__(".extern D_L01_001D9218, 4");
__asm__(".extern D_L01_001D921C, 4");
__asm__(".extern D_L01_001D91B0, 4");
__asm__(".extern D_L01_001D91B4, 4");
extern f32 detail_screen_outline_thickness_x;
extern f32 detail_screen_outline_thickness_y;
extern s32 detail_screen_picture_offset_x;
extern s32 detail_screen_picture_offset_y;
extern s32 detail_screen_picture_width_adjust;
extern s32 detail_screen_picture_height_adjust;
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_two(s32, s32, s32);

/* Creates an outline with the picture sprite (element 0x47001C) inside it, offset and resized by
   tunable pixel amounts. */
void detail_screen_picture_create(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;

    gui_sprite_create(0x47001C, 0x80808080, 0, area[0] + (f32)detail_screen_picture_offset_x * 0.001953125f, area[1] + (f32)detail_screen_picture_offset_y / 416.0f,
                  area[2] + (f32)detail_screen_picture_width_adjust * 0.001953125f, area[3] + (f32)detail_screen_picture_height_adjust / 416.0f);
    gui_outline_create(0x47001B, 0x332299DE, area[0], area[1], area[2], area[3], detail_screen_outline_thickness_x * 0.001953125f, detail_screen_outline_thickness_y / 416.0f);
    gui_container_add_two(parent_id, 0x47001B, 0x47001C);
}
/* localdecomp:end func_L01_00497580 */
