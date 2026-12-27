#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L39_00557E48 */
extern u8 *mp_moby_list_head;
__asm__(".extern D_L39_0024BF68, 16");
extern f32 vec_distance(void *, void *);
/* Returns the moby of class 0x166F nearest to the given moby, searching the list at
   `mp_moby_list_head`, or 0 if none is within 9999. */
void *find_nearest_class_166f_moby(struct Moby *moby) {
    u8 *best = 0;
    struct Moby *other;
    f32 best_dist = 9999.0f;
    f32 dist;
    for (other = mp_moby_list_head; other != 0; other = other->next) {
        if (other->oclass == 0x166F) {
            dist = vec_distance(&moby->position, &other->position);
            if (dist < best_dist) {
                best_dist = dist;
                best = other;
            }
        }
    }
    return best;
}
/* localdecomp:end func_L39_00557E48 */

/* localdecomp:start func_L39_00557EF0 */
extern s32 unit_group_find(s32 a0);
extern u8 *unit_group_next(u8 *a0, s32 *a1);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ struct Moby *member;
} FindNearestClass166fMobyItem;

typedef struct {
    /* 0x00 */ s32 unk_00;
} CollectedMemberUidRef;
typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 unk_70[1];
} UidRecordVars;
typedef struct {
    /* 0x000 */ u8 unk_00[0x2AC];
    /* 0x2AC */ s32 group_id;
    /* 0x2B0 */ u8 p1[0x4C];
    /* 0x2FC */ s32 member_count;
    /* 0x300 */ u8 p2[0x10];
    /* 0x310 */ struct Moby *members[1];
} CollectingSquadVars;
/* Rebuilds the moby's member list from the members of its group (pvars +0x2AC). Unless the
   second argument is set, also copies each member's UID into the pvars of the nearest class
   0x166F moby. */
void squad_collect_members(struct Moby *moby, s32 skip_record) {
    CollectingSquadVars *pvars = moby->pvar;
    struct Moby *record;
    u8 *group;
    FindNearestClass166fMobyItem *item;
    struct Moby *member;
    s32 i;
    s32 n = 0;
    pvars->member_count = 0;
    record = find_nearest_class_166f_moby(moby);
    group = unit_group_find(pvars->group_id);
    for (i = 0; (item = unit_group_next(group, &i)) != 0 && (member = item->member) != 0; i++) {
        pvars->members[pvars->member_count] = member;
        if (record != 0 && skip_record == 0) {
            ((UidRecordVars *)record->pvar)->unk_70[n++] = ((CollectedMemberUidRef *)member->guber)->unk_00;
        }
        pvars->member_count++;
    }
}
/* localdecomp:end func_L39_00557EF0 */
