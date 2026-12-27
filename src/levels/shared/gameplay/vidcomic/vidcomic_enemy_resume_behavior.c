#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_003A5A88 */
extern void vidcomic_enemy_enter_state(struct Moby *a0, s32 a1);
/* Returns the enemy to the state for its behavior mode: 0 walks (state 2), 1 goes to state 8 and
   2 idles (state 9). */
void vidcomic_enemy_resume_behavior(struct Moby *moby) {
    struct VidcomicEnemyResumeBehaviorVars *vars = moby->pvar;
    if (vars->unk_1C8 == 0) {
        vidcomic_enemy_enter_state(moby, 2);
    }
    if (vars->unk_1C8 == 1) {
        vidcomic_enemy_enter_state(moby, 8);
    }
    if (vars->unk_1C8 == 2) {
        vidcomic_enemy_enter_state(moby, 9);
    }
}
/* localdecomp:end func_L31_003A5A88 */
