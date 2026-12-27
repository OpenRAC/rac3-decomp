#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"

/* localdecomp:start func_L08_003A0888 */
extern s32 splitter_small_init(void *);
extern void splitter_small_die(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern u8 moby_weapon_item(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_group_alert_small(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the small splitting enemy: initialization, taking hits (which also alerts
   its group), infection and target search. Returns 1 when it has died. */
s32 splitter_small_upkeep(struct Moby *moby) {
    struct SplitterSmallVars *pvars = moby->pvar;
    struct MobyHit *hit;

    if (moby->state == 0 && splitter_small_init(moby) != 0) return 1;
    if (pvars->damage.life_state == 2) goto done;
    hit = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(&pvars->damage.hit_delay) == 0) hit = 0;
    if (hit != 0 && moby->behavior != 5) {
        pvars->damage.weapon = moby_weapon_item(hit->attacker);
        pvars->damage.health -= hit->damage;
        moby_set_state(moby, 12, 3);
        moby_group_alert_small(moby);
    }
    moby->hit = 0xFF;
    if (moby->behavior != 5) enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.swallowed != 0) {
done:
        splitter_small_die(moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone_180, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_184, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone_188, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_18C, 10.0f, 1.0f);
    } else {
        if (moby->behavior == 2) enemy_roster_add(moby, 3);
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone_180, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_184, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone_188, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_18C, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L08_003A0888 */
