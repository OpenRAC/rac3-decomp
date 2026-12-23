#include "common.h"

/* localdecomp:start func_L39_005985D0 */
extern s32 D_001FC458[];
__asm__(".extern D_L39_00240300, 16");
extern s32 D_L39_00240300;
extern s32 func_0013A088(void *, s16, s16, s32, s16, s16, s16, s16);
extern void func_001264E0(s32);
extern void func_0013A348(void *, s32);

/* Reads a rectangle of the depth buffer back from video memory into dest; x, y, width and height
   give the rectangle. */
void func_L39_005985D0(s16 x, s16 y, s16 width, s16 height, s32 dest) {
    s32 screen_width = D_L39_00240300;
    s32 store_image[28];
    s32 depth_base = D_001FC458[0];
    func_0013A088(store_image, depth_base >> 8, screen_width >> 6, 0x30, x, y, width, height);
    func_001264E0(0);
    func_0013A348(store_image, dest);
}
/* localdecomp:end func_L39_005985D0 */
