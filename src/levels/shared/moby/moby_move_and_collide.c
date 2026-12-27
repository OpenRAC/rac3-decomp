#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L40_00482190 */
#include "vu0.h"

extern vu0_v4 coll_line_hit_point;
extern vu0_v4 coll_probe_result_point_l40;
extern u8 coll_result[];

extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);


/*
 * Moves an object by a movement vector and resolves collisions: a line test ahead of the move, up
 * to 6 sphere pushes (radius, raised by height), and a ground line test below it that lifts it by
 * 0.3 of the gap. Fills the movement with what really happened. flags bit 0 selects the collision
 * mask (flags << 1 & 0x20).
 * @param object the moby (position).
 * @param movement the wanted move; replaced by the real one.
 * @param flags collision flags.
 * @param height the height of the body's centre above its feet.
 * @param radius the body radius.
 * @param offset the ground offset of the feet.
 * @return bit 0 hit a wall, bit 1 on the ground, bit 2 on a steep slope.
 */
s32 moby_move_and_collide(struct Moby *object, f32 *movement, s32 flags, f32 height, f32 radius, f32 offset) {
    vu0_v4 previous;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 scaled;
    s32 mask = (flags << 1) & 0x20;
    s32 result = 0;
    s32 retries;
    f32 base;
    struct CollResult *hit;

    previous = object->position;
    vec_add_ab(&object->position, &object->position, movement);
    if (radius < vec_length(movement)) {
        from = previous;
        from.z += height;
        vec_set_length(&scaled, movement, radius);
        vec_add_ab(&to, &scaled, &object->position);
        to.z += height;
        if (coll_line(&from, &to, mask, object, 0)) {
            vec_sub_ba(&object->position, &coll_line_hit_point, &scaled);
            result = 1;
            object->position.z -= height;
        }
    }
    for (retries = 0; retries < 6; retries++) {
        from = object->position;
        from.z += height;
        if (coll_sphere_push(&from, radius, mask | 4, object)) {
            object->position = coll_probe_result_point_l40;
            result |= 1;
            object->position.z -= height;
            continue;
        }
        break;
    }
    base = object->position.z - offset;
    from = object->position;
    to = object->position;
    from.z += height;
    to.z = base - 0.05f;
    if (coll_line(&from, &to, mask | 2, object, 0)) {
        hit = coll_result;
        if (hit->surface > 0) {
            result |= 2;
            if (fast_atan2(hit->normal.z, vec_length_xy(&hit->normal)) > 0.5f)
                result |= 4;
            if (base < hit->pos.z)
                object->position.z += (hit->pos.z - base) * 0.3f;
        }
    }
    vec_sub_ab(movement, &object->position, &previous);
    return result;
}
/* localdecomp:end func_L40_00482190 */

LINKER_REMNANT("asm/levels", func_L40_00482418);
