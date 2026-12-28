#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"

/*
 * NTSC-U version of `camera_roll_by_input` in src/boot_elf/text/render/overlay_draw.c: (boot_elf):
 * 0.02 -> 0.0166667.
 */

/* localdecomp:start func_U_003E3B68 */
extern void camera_roll_us(f32 *);
__asm__(".extern D_U_001D950C, 4");
extern f32 overlay_camera_roll_rate_us;
extern f32 overlay_camera_matrix_us[];
extern void quaternion_from_axis_sine();
extern void front_mat3_from_quat();
extern void matrix_multiply();

/*
 * Rolls the overlay camera about its forward axis by the stick value, at the roll rate for each
 * second.
 */
void camera_roll_us(f32 *arg0) {
    f32 a[4];
    f32 b[12];
    ((void (*)(f32 *, f32 *, f32))quaternion_from_axis_sine)(a, overlay_camera_matrix_us, *arg0 * (overlay_camera_roll_rate_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME));
    front_mat3_from_quat(a, b);
    matrix_multiply(overlay_camera_matrix_us, b, overlay_camera_matrix_us);
}
/* localdecomp:end func_U_003E3B68 */
