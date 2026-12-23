#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct SquadOffsetVars {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} SquadOffsetVars;

/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 vec_distance(void *, void *);

/* localdecomp:start func_L39_00558118 */
typedef struct { u8 p0[0x2E4]; f32 w2E4; } SteerApartMemberVars;
typedef struct { u8 p0[0x10]; f32 x; f32 y; u8 p1[0x50]; SteerApartMemberVars *sub; u8 p2[0x3E]; s16 id; } SteerApartMoby;
typedef struct { s32 n; u8 p0[0xC]; SteerApartMoby *list[1]; } SteerApartVars;
typedef struct { u8 p0[0x68]; SteerApartVars *l; } SteerApartGroupMoby;
extern f32 squad_ranger_min_separation;
__asm__(".extern D_L39_0024B300, 4");
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 angle_add(f32, f32);
/* For a group of class 0x109F mobys whose first two are closer than `squad_ranger_min_separation`, turns each
   one that is heading towards the other aside: by 90 degrees, or by 120 when very close,
   choosing the side nearer its current heading. */
void squad_steer_apart(SteerApartGroupMoby *group_moby) {
    SteerApartVars *group = group_moby->l;
    s32 count = group->n;
    s32 i;
    f32 dist;
    f32 to_other;
    f32 left;
    f32 right;
    SteerApartMemberVars *pvars;
    if (count < 2) return;
    for (i = 0; i < count; i++) {
        if (group->list[i]->id != 0x109F) return;
    }
    dist = vec_distance(&group->list[0]->x, &group->list[1]->x);
    if (!(dist < squad_ranger_min_separation)) return;

    to_other = fast_atan2(group->list[1]->x - group->list[0]->x, group->list[1]->y - group->list[0]->y);
    pvars = group->list[0]->sub;
    if (angle_between(to_other, pvars->w2E4) < 1.5707964f) {
        if (squad_ranger_min_separation / 1.5f < dist) {
            left = angle_add(to_other, 1.5707964f);
            right = angle_add(to_other, -1.5707964f);
            if (angle_between(left, pvars->w2E4) > angle_between(right, pvars->w2E4)) pvars->w2E4 = right;
            else pvars->w2E4 = left;
        } else {
            left = angle_add(to_other, 2.0943952f);
            right = angle_add(to_other, -2.0943952f);
            if (angle_between(left, pvars->w2E4) > angle_between(right, pvars->w2E4)) pvars->w2E4 = right;
            else pvars->w2E4 = left;
        }
    }

    to_other = fast_atan2(group->list[0]->x - group->list[1]->x, group->list[0]->y - group->list[1]->y);
    pvars = group->list[1]->sub;
    if (angle_between(to_other, pvars->w2E4) < 1.5707964f) {
        if (squad_ranger_min_separation / 1.5f < dist) {
            left = angle_add(to_other, 1.5707964f);
            right = angle_add(to_other, -1.5707964f);
            if (angle_between(left, pvars->w2E4) > angle_between(right, pvars->w2E4)) pvars->w2E4 = right;
            else pvars->w2E4 = left;
        } else {
            left = angle_add(to_other, 2.0943952f);
            right = angle_add(to_other, -2.0943952f);
            if (angle_between(left, pvars->w2E4) > angle_between(right, pvars->w2E4)) pvars->w2E4 = right;
            else pvars->w2E4 = left;
        }
    }
}
/* localdecomp:end func_L39_00558118 */

/* localdecomp:start func_L39_00558438 */
struct JoinCandidateMoby;
typedef struct { u8 p0[0x270]; struct JoinCandidateMoby *owner; } JoinMemberVars;
typedef struct JoinCandidateMoby { u8 p0[0x68]; JoinMemberVars *sub; u8 p1[0x3E]; s16 id; } JoinCandidateMoby;
typedef struct { s32 n; u8 p0[0xC]; JoinCandidateMoby *list[1]; } JoinGroupVars;
typedef struct { u8 p0[0x68]; JoinGroupVars *l; } JoinGroupMoby;
extern s32 squad_steer_class_listed(s32);
/* Returns whether a moby may join the group: its class must be in the accepted table, and for
   classes 0x109D to 0x109F it must not already be a member; a 0x109E is also refused when a
   0x109F member already names it as owner. The second argument is unused. */
s32 squad_can_add_member(JoinGroupMoby *group_moby, s32 a1, JoinCandidateMoby *candidate_moby) {
    s32 class_id = candidate_moby->id;
    JoinGroupVars *group = group_moby->l;
    s32 i;
    if (!squad_steer_class_listed(class_id)) return 0;
    if (class_id == 0x109D || class_id == 0x109F || class_id == 0x109E) {
        for (i = 0; i < group->n; i++) {
            JoinCandidateMoby *member = group->list[i];
            if (member == candidate_moby) return 0;
            if (candidate_moby->id == 0x109E && member->id == 0x109F && member->sub->owner == candidate_moby) return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00558438 */
