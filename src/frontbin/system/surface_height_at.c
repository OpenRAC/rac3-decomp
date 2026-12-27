#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/surface_height_at.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern s32 surface_height_hook_active;
extern s32 flat_surface_enabled;
extern f32 flat_surface_radius;
extern f32 flat_surface_center[];
extern s32 func_00381D50();
extern f32 vec_distance_xy();
/* localdecomp:start func_003C3EC8 */
/* the copy of `surface_height_at` */
extern f32 flat_surface_height __attribute__((section(".data")));
/* Returns the surface height at pos: the result of func_00381D50 when `surface_height_hook_active` is set and it
   succeeds, or the height `flat_surface_height` when pos is within 0.5 of it and inside the circle around
   `flat_surface_center`, else pos z. In the last two cases normal, if given, is set to straight up. Same
   code as `surface_height_at`. */
f32 surface_height_at(f32 *pos, void *normal) {
    f32 height;
    if (surface_height_hook_active != 0) {
        height = pos[2];
        if (((s32 (*)(f32 *, f32, f32, f32))func_00381D50)(&height, pos[0], pos[1], pos[2]) != 0) return height;
    }
    if (flat_surface_enabled != 0) {
        if (__builtin_fabsf(pos[2] - flat_surface_height) < 0.5f && vec_distance_xy(pos, flat_surface_center) < flat_surface_radius) {
            if (normal != 0) {
                __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
            }
            return flat_surface_height;
        }
    }
    if (normal != 0) {
        __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
    }
    return pos[2];
}
/* localdecomp:end func_003C3EC8 */
