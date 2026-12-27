#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/tyhrranosis_records.h"

#include "vu0.h"
#include "structs/moby.h"
extern s32 timer_tick_short_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);

/* localdecomp:start func_L09_003BD528 */
extern void boss_replan_to_hero_us(u8 *, s32, s32, s32, s32);
extern void boss_follow_route(u8 *, s32, s32, s32, s32);
extern void boss_check_hero_near(u8 *, s32, s32, s32);

/* Runs one frame of a chase: starts an attack when one is requested, replans when the time limit
   (in units of 60 ticks, -1 for none) or reroute timer runs out, follows the next leg on arrival,
   and otherwise watches for the hero nearby. Returns 1. */
s32 boss_chase_update_us(struct Moby *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    struct BossRecord *p = a0->pvar;
    if (p->unk_D42 & 1) {
        p->unk_D42 &= ~1;
        moby_set_state(a0, 0xC, -1);
        moby_set_phase(a0, 1);
    } else if (a4 != -1 && (p->unk_D34)++ >= (s32)((f32)a4 * 60.0f)) {
        boss_replan_to_hero_us(a0, a1, a2, a3, 0);
        moby_set_state(a0, 0xF, -1);
        moby_set_phase(a0, 1);
    } else if (timer_tick_short_us(&p->unk_D38) != 0) {
        boss_replan_to_hero_us(a0, a1, a2, a3, 0);
    } else if (p->unk_D42 & 2) {
        boss_follow_route(a0, a1, a2, a3, 0);
    } else {
        boss_check_hero_near(a0, a1, a2, a3);
    }
    return 1;
}
/* localdecomp:end func_L09_003BD528 */
