#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003D5008 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern void moby_update_bounds(void *);
extern void petal_lift_reset(struct Moby *);


/* On the first frame (state 0) spawns the five segment mobys (class 0x1C24) in a ring of radius
   6 around the moby, then resets the mechanism. */
void petal_lift_init(struct Moby *moby) {
    struct PetalLiftL07Vars *pvars;
    struct Moby *segment;
    struct PetalLift2Vars *segment_pvars;
    s32 i;
    f32 angle;
    vu0_v4 offset;

    if (moby->state != 0) {
        return;
    }
    pvars = moby->pvar;
    angle = 0.0f;
    for (i = 0; i < 5; i++) {
        segment = moby_spawn(0x1C24, 0x80);
        if (segment != 0) {
            segment->in_view = 1;
            segment->draw_dist = moby->draw_dist;
            segment->update_dist = moby->update_dist;
            segment->light = moby->light;
            offset.x = fast_cos(angle) * 6.0f;
            offset.y = fast_sin(angle) * 6.0f;
            offset.z = 0.0f;
            vec_add_ab(&segment->position, &moby->position, &offset);
            segment->mode_flags |= 0x20;
            segment->rotation.z = angle;
            segment->bangles = 3;
            segment_pvars = segment->pvar;
            segment_pvars->unk_08 = segment_pvars->unk_30;
            moby_update_bounds(segment);
        }
        ((u8 **)&pvars->unk_09[7])[i] = segment;
        angle = angle_add(angle, 1.2566371f);
    }
    moby->mode_flags |= 0x41;
    pvars->unk_04 = petal_lift_reset;
    petal_lift_reset(moby);
}
/* localdecomp:end func_L07_003D5008 */

/* localdecomp:start func_L07_003D5170 */
extern void petal_lift_pose(struct Moby *);
extern void moby_set_triggered(u8 *, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern u8 *annihilation_moby_base[];

/* Resets the mechanism: progress 0, segments posed, the linked moby switched off, requested
   stage 1 and state 1. */
void petal_lift_reset(struct Moby *moby) {
    struct PetalLiftL07Vars *pvars = moby->pvar;
    s32 link_index;
    u8 *moby_table;
    pvars->unk_28 = 0;
    petal_lift_pose(moby);
    link_index = pvars->link_index;
    moby_table = annihilation_moby_base[0];
    moby_set_triggered(moby_table + (link_index << 8), 0);
    pvars->unk_08 = 1;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003D5170 */

/* localdecomp:start func_L07_003D51D8 */
extern f32 cosine_ease(f32, f32, f32);


/* Poses the mechanism from pvars progress. The first unit of progress swings the five segments
   (hiding them past 0.76) and the second raises the linked moby from 3.5 below to 3 above this
   one. */
void petal_lift_pose(struct Moby *moby) {
    struct PetalLiftVars *pvars = moby->pvar;
    f32 progress = pvars->progress;
    f32 swing;
    f32 raise;
    f32 angle;
    f32 swing_angle;
    s32 i;

    if (progress < 1.0f) {
        swing = progress;
        raise = 0.0f;
    } else {
        swing = 1.0f;
        raise = progress - swing;
    }
    swing_angle = cosine_ease(0.0f, -DEG_TO_RAD(85.0f), swing);
    angle = 0.0f;
    for (i = 0; i < 5; i++) {
        struct PetalLiftPoseSegment *segment = ((u8 **)&pvars->unk_09[7])[i];

        segment->angle = angle_add(angle, swing_angle);
        if (swing < 0.76f) {
            segment->unk_31 = 1;
            segment->unk_34 &= ~1;
            if (swing < 0.39f) {
                segment->unk_7C = 3;
            } else if (swing < 0.55f) {
                segment->unk_7C = 1;
            } else {
                segment->unk_7C = 0;
            }
        } else {
            segment->unk_31 = 0;
            segment->unk_34 |= 1;
        }
        angle = angle_add(angle, 1.2566371f);
    }
    ((struct Moby *)(annihilation_moby_base[0] + (pvars->index << 8)))->position.z =
        moby->position.z + cosine_ease(-3.5f, 3.0f, raise);
}
/* localdecomp:end func_L07_003D51D8 */
