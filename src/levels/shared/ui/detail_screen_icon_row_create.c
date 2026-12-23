#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L01_00497210 */
extern s32 detail_screen_icon_gap_x;
extern s32 detail_screen_icon_inset_y;
extern s32 detail_screen_icon_offset_x;
extern s32 detail_screen_icon_offset_y;
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern f32 detail_screen_outline_thickness_x;
extern f32 detail_screen_outline_thickness_y;
__asm__(".extern D_L01_001D91FC, 4");
__asm__(".extern D_L01_001D9200, 4");
__asm__(".extern D_L01_001D9204, 4");
__asm__(".extern D_L01_001D9208, 4");
__asm__(".extern D_L01_001D91B0, 4");
__asm__(".extern D_L01_001D91B4, 4");

/* Creates an outline with three equal-width sprites side by side inside it. */
void detail_screen_icon_row_create(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;
    f32 cell_width, cell_height, center_x, center_y;
    s32 i;

    gui_outline_create(0x470013, 0x332299DE, area[0], area[1], area[2], area[3], detail_screen_outline_thickness_x * 0.001953125f, detail_screen_outline_thickness_y / 416.0f);
    gui_container_add(parent_id, 0x470013);
    center_x = area[0] + (f32)detail_screen_icon_offset_x * 0.001953125f;
    center_y = area[1] + (f32)detail_screen_icon_offset_y / 416.0f;
    cell_width = area[2] / 3.0f - (f32)detail_screen_icon_gap_x * 0.001953125f;
    cell_height = area[3] - (f32)detail_screen_icon_inset_y / 416.0f;
    area[1] = center_y;
    area[0] = center_x;
    for (i = 0; i < 3; i++) {
        gui_sprite_create(i + 0x470014, 0x8066CCFF, 0, area[0] + cell_width * (f32)(i - 1), area[1], cell_width, cell_height);
        gui_element_set_flags(i + 0x470014, 0x40, 1);
        gui_container_add(parent_id, i + 0x470014);
    }
}
/* localdecomp:end func_L01_00497210 */
