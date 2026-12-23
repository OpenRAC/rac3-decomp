#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C69D8 */
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_asin(f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);

/* Turns the moby about its own up axis towards the target point at pvars +0x220, easing the turn
   rate kept at pvars +0x124. Works in the moby's local frame, so it also holds on tilted
   surfaces. */
void machine_gun_enemy_turn_to_target(u8 *moby) {
    u8 *pvars;
    u8 to_local[0x30];
    vu0_v4 local_dir;
    u8 rotation[0x30];
    vu0_v4 spin;
    f32 angle;
    f32 yaw_error;

    pvars = *(u8 **)(moby + 0x68);
    matrix_invert_rotation(to_local, moby + 0xC0);
    vec_sub_ba(&local_dir, pvars + 0x220, moby + 0x10);
    vec_rotate_by_matrix(&local_dir, &local_dir, to_local);
    local_dir.z = 0.0f;
    vec_set_length(&local_dir, &local_dir, 1.0f);
    yaw_error = fast_asin(local_dir.y);
    if (local_dir.x < 0.0f) {
        yaw_error = -yaw_error;
    }
    {
        f32 p = *(f32 *)(pvars + 0x84);
        f32 q = *(f32 *)(pvars + 0x88);
        f32 s = *(f32 *)(pvars + 0x8C);
        angle = 0.0f;
        angle_approach(&angle, yaw_error, pvars + 0x124, p, q, s, 0);
    }
    qzero(&spin);
    spin.z = *(f32 *)(pvars + 0x124);
    mat3_from_euler_vu0(rotation, &spin);
    matrix_multiply(moby + 0xC0, moby + 0xC0, rotation);
}
/* localdecomp:end func_L05_003C69D8 */
