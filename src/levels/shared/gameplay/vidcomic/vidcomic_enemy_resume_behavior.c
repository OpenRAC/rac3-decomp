#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_003A5A88 */
extern void vidcomic_enemy_enter_state(u8 *a0, s32 a1);
/* Returns the enemy to the state for its behavior mode: 0 walks (state 2), 1 goes to state 8 and
   2 idles (state 9). */
void vidcomic_enemy_resume_behavior(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    if (*(s32 *)(vars + 456) == 0) {
        vidcomic_enemy_enter_state(moby, 2);
    }
    if (*(s32 *)(vars + 456) == 1) {
        vidcomic_enemy_enter_state(moby, 8);
    }
    if (*(s32 *)(vars + 456) == 2) {
        vidcomic_enemy_enter_state(moby, 9);
    }
}
/* localdecomp:end func_L31_003A5A88 */
