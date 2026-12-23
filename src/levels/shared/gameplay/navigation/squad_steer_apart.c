#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 func_0038CF00(void *, void *);

/* localdecomp:start func_L39_00558118 */
typedef struct { u8 p0[0x2E4]; f32 w2E4; } S_00558118;
typedef struct { u8 p0[0x10]; f32 x; f32 y; u8 p1[0x50]; S_00558118 *sub; u8 p2[0x3E]; s16 id; } O_00558118;
typedef struct { s32 n; u8 p0[0xC]; O_00558118 *list[1]; } L_00558118;
typedef struct { u8 p0[0x68]; L_00558118 *l; } M_00558118;
extern f32 D_L39_0024B300;
__asm__(".extern D_L39_0024B300, 4");
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038DAB8(f32, f32);
/* For a group of class 0x109F mobys whose first two are closer than D_L39_0024B300, turns each
   one that is heading towards the other aside: by 90 degrees, or by 120 when very close,
   choosing the side nearer its current heading. */
void func_L39_00558118(M_00558118 *group_moby) {
    L_00558118 *group = group_moby->l;
    s32 count = group->n;
    s32 i;
    f32 dist;
    f32 to_other;
    f32 left;
    f32 right;
    S_00558118 *pvars;
    if (count < 2) return;
    for (i = 0; i < count; i++) {
        if (group->list[i]->id != 0x109F) return;
    }
    dist = func_0038CF00(&group->list[0]->x, &group->list[1]->x);
    if (!(dist < D_L39_0024B300)) return;

    to_other = func_0038D160(group->list[1]->x - group->list[0]->x, group->list[1]->y - group->list[0]->y);
    pvars = group->list[0]->sub;
    if (func_0038DBA0(to_other, pvars->w2E4) < 1.5707964f) {
        if (D_L39_0024B300 / 1.5f < dist) {
            left = func_0038DAB8(to_other, 1.5707964f);
            right = func_0038DAB8(to_other, -1.5707964f);
            if (func_0038DBA0(left, pvars->w2E4) > func_0038DBA0(right, pvars->w2E4)) pvars->w2E4 = right;
            else pvars->w2E4 = left;
        } else {
            left = func_0038DAB8(to_other, 2.0943952f);
            right = func_0038DAB8(to_other, -2.0943952f);
            if (func_0038DBA0(left, pvars->w2E4) > func_0038DBA0(right, pvars->w2E4)) pvars->w2E4 = right;
            else pvars->w2E4 = left;
        }
    }

    to_other = func_0038D160(group->list[0]->x - group->list[1]->x, group->list[0]->y - group->list[1]->y);
    pvars = group->list[1]->sub;
    if (func_0038DBA0(to_other, pvars->w2E4) < 1.5707964f) {
        if (D_L39_0024B300 / 1.5f < dist) {
            left = func_0038DAB8(to_other, 1.5707964f);
            right = func_0038DAB8(to_other, -1.5707964f);
            if (func_0038DBA0(left, pvars->w2E4) > func_0038DBA0(right, pvars->w2E4)) pvars->w2E4 = right;
            else pvars->w2E4 = left;
        } else {
            left = func_0038DAB8(to_other, 2.0943952f);
            right = func_0038DAB8(to_other, -2.0943952f);
            if (func_0038DBA0(left, pvars->w2E4) > func_0038DBA0(right, pvars->w2E4)) pvars->w2E4 = right;
            else pvars->w2E4 = left;
        }
    }
}
/* localdecomp:end func_L39_00558118 */

/* localdecomp:start func_L39_00558438 */
struct O_00558438;
typedef struct { u8 p0[0x270]; struct O_00558438 *owner; } S_00558438;
typedef struct O_00558438 { u8 p0[0x68]; S_00558438 *sub; u8 p1[0x3E]; s16 id; } O_00558438;
typedef struct { s32 n; u8 p0[0xC]; O_00558438 *list[1]; } L_00558438;
typedef struct { u8 p0[0x68]; L_00558438 *l; } M_00558438;
extern s32 func_L39_00557E18(s32);
/* Returns whether a moby may join the group: its class must be in the accepted table, and for
   classes 0x109D to 0x109F it must not already be a member; a 0x109E is also refused when a
   0x109F member already names it as owner. The second argument is unused. */
s32 func_L39_00558438(M_00558438 *group_moby, s32 a1, O_00558438 *candidate_moby) {
    s32 class_id = candidate_moby->id;
    L_00558438 *group = group_moby->l;
    s32 i;
    if (!func_L39_00557E18(class_id)) return 0;
    if (class_id == 0x109D || class_id == 0x109F || class_id == 0x109E) {
        for (i = 0; i < group->n; i++) {
            O_00558438 *member = group->list[i];
            if (member == candidate_moby) return 0;
            if (candidate_moby->id == 0x109E && member->id == 0x109F && member->sub->owner == candidate_moby) return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00558438 */
