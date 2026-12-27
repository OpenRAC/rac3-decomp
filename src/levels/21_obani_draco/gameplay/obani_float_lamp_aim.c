#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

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
void obani_float_lamp_aim(struct Moby *moby, struct ObaniFloatLampVars *pvars) {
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

    vec_sub_ab(&delta, hero_position, &moby->position);
    if (fabs_asm(delta.x) + fabs_asm(delta.y) + fabs_asm(delta.z) < 25.0f) {
        from = pvars->from;
        to = *(vu0_v4 *)hero_position;
        math_lerp_vec4(&pvars->from, &from, &to, pvars->fraction);
    } else {
        delta = moby->position;
        from = pvars->from;
        delta.z -= 1.0f;
        math_lerp_vec4(&pvars->from, &from, &delta, pvars->fraction);
    }
    matrix_invert_rotation(moby_matrix, moby->matrix);
    up = world_up_vector_float_lamp;
    vec_sub_ba(&delta, &pvars->from, &moby->position);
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
    matrix_rotation_to_quaternion(&pvars->layer.transform, aim_matrix);
    matrix_rotation_to_quaternion(&inverse_rotation, moby_matrix);
    quat_multiply(&pvars->layer.transform, &pvars->layer.transform, &inverse_rotation);
}
/* localdecomp:end func_L21_003A41F8 */
