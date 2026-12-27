#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_save_position.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"


/* declared by functions of L01_0045B538.c, which this file was cut from */
extern void walker_restore_position(struct Moby *, struct WalkerRecord *);

/* localdecomp:start func_L01_0045B8D8 */
extern vu0_q walker_saved_position[] __attribute__((section(".sdata")));

/* Saves the moby's position so that walker_restore_position can undo this frame's step. */
void walker_save_position(struct Moby *moby, struct WalkerRecord *walker) {
    walker_saved_position[0] = *(vu0_q *)&moby->position;
}
/* localdecomp:end func_L01_0045B8D8 */

/* localdecomp:start func_L01_0045B8F0 */

/* Puts the moby back at the position saved by walker_save_position. */
void walker_restore_position(struct Moby *moby, struct WalkerRecord *walker) {
    *(vu0_q *)&moby->position = walker_saved_position[0];
}
/* localdecomp:end func_L01_0045B8F0 */

/* localdecomp:start func_L01_0045B908 */
extern int moby_carry_pose(struct Moby *a, int b, u8 *c, u8 *d, u8 *e, u8 *f);

/* Carries the moby along with the moving moby it stands on, if any, and flags the walker when it
   was carried. */
void check_moby_ground_mover(struct Moby *moby, struct WalkerRecord *walker)
{
    int ground_moby = walker->ground_moby;
    if (ground_moby != 0) {
        if (moby_carry_pose(moby, ground_moby, &moby->position, &moby->rotation, &moby->position, &moby->rotation) != 0) {
            walker->status |= 0x40;
        }
    }
}
/* localdecomp:end func_L01_0045B908 */

/* localdecomp:start func_L01_0045B958 */
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ struct WalkerRecord *target;
} MobyWalkerLink;
/* from rac4-decomp's func_00142220 */
/* Returns the moby's walker block, the pointer at pvar +0x1C. */
struct WalkerRecord *moby_get_walker(struct Moby *moby) {
    return (*(MobyWalkerLink **)&moby->pvar)->target;
}
/* localdecomp:end func_L01_0045B958 */

/* localdecomp:start func_L01_0045B968 */
#include "vu0.h"

extern struct CollResult coll_result;
extern vu0_v4 coll_resolved_position;
extern void vec_set_length(f32 *, f32 *, f32);
extern s32 coll_sphere_push(f32 *, s32, struct Moby *, f32);


/* One collision pass for a walker: tests a sphere above the moby (offset along its forward axis
   if set), and if it touches something records the contact and pushes the moby out. Returns
   whether it did. */
s32 walker_collide_sphere(struct Moby *moby, struct WalkerRecord *walker) {
    vu0_v4 center;
    vu0_v4 offset;
    vu0_v4 forward;

    if (walker->flags & 0x400) {
        vec_set_length(&offset.x, &moby->matrix[2].x, walker->clearance + walker->radius);
    } else {
        qzero(&offset);
        offset.z = walker->clearance + walker->radius;
    }
    if (walker->forward_offset != 0.0f) {
        vec_set_length(&forward.x, &moby->matrix[0].x, walker->forward_offset);
        vec_add_ab(&offset, &offset, &forward);
    }
    vec_add_ba(&center, &moby->position, &offset);
    if (coll_sphere_push(&center.x, (walker->flags & 2) ? 6 : 4, moby, walker->radius)) {
        struct CollResult *hit = &coll_result;
        walker->contact_moby = hit->moby;
        walker->contact = hit->pos;
        if (hit->moby != 0 && hit->surface < 0 && hit->corrected.z > center.z) {
            hit->corrected.z = center.z;
        }
        center = coll_resolved_position;
        vec_sub_ab(&moby->position, &center, &offset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045B968 */

/* localdecomp:start func_L01_0045BAC0 */
#include "vu0.h"
extern s32 spline_wall_push_xy(s32, f32, u8 *, f32 *);
/* Keeps a walker off the edges of its boundary shape: when pushed, records the push as the
   contact, sets status 0x10 and returns 1. */
s32 walker_collide_boundary(struct Moby *moby, struct WalkerRecord *walker) {
    vu0_v4 old_position;
    if (walker->boundary_path == -1) {
        return 0;
    }
    if (walker->state & 1) {
        return 0;
    }
    old_position = moby->position;
    if (spline_wall_push_xy(walker->boundary_path, walker->radius, (u8 *)&old_position, &moby->position.x) == 0) {
        return 0;
    }
    vec_sub_ba(&walker->contact, &old_position, &moby->position);
    vec_set_length(&walker->contact.x, &walker->contact.x, walker->radius);
    walker->status |= 16;
    return 1;
}
/* localdecomp:end func_L01_0045BAC0 */
