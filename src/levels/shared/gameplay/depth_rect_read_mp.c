#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005985D0 */
extern s32 mp_depth_frame_base[];
__asm__(".extern D_L39_00240300, 16");
extern s32 screen_width_l39;
extern s32 sce_gs_set_def_store_image(void *, s16, s16, s32, s16, s16, s16, s16);
extern void mp_flush_cache(s32);
extern void sce_gs_exec_store_image(void *, s32);

/* Reads a rectangle of the depth buffer back from video memory into dest; x, y, width and height
   give the rectangle. */
void depth_rect_read_mp(s16 x, s16 y, s16 width, s16 height, s32 dest) {
    s32 screen_width = screen_width_l39;
    s32 store_image[28];
    s32 depth_base = mp_depth_frame_base[0];
    sce_gs_set_def_store_image(store_image, depth_base >> 8, screen_width >> 6, 0x30, x, y, width, height);
    mp_flush_cache(0);
    sce_gs_exec_store_image(store_image, dest);
}
/* localdecomp:end func_L39_005985D0 */
