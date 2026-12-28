#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 vec_distance(void *, void *);

/* localdecomp:start func_L39_00558118 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x2E4];
    /* 0x2E4 */ f32 angle_b;
} SteerApartMemberVars;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 p0[0xC];
    /* 0x10 */ struct Moby *list[1];
} SteerApartVars;
extern f32 squad_ranger_min_separation;
__asm__(".extern D_L39_0024B300, 4");
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
/* For a group of class 0x109F mobys whose first two are closer than `squad_ranger_min_separation`, turns each
   one that is heading towards the other aside: by 90 degrees, or by 120 when very close,
   choosing the side nearer its current heading. */
void squad_steer_apart(struct Moby *group_moby) {
    SteerApartVars *group = group_moby->pvar;
    s32 count = group->count;
    s32 i;
    f32 dist;
    f32 to_other;
    f32 left;
    f32 right;
    SteerApartMemberVars *pvars;
    if (count < 2) return;
    for (i = 0; i < count; i++) {
        if (group->list[i]->oclass != 0x109F) return;
    }
    dist = vec_distance(&group->list[0]->position.x, &group->list[1]->position.x);
    if (dist < squad_ranger_min_separation) {

        to_other = fast_atan2(group->list[1]->position.x - group->list[0]->position.x, group->list[1]->position.y - group->list[0]->position.y);
        pvars = group->list[0]->pvar;
        if (angle_between(to_other, pvars->angle_b) < DEG_TO_RAD(90.0f)) {
            if (squad_ranger_min_separation / 1.5f < dist) {
                left = angle_add(to_other, DEG_TO_RAD(90.0f));
                right = angle_add(to_other, -DEG_TO_RAD(90.0f));
                if (angle_between(left, pvars->angle_b) > angle_between(right, pvars->angle_b)) pvars->angle_b = right;
                else pvars->angle_b = left;
            } else {
                left = angle_add(to_other, DEG_TO_RAD(120.0f));
                right = angle_add(to_other, -DEG_TO_RAD(120.0f));
                if (angle_between(left, pvars->angle_b) > angle_between(right, pvars->angle_b)) pvars->angle_b = right;
                else pvars->angle_b = left;
            }
        }

        to_other = fast_atan2(group->list[0]->position.x - group->list[1]->position.x, group->list[0]->position.y - group->list[1]->position.y);
        pvars = group->list[1]->pvar;
        if (angle_between(to_other, pvars->angle_b) < DEG_TO_RAD(90.0f)) {
            if (squad_ranger_min_separation / 1.5f < dist) {
                left = angle_add(to_other, DEG_TO_RAD(90.0f));
                right = angle_add(to_other, -DEG_TO_RAD(90.0f));
                if (angle_between(left, pvars->angle_b) > angle_between(right, pvars->angle_b)) pvars->angle_b = right;
                else pvars->angle_b = left;
            } else {
                left = angle_add(to_other, DEG_TO_RAD(120.0f));
                right = angle_add(to_other, -DEG_TO_RAD(120.0f));
                if (angle_between(left, pvars->angle_b) > angle_between(right, pvars->angle_b)) pvars->angle_b = right;
                else pvars->angle_b = left;
            }
        }
    }
}
/* localdecomp:end func_L39_00558118 */

/* localdecomp:start func_L39_00558438 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x270];
    /* 0x270 */ struct Moby *owner;
} JoinMemberVars;
extern s32 squad_steer_class_listed(s32);
/* Returns whether a moby may join the group: its class must be in the accepted table, and for
   classes 0x109D to 0x109F it must not already be a member; a 0x109E is also refused when a
   0x109F member already names it as owner. The second argument is unused. */
s32 squad_can_add_member(struct Moby *group_moby, s32 a1, struct Moby *candidate_moby) {
    s32 class_id = candidate_moby->oclass;
    SteerApartVars *group = group_moby->pvar;
    s32 i;
    if (!squad_steer_class_listed(class_id)) return 0;
    if (class_id == 0x109D || class_id == 0x109F || class_id == 0x109E) {
        for (i = 0; i < group->count; i++) {
            struct Moby *member = group->list[i];
            if (member == candidate_moby) return 0;
            if (candidate_moby->oclass == 0x109E && member->oclass == 0x109F && ((JoinMemberVars *)member->pvar)->owner == candidate_moby) return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00558438 */
