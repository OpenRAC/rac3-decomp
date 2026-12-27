#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L36_00348BB8 */
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
/* Turns the moby by the angles (x, y, z) and shifts its position by how far that rotation moves
   the offset from the moby to pivot. */
void moby_l36_rotate_about_point(struct Moby *moby, struct VidcomicBodyPieceVars *pivot, f32 x, f32 y, f32 z) {
    vu0_v4 old_matrix[4];
    vu0_v4 turn_matrix[4];
    vu0_v4 new_matrix[4];
    vu0_v4 offset, angles, turned_offset, shift;
    matrix_from_angles(old_matrix, &moby->rotation);
    vec_sub_ba(&offset, pivot, &moby->position);
    angles.x = x;
    angles.y = y;
    angles.z = z;
    matrix_from_angles(turn_matrix, &angles);
    vec4_transform(&turned_offset, &offset, turn_matrix);
    vec_sub_ba(&shift, &turned_offset, &offset);
    vec_add_ba(&moby->position, &moby->position, &shift);
    mat4_multiply(new_matrix, old_matrix, turn_matrix);
    matrix_to_angles(new_matrix, &moby->rotation);
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
}
/* localdecomp:end func_L36_00348BB8 */

LINKER_REMNANT("asm/levels", func_L36_00348CB8);
