#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"


/* declared by functions of L39_00632888.c, which this file was cut from */
extern void matrix_from_angles(GatlingVec4 *, GatlingVec4 *);
extern void vec4_transform(GatlingVec4 *out, void *a, void *b);
extern void mat4_multiply(GatlingVec4 *, GatlingVec4 *, GatlingVec4 *);
extern void matrix_to_angles(GatlingVec4 *, GatlingVec4 *);

/* localdecomp:start func_L39_00633888 */
#include "vu0.h"

/* Rotates the hero by the extra angles (x, y, z) while keeping the point at offset pivot from
   his origin fixed in place. */
void hero_rotate_about_point_mp(void *object, GatlingVec4 *pivot, f32 x, f32 y, f32 z) {
    struct MpHero *ratchet = object;
    GatlingVec4 local_pivot;
    GatlingVec4 old_offset;
    GatlingVec4 new_offset;
    GatlingVec4 shift;
    GatlingVec4 matrix[4];
    GatlingVec4 extra[4];
    GatlingVec4 angles;

    local_pivot = *pivot;
    matrix_from_angles(matrix, &ratchet->rotation);
    vec4_transform(&old_offset, &local_pivot, matrix);
    angles.f[0] = x;
    angles.f[1] = y;
    angles.f[2] = z;
    matrix_from_angles(extra, &angles);
    mat4_multiply(matrix, matrix, extra);
    vec4_transform(&new_offset, &local_pivot, matrix);
    vec_sub_ba(&shift, &old_offset, &new_offset);
    vec_add_ab(&ratchet->position, &ratchet->position, &shift);
    matrix_to_angles(matrix, &ratchet->rotation);
}
/* localdecomp:end func_L39_00633888 */
