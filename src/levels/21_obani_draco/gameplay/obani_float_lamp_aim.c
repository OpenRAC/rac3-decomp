#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_003A41F8 */
#include "vu0.h"
extern u8 hero_position[];
extern vu0_v4 world_up_vector_float_lamp __attribute__((section(".sdata")));
__asm__(".extern D_001D66E0, 16");
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void matrix_invert_rotation(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_rotation_to_quaternion(void *, void *);
extern void quat_multiply(void *, void *, void *);

/* Eases the look-at point at pvars +0x40 toward the hero when close (else toward a point below
   the moby) and builds the joint rotation at pvars +0x10 that aims at it. */
void obani_float_lamp_aim(u8 *moby, u8 *pvars) {
    vu0_v4 delta;
    vu0_v4 up;
    vu0_v4 angles;
    vu0_v4 inverse_rotation;
    vu0_v4 moby_matrix[3];
    vu0_v4 aim_matrix[3];
    vu0_v4 aim_basis[3];
    vu0_v4 correction[3];
    vu0_v4 from;
    vu0_v4 to;

    vec_sub_ab(&delta, hero_position, moby + 0x10);
    if (fabs_asm(delta.x) + fabs_asm(delta.y) + fabs_asm(delta.z) < 25.0f) {
        from = *(vu0_v4 *)(pvars + 0x40);
        to = *(vu0_v4 *)hero_position;
        math_lerp_vec4(pvars + 0x40, &from, &to, *(f32 *)(pvars + 0x54));
    } else {
        delta = *(vu0_v4 *)(moby + 0x10);
        from = *(vu0_v4 *)(pvars + 0x40);
        delta.z -= 1.0f;
        math_lerp_vec4(pvars + 0x40, &from, &delta, *(f32 *)(pvars + 0x54));
    }
    matrix_invert_rotation(moby_matrix, moby + 0xC0);
    up = world_up_vector_float_lamp;
    vec_sub_ba(&delta, pvars + 0x40, moby + 0x10);
    vec_set_length(&aim_basis[0], &delta, 1.0f);
    vec3_cross(&aim_basis[1], &aim_basis[0], &up);
    vec_set_length(&aim_basis[1], &aim_basis[1], 1.0f);
    vec3_cross(&aim_basis[2], &aim_basis[1], &aim_basis[0]);
    angles.x = 0.0f;
    angles.y = -1.5707964f;
    angles.z = 0.0f;
    angles.w = 0.0f;
    mat3_from_euler_vu0(correction, &angles);
    matrix_multiply(aim_matrix, aim_basis, correction);
    matrix_rotation_to_quaternion(pvars + 0x10, aim_matrix);
    matrix_rotation_to_quaternion(&inverse_rotation, moby_matrix);
    quat_multiply(pvars + 0x10, pvars + 0x10, &inverse_rotation);
}
/* localdecomp:end func_L21_003A41F8 */
