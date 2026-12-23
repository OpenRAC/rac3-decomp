#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00539268 */
typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
} TeamDamageGuberVtable;
typedef struct {
    u8 pad0[3];
    u8 b3;
    u8 pad4[0x14 - 4];
    TeamDamageGuberVtable *vt;
    u8 pad18[0x1A14 - 0x18];
    u8 b1A14;
} TeamDamageGuber;
typedef struct {
    u8 pad0[0xAA];
    s16 hAA;
    u8 padAC[0xBE - 0xAC];
    u8 bBE;
} TeamDamageTargetMoby;
extern s32 moby_get_guber(void *);
extern s32 moby_is_class_type_9_mp(u8 *);

/* Returns 1 if team `team` may damage obj. An object with no network unit (guber) is judged by
   its flag bits 8 (team 0) and 0x10 (team 1); otherwise the unit's own team test decides, and a
   player that is not local is never accepted. */
s32 team_can_damage_moby(s32 team, TeamDamageTargetMoby *obj, TeamDamageGuber *guber) {
    s32 id;

    if (obj == 0) {
        return 0;
    }
    if (guber == 0) {
        guber = (TeamDamageGuber *)moby_get_guber(obj);
        if (guber == 0) {
            if (team == 0 && (obj->bBE & 8)) {
                return 1;
            }
            if (team == 1 && (obj->bBE & 0x10)) {
                return 1;
            }
            return 0;
        }
    }
    if ((guber->b3 & 0xF) == 0 && guber->b1A14 == 0) {
        return 0;
    }
    if (guber->vt->f1C(guber, team)) {
        return 0;
    }
    if (moby_is_class_type_9_mp((u8 *)obj) != 0) {
        return 0;
    }
    id = obj->hAA;
    if (id == 0x107C || id == 0x107E || id == 0x10C2 || id == 0x109D) {
        if (guber->vt->f1C(guber, -1) != 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00539268 */
