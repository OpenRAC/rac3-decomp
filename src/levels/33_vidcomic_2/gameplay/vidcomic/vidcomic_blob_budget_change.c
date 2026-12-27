#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_2.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vidcomic_2_records.h"

extern u8 *cuboid_table_base_vidcomic;
extern s32 vidcomic_blob_budget_change(s32, s32, s32);
extern f32 vidcomic_blob_goal_x(void *);
extern void vidcomic_blob_pick_wander_target(void *);
s32 vidcomic_faces_left(struct Moby *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 rand_range(f32, f32);
extern f32 lerp(f32, f32, f32);

/* localdecomp:start func_L33_00352760 */
extern s32 vidcomic_blob_weight_total;
extern s32 vidcomic_blob_weight_limit;

/* Adds or takes away a splitting blob's weight (1 small to 3 large, from its class) in the
   running total. Returns 0 without changing it when adding would pass the limit (unless forced)
   or removing would go below zero. */
s32 vidcomic_blob_budget_change(s32 add, s32 weight, s32 force) {
    /* The argument arrives as a class id. */
    weight -= 0x175E;
    if (add) {
        if (vidcomic_blob_weight_limit < vidcomic_blob_weight_total + weight && !force) {
            return 0;
        }
        vidcomic_blob_weight_total += weight;
    } else {
        if (vidcomic_blob_weight_total - weight < 0) {
            return 0;
        }
        vidcomic_blob_weight_total -= weight;
    }
    return 1;
}
/* localdecomp:end func_L33_00352760 */

/* localdecomp:start func_L33_003527C0 */
extern f32 vidcomic_blob_half_width[3] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDB18, 8");
extern f32 vidcomic_blob_goal_ray_height __attribute__((section(".sdata")));
extern u8 vidcomic_spitter_coll_result[];

/* Returns the x a blob should head for: its target x, or a point just short of another blob that
   is in the way. */
f32 vidcomic_blob_goal_x(void *arg) {
    struct Moby *moby = arg;
    struct VidcomicBlobVars *pvars = moby->pvar;
    vu0_v4 from;
    vu0_v4 to;
    f32 half_width;
    f32 back;
    f32 x;
    f32 other_half_width;
    struct VidcomicBlobGoalXCollision *collision;
    struct Moby *hit_moby;
    s16 hit_class;

    from = *(vu0_v4 *)&moby->position;
    half_width = vidcomic_blob_half_width[0x1761 - moby->oclass];
    x = from.x;
    if (pvars->edge.x < moby->position.x) {
        back = -half_width;
        x += back;
    } else {
        x += half_width;
    }
    from.x = x;
    from.z += vidcomic_blob_goal_ray_height;
    to = from;
    to.x = pvars->edge.x;
    if (coll_line(&from, &to, 1, moby, 0)) {
        collision = vidcomic_spitter_coll_result;
        hit_moby = collision->hit_moby;
        if (hit_moby != 0) {
            if ((u32)((u16)hit_moby->oclass - 0x175F) < 3) {
                hit_class = hit_moby->oclass;
                other_half_width = vidcomic_blob_half_width[0x1761 - hit_class];
                if (collision->unk_20 < moby->position.x) {
                    return hit_moby->position.x + other_half_width + half_width;
                } else {
                    return hit_moby->position.x - other_half_width - half_width;
                }
            }
        }
    }
    return pvars->edge.x;
}
/* localdecomp:end func_L33_003527C0 */

/* localdecomp:start func_L33_00352908 */
extern s32 vidcomic_faces_left(struct Moby *p);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 vidcomic_blob_wander_distance;
__asm__(".extern D_L33_001DDB3C, 4");

/* Picks a blob's next wander target: a fixed distance ahead when it has no patrol cuboid, else a
   random x between it and the cuboid's edge in the direction it faces. */
void vidcomic_blob_pick_wander_target(void *arg) {
    struct Moby *moby = arg;
    struct VidcomicBlobVars *pvars = moby->pvar;
    f32 bounds[4];
    f32 edge;
    f32 target_x;
    f32 from_x;
    f32 to_x;
    f32 fraction;

    *(vu0_v4 *)&pvars->edge = *(vu0_v4 *)&moby->position;
    if (pvars->unk_A4 == -1) {
        edge = pvars->edge.x;
        if (vidcomic_faces_left(moby)) {
            target_x = edge - vidcomic_blob_wander_distance;
        } else {
            target_x = edge + vidcomic_blob_wander_distance;
        }
    } else {
        cuboid_xz_bounds(pvars->unk_A4 * 0x80 + cuboid_table_base_vidcomic, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
        if (vidcomic_faces_left(moby)) {
            edge = bounds[0];
            fraction = rand_range(0.2f, 0.4f);
            to_x = moby->position.x;
            from_x = edge;
        } else {
            edge = bounds[1];
            fraction = rand_range(0.6f, 0.8f);
            from_x = moby->position.x;
            to_x = edge;
        }
        target_x = lerp(from_x, to_x, fraction);
    }
    pvars->edge.x = target_x;
}
/* localdecomp:end func_L33_00352908 */
