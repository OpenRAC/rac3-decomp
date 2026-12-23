#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/gatling_turret_take_hit.h"

/* localdecomp:start func_L40_004271E0 */
typedef struct {
    u8 pad0[0x1C];
    u8 (*f1C)(void *, s32);
} GatlingShooterGuberVtable;

typedef struct {
    u8 pad0[0x14];
    GatlingShooterGuberVtable *vt;
} GatlingShooterGuber;

extern s32 net_local_uid __attribute__((section(".data")));
extern u8 *mp_match_settings_l40;
extern s32 moby_get_guber(void *);
extern void *damage_queue_get(void *, u32, s32);
extern f32 moby_hit_damage(void *, void *);
extern s32 moby_owner_guber(void *);
extern void moby_hit_flash_start_front(void *, void *);

/* gatling_turret_take_hit: Takes the queued hit on a turret (mask 0x10000) and applies its damage; when the shooter is not on the turret's team the turret flashes (`moby_hit_flash_start_front`). Does nothing when the turret's guber is the console's own (`net_local_uid`).
 * @param a0 the turret moby.
 */
void gatling_turret_take_hit(u8 *moby) {
    u8 *pvar;
    u8 *guber;
    u8 *hit;
    GatlingShooterGuber *shooter;
    u8 ok;

    guber = moby_get_guber(moby);
    pvar = *(u8 **)(moby + 0x68);
    if (guber == 0) {
        return;
    }
    if (*(s32 *)(guber + 4) == net_local_uid) {
        return;
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    moby_hit_damage(moby, hit);
    if (hit != 0 && *(void **)(hit + 0x20) != 0 && *(s8 *)(mp_match_settings_l40 + 0x18E) == 0) {
        shooter = moby_owner_guber(*(void **)(hit + 0x20));
        ok = *(s32 *)(pvar + 0x230) != 0 && *(s32 *)(pvar + 0x2A0) == 0;
        if (ok) {
            if (shooter != 0) {
                ok = shooter->vt->f1C(shooter, *(s32 *)(pvar + 0x27C)) ^ 1;
            }
            if (ok) {
                moby_hit_flash_start_front(moby, pvar + 0x70);
            }
        }
    }
    *(u8 *)(moby + 0xA8) = 0xFF;
}
/* localdecomp:end func_L40_004271E0 */
