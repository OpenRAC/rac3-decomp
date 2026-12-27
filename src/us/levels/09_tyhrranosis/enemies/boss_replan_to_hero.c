#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "structs/tyhrranosis_records.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern s32 rand_int_us(s32, s32);
extern void boss_plan_route(u8 *, s32, s32, s32, s32);

/* localdecomp:start func_L09_003BAF18 */

/* Plans a new route towards the hero and restarts the reroute timer with a random delay of 5 to
   10 units of 60 ticks. The last argument is ignored. */
void boss_replan_to_hero_us(struct Moby *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    struct BossRecord *p = a0->pvar;
    boss_plan_route(a0, a1, a2, a3, 0);
    p->unk_D38 = (f32)rand_int_us(5, 10) * 60.0f;
}
/* localdecomp:end func_L09_003BAF18 */
