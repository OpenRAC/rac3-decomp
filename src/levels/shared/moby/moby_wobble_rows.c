#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_004614F8 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern void quaternion_from_axis_angle(f32 *q, void *axis, f32 angle);
extern void quat_rotate_vec(void *out, void *a, void *b);

/* Wobbles a moby by tilting its rotation rows: turns rows 1 and 2 about row 0 and rows 0 and 2
   about row 1 by small angles taken from two phases, then advances the phases. */
void moby_wobble_rows(u8 *moby, f32 *phase_a, f32 *phase_b, f32 amplitude, f32 speed_a, f32 speed_b) {
    f32 turn[4];
    f32 angle;

    angle = amplitude * fast_sin(*phase_a) * fast_sin(*phase_b);
    quaternion_from_axis_angle(turn, moby + 0xC0, angle);
    quat_rotate_vec(moby + 0xD0, moby + 0xD0, turn);
    quat_rotate_vec(moby + 0xE0, moby + 0xE0, turn);
    angle = amplitude * fast_sin(*phase_a) * fast_cos(*phase_b);
    quaternion_from_axis_angle(turn, moby + 0xD0, angle);
    quat_rotate_vec(moby + 0xC0, moby + 0xC0, turn);
    quat_rotate_vec(moby + 0xE0, moby + 0xE0, turn);
    *phase_a = angle_add(*phase_a, speed_a);
    *phase_b = angle_add(*phase_b, speed_b);
}
/* localdecomp:end func_L18_004614F8 */
