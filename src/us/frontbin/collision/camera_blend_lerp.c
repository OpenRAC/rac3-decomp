#include "common.h"
#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/collision_types.h"

/*
 * NTSC-U version of `camera_blend_lerp` in src/frontbin/collision/point_in_cuboid.c: the rates are
 * added unscaled (no 1.2 for 50 Hz).
 */
/* localdecomp:start func_U_0037F7A8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 unk_3C[0x94 - 0x3C];
    /* 0x94 */ s32 camera_view_slot_index;
} CameraBlendTargetUs;
extern CameraBlendViewUs D_U_00222500_0037F7A8[];
extern void matrix_rotation_to_quaternion(void *, void *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern f32 cosine_ease(f32, f32, f32);

/* a vector assignment (the vector type's copy) */
static __inline__ void vcopy_0037F7A8(vu0_v4 *dst, vu0_v4 *src) { *dst = *src; }

/* Advances a mode 0 camera blend by one frame: eases the position from the stored start (which
   moves along with the hero) to cam's position, and interpolates the rotation towards cam's.
   Writes the result into the player's camera. Returns 1 once both progress values have reached 1,
   else 0. */
s32 camera_blend_lerp_us(struct CameraBlendCam2 *arg, void *state)
{
    f32 v[4] __attribute__((aligned(16)));
    vu0_q matrix[4];
    CameraBlendTargetUs *m = arg;
    CameraBlendLerpStateUs *d = state;
    f32 t;

    if (d->unk_10 == 1.0f && d->unk_00 == 1.0f) return 1;
    t = cosine_ease(0.0f, 1.0f, d->unk_10);
    vec_add_ba(&d->unk_30, &D_U_00222500_0037F7A8[m->camera_view_slot_index].unk_1C0, &d->unk_30);
    d->unk_40.x = d->unk_30.x + (m->unk_30 - d->unk_30.x) * t;
    d->unk_40.y = d->unk_30.y + (m->unk_34 - d->unk_30.y) * t;
    d->unk_40.z = d->unk_30.z + (m->unk_38 - d->unk_30.z) * t;
    vcopy_0037F7A8(&D_U_00222500_0037F7A8[m->camera_view_slot_index].unk_00, &d->unk_40);
    matrix_rotation_to_quaternion(v, m);
    t = cosine_ease(0.0f, 1.0f, d->unk_00);
    quat_nlerp_shortest(d->unk_50, &d->unk_20, v, t);
    mat4_from_quat_frontbin(d->unk_50, matrix);
    copy_matrix_rows3(D_U_00222500_0037F7A8[m->camera_view_slot_index].unk_380, matrix);
    d->unk_10 += d->unk_14;
    if (d->unk_10 > 1.0f) d->unk_10 = 1.0f;
    d->unk_00 += d->unk_04;
    if (d->unk_00 > 1.0f) d->unk_00 = 1.0f;
    return 0;
}
/* localdecomp:end func_U_0037F7A8 */
