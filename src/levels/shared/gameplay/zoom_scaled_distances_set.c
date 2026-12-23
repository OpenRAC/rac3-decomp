#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/zoom_scaled_distances_set.h"

/* localdecomp:start func_L01_004B14C8 */
extern f32 camera_half_fov_tangent[];
extern f32 zoom_distance_base;
__asm__(".extern D_L01_001E0E9C, 16");
extern f32 zoom_scaled_distances[];
extern void tfrag_build_distance_blend_table(s32);

/* Sets three distances (probably level-of-detail limits) from the zoom: 0.62 divided by the
   field of view, held between 1 and 4, or 1 when `ignore_zoom` is nonzero. */
void zoom_scaled_distances_set(s32 ignore_zoom) {
    f32 zoom = 0.62f / camera_half_fov_tangent[0];
    f32 base;

    if (zoom < 1.0f) {
        zoom = 1.0f;
    }
    if (4.0f < zoom) {
        zoom = 4.0f;
    }
    if (ignore_zoom != 0) {
        zoom = 1.0f;
    }
    base = zoom_distance_base;
    zoom_scaled_distances[1] = base * 4.0f * zoom;
    zoom_scaled_distances[0] = base * 6.0f * zoom;
    zoom_scaled_distances[2] = (base + base) * zoom;
    tfrag_build_distance_blend_table(ignore_zoom);
}
/* localdecomp:end func_L01_004B14C8 */
