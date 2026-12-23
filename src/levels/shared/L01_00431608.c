#include "common.h"

/* localdecomp:start func_L01_00431608 */
extern f32 *func_0039FDA0(s32, s32);

/* Computes level `level`'s world-to-map transform from two matching pairs of corner points: out
   gets the x offset, x scale, y offset and y scale. Returns 0 if the level has no corner data. */
s32 func_L01_00431608(s32 level, f32 *out, s32 chunk) {
    f32 *points = func_0039FDA0(level, chunk);

    if (points != 0) {
        f32 world_x0 = points[0];
        f32 world_y0 = points[1];
        f32 world_x1 = points[2];
        f32 world_y1 = points[3];
        f32 map_x0 = points[4];
        f32 map_y0 = points[5];
        f32 map_x1 = points[6];
        f32 map_y1 = points[7];
        f32 scale_y = (map_y0 - map_y1) / (world_y0 - world_y1);
        f32 scale_x = (map_x0 - map_x1) / (world_x0 - world_x1);

        out[3] = scale_y;
        out[1] = scale_x;
        out[2] = map_y0 - scale_y * world_y0;
        out[0] = map_x0 - scale_x * world_x0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00431608 */

/* localdecomp:start func_L01_004316B0 */
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");

/* Converts a world x, y to map coordinates in the range 0 to 1 using the transform of the given
   level (-1 for the current one) and chunk. */
void func_L01_004316B0(f32 *out_u, f32 *out_v, s32 level, s32 chunk, f32 x, f32 y) {
    f32 transform[4];

    if (level == -1) {
        level = D_001D545C;
    }
    if (level < 0) {
        level = 0;
    }
    if (level > 60) {
        level = 0;
    }
    func_L01_00431608(level, transform, chunk);
    *out_u = (transform[0] + transform[1] * x) * (1.0f / 512.0f);
    *out_v = (transform[2] + transform[3] * y) * (1.0f / 512.0f);
}
/* localdecomp:end func_L01_004316B0 */

LINKER_REMNANT("asm/levels", func_L01_00431760);
