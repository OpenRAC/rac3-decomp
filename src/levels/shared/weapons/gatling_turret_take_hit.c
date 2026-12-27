#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/gatling_turret_take_hit.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_004271E0 */
typedef struct {
    u8 pad0[0x1C];
    u8 (*unk_1C)(void *, s32);
} GatlingShooterGuberVtable;

typedef struct {
    u8 pad0[0x14];
    GatlingShooterGuberVtable *vt;
} GatlingShooterGuber;

extern s32 net_local_uid __attribute__((section(".data")));
extern struct MpMatchSettings *mp_match_settings_l40;
extern s32 moby_get_guber(void *);
extern struct MobyHit *damage_queue_get(void *, u32, s32);
extern f32 moby_hit_damage(void *, void *);
extern s32 moby_owner_guber(void *);
extern void moby_hit_flash_start_front(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GatlingTurretTakeHitGuber;


/*
 * Takes the queued hit on a turret (mask 0x10000) and applies its damage; when the shooter is not
 * on the turret's team the turret flashes (`moby_hit_flash_start_front`). Does nothing when the
 * turret's guber is the console's own (`net_local_uid`).
 * @param a0 the turret moby.
 */
void gatling_turret_take_hit(struct Moby *moby) {
    struct GatlingTurretTakeHitVars *pvar;
    GatlingTurretTakeHitGuber *guber;
    struct MobyHit *hit;
    GatlingShooterGuber *shooter;
    u8 ok;

    guber = moby_get_guber(moby);
    pvar = moby->pvar;
    if (guber == 0) {
        return;
    }
    if (guber->unk_04 == net_local_uid) {
        return;
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    moby_hit_damage(moby, hit);
    if (hit != 0 && hit->attacker != 0 && mp_match_settings_l40->options.unk_06 == 0) {
        shooter = moby_owner_guber(hit->attacker);
        ok = pvar->unk_230 != 0 && pvar->unk_2A0 == 0;
        if (ok) {
            if (shooter != 0) {
                ok = shooter->vt->unk_1C(shooter, pvar->unk_27C) ^ 1;
            }
            if (ok) {
                moby_hit_flash_start_front(moby, &pvar->pulse);
            }
        }
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L40_004271E0 */
