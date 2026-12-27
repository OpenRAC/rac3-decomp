#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/tyhrranosis_records.h"
#include "structs/moby.h"

extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(void *, s32);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 boss_replan_to_hero_us(void *, s32, s32, s32, s32);
extern s32 boss_follow_route(void *, s32, s32, s32, s32);

/* localdecomp:start func_L09_003BD680 */
extern u8 hero_position_us[];

/* Per-frame check for an enemy: goes to state 0xD and returns 0 when a hit flag is set, otherwise
 * runs `boss_replan_to_hero_us` when its timer expires, and returns 1 when the hero is farther than 25 or
 * after 600 frames. */
s32 boss_retreat_update_us(struct Moby *a0, s32 a1, s32 a2, s32 a3) {
    struct BossRecord *p = a0->pvar;
    s16 *h = &p->unk_D34;

    if (*(unsigned long *)&p->unk_D3A[6] & 0x50000) {
        p->unk_D42 &= 0xFE;
        moby_set_state(a0, 0xD, -1);
        moby_set_phase(a0, 1);
        return 0;
    }
    if (timer_tick_short_us(&p->unk_D38)) {
        boss_replan_to_hero_us(a0, a1, a2, a3, 1);
        return 0;
    }
    if (vec_distance_xy_us(&a0->position, hero_position_us) > 25.0f) {
        *h = 0;
        return 1;
    }
    if ((*h)++ >= 600) {
        *h = 0;
        return 1;
    }
    if (p->unk_D42 & 2) {
        boss_follow_route(a0, a1, a2, a3, 1);
    }
    return 0;
}
/* localdecomp:end func_L09_003BD680 */
