#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/surface_height_at.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

extern s32 surface_height_hook_active;
extern s32 flat_surface_enabled;
extern f32 flat_surface_height;
extern f32 flat_surface_radius;
extern f32 flat_surface_center[];
extern s32 func_00381C60();
extern f32 vec_distance_xy();
/* localdecomp:start func_003C4280 */
extern f32 flat_surface_height_003C4280 __attribute__((section(".data")));
/* Returns the surface height at pos: that of the flat circular surface around `flat_surface_center`
   (probably water) when pos is within 0.5 of it, else pos's own height. Writes an upward normal
   to out if given, except when func_00381C60 supplies the height. */
f32 surface_height_at(f32 *pos, void *normal) {
    f32 height;
    if (surface_height_hook_active != 0) {
        height = pos[2];
        if (((s32 (*)(f32 *, f32, f32, f32))func_00381C60)(&height, pos[0], pos[1], pos[2]) != 0) return height;
    }
    if (flat_surface_enabled != 0) {
        if (__builtin_fabsf(pos[2] - flat_surface_height_003C4280) < 0.5f && vec_distance_xy(pos, flat_surface_center) < flat_surface_radius) {
            if (normal != 0) {
                __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
            }
            return flat_surface_height_003C4280;
        }
    }
    if (normal != 0) {
        __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
    }
    return pos[2];
}
/* localdecomp:end func_003C4280 */
