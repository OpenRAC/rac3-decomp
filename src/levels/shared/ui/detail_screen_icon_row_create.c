#include "common.h"

extern s32 func_003E8630(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* localdecomp:start func_L01_00497210 */
extern s32 D_L01_001D91FC;
extern s32 D_L01_001D9200;
extern s32 D_L01_001D9204;
extern s32 D_L01_001D9208;
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern f32 D_L01_001D91B0;
extern f32 D_L01_001D91B4;
__asm__(".extern D_L01_001D91FC, 4");
__asm__(".extern D_L01_001D9200, 4");
__asm__(".extern D_L01_001D9204, 4");
__asm__(".extern D_L01_001D9208, 4");
__asm__(".extern D_L01_001D91B0, 4");
__asm__(".extern D_L01_001D91B4, 4");

/* Creates an outline with three equal-width sprites side by side inside it. */
void func_L01_00497210(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;
    f32 cell_width, cell_height, center_x, center_y;
    s32 i;

    func_003E9270(0x470013, 0x332299DE, area[0], area[1], area[2], area[3], D_L01_001D91B0 * 0.001953125f, D_L01_001D91B4 / 416.0f);
    func_003E8630(parent_id, 0x470013);
    center_x = area[0] + (f32)D_L01_001D9204 * 0.001953125f;
    center_y = area[1] + (f32)D_L01_001D9208 / 416.0f;
    cell_width = area[2] / 3.0f - (f32)D_L01_001D91FC * 0.001953125f;
    cell_height = area[3] - (f32)D_L01_001D9200 / 416.0f;
    area[1] = center_y;
    area[0] = center_x;
    for (i = 0; i < 3; i++) {
        func_003E9138(i + 0x470014, 0x8066CCFF, 0, area[0] + cell_width * (f32)(i - 1), area[1], cell_width, cell_height);
        func_L01_00516AA0(i + 0x470014, 0x40, 1);
        func_003E8630(parent_id, i + 0x470014);
    }
}
/* localdecomp:end func_L01_00497210 */
