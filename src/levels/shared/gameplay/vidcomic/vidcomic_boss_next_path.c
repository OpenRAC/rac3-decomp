#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_0034B580 */
typedef struct {
    u8 pad[0xC0];
    s32 first_group_count;
    s32 second_group_count;
    s32 spline_slot;
    s32 previous_spline_slot;
    s32 cycle_step;
} VidcomicBossPathVars;


extern s32 vidcomic_boss_attack_cycle_length;
__asm__(".extern D_L31_001DD21C, 4");
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void vidcomic_boss_start_path(struct Moby *);

/* Picks the boss's next path from one of two groups of splines, alternating between the groups:
   a random one, or the group's last one on the final pass of the cycle. Sets the matching state
   (2, or 3 for the last one) and restarts the path. */
void vidcomic_boss_next_path(struct Moby *moby) {
    VidcomicBossPathVars *vars = moby->pvar;

    vars->previous_spline_slot = vars->spline_slot;
    if (vars->spline_slot >= vars->first_group_count) {
        if (vars->cycle_step == vidcomic_boss_attack_cycle_length - 1) {
            vars->spline_slot = vars->first_group_count - 1;
            moby_set_state(moby, 3, -1);
        } else {
            vars->spline_slot = rand_int(0, vars->first_group_count - 2);
            moby_set_state(moby, 2, -1);
        }
    } else {
        if (vars->cycle_step == vidcomic_boss_attack_cycle_length - 1) {
            vars->spline_slot = vars->first_group_count + vars->second_group_count - 1;
            moby_set_state(moby, 3, -1);
        } else {
            vars->spline_slot = rand_int(vars->first_group_count, vars->first_group_count + vars->second_group_count - 2);
            moby_set_state(moby, 2, -1);
        }
    }
    vars->cycle_step = (vars->cycle_step + 1) % vidcomic_boss_attack_cycle_length;
    vidcomic_boss_start_path(moby);
}
/* localdecomp:end func_L31_0034B580 */
