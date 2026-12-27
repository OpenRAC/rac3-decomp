#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_gravity_collide_sphere.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_0045CCD8 */
#include "vu0.h"
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern u8 coll_result_0045CCD8[];

/* One collision pass for a walker whose up axis follows the moby's matrix: tests its body
   sphere, and on a touch records the contact and pushes the moby out. Returns whether it did. */
s32 walker_gravity_collide_sphere(struct Moby *moby, struct WalkerRecord *walker) {
    f32 center[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 local_offset[4] __attribute__((aligned(16)));
    struct CollResult *hit;

    *(vu0_q *)local_offset = 0;
    local_offset[2] = walker->clearance + walker->radius;
    *(vu0_q *)offset = *(vu0_q *)local_offset;
    vec_rotate_by_matrix(offset, offset, moby->matrix);
    vec_add_ba(center, &moby->position, offset);
    if (coll_sphere_push(center, walker->flags & 2, moby, walker->radius) != 0) {
        hit = coll_result_0045CCD8;
        walker->contact_moby = (s32)hit->moby;
        walker->contact = hit->pos;
        *(vu0_q *)center = *(vu0_q *)&hit->corrected;
        vec_sub_ab(&moby->position, center, offset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045CCD8 */

/* localdecomp:start func_L01_0045CDA0 */
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(f32, void *, void *);
extern s32 coll_line(void *, void *, s32, struct Moby *, s32);
extern f32 gravity_height_at(void *);
extern u8 coll_result_0045CDA0[];

/* Probes the ground along the local up direction, from step-up above to step-down below the
   moby, and records its gravity height, moby and normal. */
void walker_gravity_probe_ground(struct Moby *moby, struct WalkerRecord *walker) {
    f32 up[4] __attribute__((aligned(16)));
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    struct CollResult *hit;

    gravity_direction(&moby->position, up, 1);
    vec_set_length(walker->step_up + 0.1f, top, up);
    vec_set_length(-walker->step_down - 0.1f, bottom, up);
    vec_add_ba(top, top, &moby->position);
    vec_add_ba(bottom, bottom, &moby->position);
    if (coll_line(top, bottom, 0, moby, 0) != 0) {
        walker->ground_z = gravity_height_at(coll_result_0045CDA0 + 0x20);
        hit = coll_result_0045CDA0;
        walker->ground_moby = (s32)hit->moby;
        walker->ground_surface = hit->surface;
        walker->ground_material = -1;
        vec_set_length(1.0f, &walker->ground_normal, &hit->normal);
    } else {
        *(s32 *)&walker->ground_z = 0;
        walker->ground_material = -1;
        walker->ground_moby = 0;
        walker->ground_surface = 0;
        qzero(&walker->ground_normal);
    }
}
/* localdecomp:end func_L01_0045CDA0 */
