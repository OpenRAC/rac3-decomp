#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_005B5558 */
#include "vu0.h"



extern struct CollResult coll_result;

extern void ground_height_under(s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void func_0013D528(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);

/* Moves from pos towards np with collision: rejects steps that climb or drop more than maxh,
   slides along walls hit by a line test and, unless flag 2 is set, pushes a sphere of the given
   radius out of the world. Writes the resulting x and y to pos and returns 1 if nothing blocked
   the move. Flag 1 allows drops; dz is the height above the feet used for the tests. */
s32 move_with_collision_mp(struct Moby *moby, vu0_v4 *pos, vu0_v4 *new_pos, s32 flags, f32 height, f32 radius, f32 max_step, f32 max_slope) {
    vu0_v4 delta;
    vu0_v4 t;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 up;
    struct CollResult *hit;
    s32 unblocked = 1;
    s32 i;
    f32 ground_z;
    f32 old_z;
    f32 step;
    f32 lift;
    s32 mask_flag = flags & 2;
    s32 down;

    new_pos->z += height;
    ground_z = ((f32 (*)(void *))ground_height_under)(new_pos);
    new_pos->z -= height;
    old_z = pos->z;
    if (fabs_asm(ground_z - old_z) > max_step) {
        down = !(flags & 1);
        if ((down && ground_z < old_z) || old_z < ground_z) {
            *new_pos = *pos;
            unblocked = 0;
        }
    }

    vec_sub_ba(&delta, new_pos, pos);
    vec_set_length(&t, &delta, radius * 1.2f);
    *(vu0_q *)&up = 0;
    up.z = height;
    vec_add_ab(&a, pos, &up);
    vec_add_ab(&b, &a, &t);
    if (unblocked && coll_line(&a, &b, mask_flag | 0x24, moby, 0)) {
        hit = &coll_result;
        if (hit->surface > 0) {
            if (max_slope <= fast_atan2(hit->normal.z, vec_length_xy(&hit->normal))) {
                hit->normal.z = 0.0f;
                func_0013D528(&hit->normal, &hit->normal);
                step = -delta.x * hit->normal.x - delta.y * hit->normal.y;
                if (step > 0.0f) {
                    unblocked = 0;
                    vec_scale(&hit->normal, &hit->normal, step);
                    vec_add_ba(&delta, &delta, &hit->normal);
                }
            }
            vec_add_ab(new_pos, pos, &delta);
        }
    }

    if (!(flags & 2)) {
        lift = height + radius;
        for (i = 0; i < 6; i++) {
            vu0_v4 p = *new_pos;
            p.z += lift;
            if (coll_sphere_push(&p, radius, 0x24, moby)) {
                f32 tilt = fast_atan2(vec_distance_xy(new_pos, &coll_result.pos), coll_result.pos.z - new_pos->z);
                if (coll_result.moby != 0 || max_slope < tilt) {
                    *new_pos = coll_result.corrected;
                    unblocked = 0;
                    new_pos->z -= lift;
                }
            } else {
                break;
            }
        }
    }

    new_pos->z += height;
    ground_z = ((f32 (*)(void *))ground_height_under)(new_pos);
    new_pos->z -= height;
    old_z = pos->z;
    if (fabs_asm(ground_z - old_z) > max_step) {
        down = !(flags & 1);
        if ((down && ground_z < old_z) || old_z < ground_z) {
            *new_pos = *pos;
            unblocked = 0;
        }
    }
    pos->x = new_pos->x;
    pos->y = new_pos->y;
    return unblocked;
}
/* localdecomp:end func_L39_005B5558 */
