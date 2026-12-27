#include "common.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_enemies_records.h"
#include "structs/globals_gameplay.h"

/* declared by functions of L31_00347868.c, which this file was cut from */
extern void vidcomic_body_move(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, f32, f32, f32, f32, f32, s32);

/* localdecomp:start func_L31_00347938 */
__asm__(".extern D_L31_001DCFCC, 4");
extern f32 vidcomic_collision_margin;
extern struct CollResult coll_result[];
extern vu0_v4 coll_hit_point_vidcomic_l31;
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 vidcomic_cast_and_push(void *, void *, void *, s32, f32, f32);
extern s32 moby_is_vidcomic_platform(struct Moby *);
extern s32 platform_box_edge_point(struct Moby *, void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u8 *unk_08;
} VidcomicBodyMoveVars;

/* Moves a body with velocity mv under gravity along axis: checks for ground, damps sideways and
   falling speed past their limits, collides a sphere with the world and the moby touched, and
   updates pos. */
void vidcomic_body_move(u8 *owner, vu0_v4 *pos, vu0_v4 *velocity, vu0_v4 *axis, f32 radius, f32 ground_speed_max, f32 air_speed_max, f32 fall_speed_max, f32 damping, f32 braking, f32 center_height, s32 force_ground) {
    vu0_v4 next, center, delta, along, across, s50, tmp;
    f32 speed_limit;
    s32 grounded, extra;
    struct Moby *moby;

    vec_scale(&along, axis, vec3_dot(axis, velocity) / vec3_dot(axis, axis));
    vec_sub_ab(&across, velocity, &along);
    grounded = vidcomic_cast_and_push(owner, pos, axis, force_ground, radius, center_height);
    if (grounded == 0 || vec3_dot(axis, &along) < 0.0f) {
        vec_add_ab(&along, &along, axis);
        speed_limit = air_speed_max;
    } else {
        speed_limit = ground_speed_max;
        qzero(&along);
    }
    if (speed_limit < vec_length(&across)) {
        vec_scale(&across, &across, 1.0f - damping);
        vec_set_length(&tmp, &across, braking);
        vec_sub_ab(&across, &across, &tmp);
    }
    if (fall_speed_max < vec_length(&along)) {
        vec_scale(&along, &along, 1.0f - damping);
        vec_set_length(&tmp, &along, braking);
        vec_sub_ab(&along, &along, &tmp);
    }
    vec_add_ab(velocity, &along, &across);
    center = *pos;
    center.z += center_height;
    vec_add_ab(&next, &center, velocity);
    if (coll_sphere_push(&next, 2, owner, radius + vidcomic_collision_margin) != 0) {
        moby = coll_result->moby;
        extra = 0;
        grounded = 0;
        if (moby != 0) {
            u8 *o2 = 0;
            if (moby_is_vidcomic_platform(moby) == 0) {
                return;
            }
            if (platform_box_edge_point(moby, &tmp, &center, radius + vidcomic_collision_margin) == 0) {
                return;
            }
            if (moby->mode_flags & 0x20) {
                o2 = ((VidcomicBodyMoveVars *)moby->pvar)->unk_08;
            }
            if (o2 != 0 && vec_length(o2 + 0x10) > 0.0f) {
                vec_add_ab(&next, &next, o2 + 0x10);
                grounded = 1;
            }
        }
        if (!(vec_distance(&coll_hit_point_vidcomic_l31, &next) <= radius) && grounded == 0) {
            goto done;
        }
        vec_sub_ab(&s50, &next, &coll_hit_point_vidcomic_l31);
        vec_set_length(&s50, &s50, 1.0f);
        vec_set_length(&s50, &s50, radius);
        vec_add_ab(&next, &s50, &coll_hit_point_vidcomic_l31);
    }
done:
    vec_sub_ab(&delta, &next, &center);
    vec_add_ab(pos, &delta, pos);
    center = next;
}
/* localdecomp:end func_L31_00347938 */
