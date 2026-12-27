#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00539268 */
typedef struct {
    u8 pad0[0x1C];
    s32 (*unk_1C)(void *, s32);
} TeamDamageGuberVtable;
typedef struct {
    u8 pad0[3];
    u8 unk_03;
    u8 pad4[0x14 - 4];
    TeamDamageGuberVtable *vt;
    u8 pad18[0x1A14 - 0x18];
    u8 unk_1A14;
} TeamDamageGuber;
extern s32 moby_get_guber(void *);
extern s32 moby_is_class_type_9_mp(u8 *);

/* Returns 1 if team `team` may damage obj. An object with no network unit (guber) is judged by
   its flag bits 8 (team 0) and 0x10 (team 1); otherwise the unit's own team test decides, and a
   player that is not local is never accepted. */
s32 team_can_damage_moby(s32 team, struct Moby *obj, TeamDamageGuber *guber) {
    s32 id;

    if (obj == 0) {
        return 0;
    }
    if (guber == 0) {
        guber = (TeamDamageGuber *)moby_get_guber(obj);
        if (guber == 0) {
            if (team == 0 && (obj->pending_flags & 8)) {
                return 1;
            }
            if (team == 1 && (obj->pending_flags & 0x10)) {
                return 1;
            }
            return 0;
        }
    }
    if ((guber->unk_03 & 0xF) == 0 && guber->unk_1A14 == 0) {
        return 0;
    }
    if (guber->vt->unk_1C(guber, team)) {
        return 0;
    }
    if (moby_is_class_type_9_mp((u8 *)obj) != 0) {
        return 0;
    }
    id = obj->oclass;
    if (id == 0x107C || id == 0x107E || id == 0x10C2 || id == 0x109D) {
        if (guber->vt->unk_1C(guber, -1) != 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00539268 */
