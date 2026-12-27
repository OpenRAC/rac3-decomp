#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

/*
 * NTSC-U version of `camera_blend_lerp`: the two blends advance by f14 / f4, not f14 * 1.2f / f4 *
 * 1.2f.
 */
/* localdecomp:start func_U_00383E38 */
extern struct CameraViewSlots camera_view_slots_us[];
extern f32 cosine_ease(f32, f32, f32);
extern void matrix_rotation_to_quaternion(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);

/* the engine's quadword copy (rac2-decomp's qcopy) */
static __inline__ void qcopy_00383E38(struct CameraBlendCam *d, void *s) {
    *(vu0_q *)&d->cam = *(vu0_q *)s;
}

/*
 * One step of a camera blend to a goal in the world: eases the position and the rotation of the
 * camera's view slot to the goal. Returns 1 when both have arrived.
 */
s32 camera_blend_step_world_us(struct CameraBlendCam *arg, void *state) {
    CameraWorldBlendGoalUs *o = arg;
    CameraBlendWorld *s = state;
    vu0_v4 v;
    vu0_q matrix[4];
    f32 t;

    if (s->unk_10 == 1.0f && s->unk_00 == 1.0f) {
        return 1;
    }
    t = cosine_ease(0.0f, 1.0f, s->unk_10);
    vec_add_ba(&s->unk_30, &camera_view_slots_us[o->camera_view_slot_index].unk_1C0, &s->unk_30);
    s->unk_40.v.x = s->unk_30.x + (o->unk_30 - s->unk_30.x) * t;
    s->unk_40.v.y = s->unk_30.y + (o->unk_34 - s->unk_30.y) * t;
    s->unk_40.v.z = s->unk_30.z + (o->unk_38 - s->unk_30.z) * t;
    qcopy_00383E38(&camera_view_slots_us[o->camera_view_slot_index].unk_00, &s->unk_40);
    matrix_rotation_to_quaternion(&v, o);
    t = cosine_ease(0.0f, 1.0f, s->unk_00);
    quat_nlerp_shortest(s->unk_50, &s->unk_20, &v, t);
    mat4_from_quat_frontbin(s->unk_50, matrix);
    copy_matrix_rows3(camera_view_slots_us[o->camera_view_slot_index].unk_380, matrix);
    s->unk_10 += s->unk_14;
    if (s->unk_10 > 1.0f) {
        s->unk_10 = 1.0f;
    }
    s->unk_00 += s->unk_04;
    if (s->unk_00 > 1.0f) {
        s->unk_00 = 1.0f;
    }
    return 0;
}
/* localdecomp:end func_U_00383E38 */
