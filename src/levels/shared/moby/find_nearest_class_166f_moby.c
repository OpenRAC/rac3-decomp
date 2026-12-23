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

/* localdecomp:start func_L39_00557E48 */
extern u8 *mp_moby_list_head;
__asm__(".extern D_L39_0024BF68, 16");
extern f32 vec_distance(void *, void *);
/* Returns the moby of class 0x166F nearest to the given moby, searching the list at
   `mp_moby_list_head`, or 0 if none is within 9999. */
void *find_nearest_class_166f_moby(u8 *moby) {
    u8 *best = 0;
    u8 *other;
    f32 best_dist = 9999.0f;
    f32 dist;
    for (other = mp_moby_list_head; other != 0; other = *(u8 **)(other + 0x28)) {
        if (*(s16 *)(other + 0xAA) == 0x166F) {
            dist = vec_distance(moby + 0x10, other + 0x10);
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
typedef struct { s32 w0; } CollectedMemberUidRef;
typedef struct { u8 p0[0x90]; CollectedMemberUidRef *w90; } CollectedMemberMoby;
typedef struct { u8 p0[0x68]; u8 *sub; } B_00557EF0;
typedef struct { u8 p0[0x70]; s32 w70[1]; } UidRecordVars;
typedef struct { u8 p0[0x2AC]; s32 w2AC; u8 p1[0x4C]; s32 member_count; u8 p2[0x10]; CollectedMemberMoby *members[1]; } CollectingSquadVars;
typedef struct { u8 p0[0x68]; CollectingSquadVars *v; } CollectingSquadMoby;
typedef struct { u8 p0[0x68]; UidRecordVars *s; } UidRecordMoby;
/* Rebuilds the moby's member list from the members of its group (pvars +0x2AC). Unless the
   second argument is set, also copies each member's UID into the pvars of the nearest class
   0x166F moby. */
void squad_collect_members(CollectingSquadMoby *moby, s32 skip_record) {
    CollectingSquadVars *pvars = moby->v;
    UidRecordMoby *record;
    u8 *group;
    u8 *item;
    CollectedMemberMoby *member;
    s32 i;
    s32 n = 0;
    pvars->member_count = 0;
    record = find_nearest_class_166f_moby((u8 *)moby);
    group = unit_group_find(pvars->w2AC);
    for (i = 0; (item = unit_group_next(group, &i)) != 0 && (member = *(CollectedMemberMoby **)(item + 0x1C)) != 0; i++) {
        pvars->members[pvars->member_count] = member;
        if (record != 0 && skip_record == 0) {
            record->s->w70[n++] = member->w90->w0;
        }
        pvars->member_count++;
    }
}
/* localdecomp:end func_L39_00557EF0 */
