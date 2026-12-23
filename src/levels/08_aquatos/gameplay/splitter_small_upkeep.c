#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003A0888 */
extern s32 splitter_small_init(void *);
extern void splitter_small_die(void *);
extern void *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern u8 moby_weapon_item(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_group_alert_small(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the small splitting enemy: initialization, taking hits (which also alerts
   its group), infection and target search. Returns 1 when it has died. */
s32 splitter_small_upkeep(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;

    if (moby[0x20] == 0 && splitter_small_init(moby) != 0) return 1;
    if (pvars[0x3E] == 2) goto done;
    hit = (u8 *)damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(pvars + 0x36) == 0) hit = 0;
    if (hit != 0 && moby[0x95] != 5) {
        pvars[0x47] = moby_weapon_item(*(void **)(hit + 0x20));
        *(f32 *)(pvars + 0x30) -= *(f32 *)(hit + 0x2C);
        moby_set_state(moby, 12, 3);
        moby_group_alert_small(moby);
    }
    moby[0xA8] = 0xFF;
    if (moby[0x95] != 5) enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
done:
        splitter_small_die(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) enemy_find_target(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x184), 10.0f, 1.0f);
        else enemy_find_target(moby, *(s32 *)(pvars + 0x188), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x18C), 10.0f, 1.0f);
    } else {
        if (moby[0x95] == 2) enemy_roster_add(moby, 3);
        if (moby[0x95] == 0) enemy_find_target(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x184), 10.0f, 1.0f);
        else enemy_find_target(moby, *(s32 *)(pvars + 0x188), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x18C), 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L08_003A0888 */
