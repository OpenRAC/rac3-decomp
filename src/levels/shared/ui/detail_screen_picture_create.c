#include "common.h"

/* localdecomp:start func_L01_00497580 */
__asm__(".extern D_L01_001D9210, 4");
__asm__(".extern D_L01_001D9214, 4");
__asm__(".extern D_L01_001D9218, 4");
__asm__(".extern D_L01_001D921C, 4");
__asm__(".extern D_L01_001D91B0, 4");
__asm__(".extern D_L01_001D91B4, 4");
extern f32 D_L01_001D91B0;
extern f32 D_L01_001D91B4;
extern s32 D_L01_001D9210;
extern s32 D_L01_001D9214;
extern s32 D_L01_001D9218;
extern s32 D_L01_001D921C;
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8A08(s32, s32, s32);

/* Creates an outline with the picture sprite (element 0x47001C) inside it, offset and resized by
   tunable pixel amounts. */
void func_L01_00497580(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;

    func_003E9138(0x47001C, 0x80808080, 0, area[0] + (f32)D_L01_001D9210 * 0.001953125f, area[1] + (f32)D_L01_001D9214 / 416.0f,
                  area[2] + (f32)D_L01_001D9218 * 0.001953125f, area[3] + (f32)D_L01_001D921C / 416.0f);
    func_003E9270(0x47001B, 0x332299DE, area[0], area[1], area[2], area[3], D_L01_001D91B0 * 0.001953125f, D_L01_001D91B4 / 416.0f);
    func_003E8A08(parent_id, 0x47001B, 0x47001C);
}
/* localdecomp:end func_L01_00497580 */
