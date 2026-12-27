#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `petal_lift_update` in
 * src/levels/07_annihilation_nation/render/mortar_shell_draw_marker.c. Constants changed from PAL
 * to NTSC-U: 0.012 -> 0.01.
 */
#include "vu0.h"
#include "structs/render_types.h"

/* localdecomp:start func_L07_003D3260 */
extern u8 *D_L07_001DF41C_003D3260[] __attribute__((section(".sdata")));
extern void petal_lift_init(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern void moby_set_triggered(u8 *, s32);
extern s32 arena_challenge_result(s32);
extern void petal_lift_pose(struct Moby *);

/* Update for a five-segment mechanism that opens and then raises a linked moby. vars->stage is
   the requested position (1, 2 or 3); states 4 to 7 move progress between the positions 0, 1 and
   2. */
void petal_lift_update_us(struct Moby *moby) {
    struct PetalLiftVars *vars;
    petal_lift_init(moby);
    vars = moby->pvar;
    switch (moby->state) {
    case 1:
        if (vars->stage >= 2) moby_set_state(moby, 4, -1);
        break;
    case 2:
        if (vars->stage >= 3) moby_set_state(moby, 6, -1);
        if (vars->stage < 2) moby_set_state(moby, 5, -1);
        break;
    case 3:
        if (moby_state_entered(moby)) moby_set_triggered(D_L07_001DF41C_003D3260[0] + (vars->index << 8), 1);
        if (arena_challenge_result(vars->controller) != 4) moby_set_triggered(D_L07_001DF41C_003D3260[0] + (vars->index << 8), 0);
        if (vars->stage < 3) {
            moby_set_triggered(D_L07_001DF41C_003D3260[0] + (vars->index << 8), 0);
            moby_set_state(moby, 7, -1);
        }
        break;
    case 4:
        vars->progress += 0.00999999978f;
        if (vars->progress >= 1.0f) {
            vars->progress = 1.0f;
            moby_set_state(moby, 2, -1);
        }
        petal_lift_pose(moby);
        break;
    case 5:
        vars->progress -= 0.00999999978f;
        if (vars->progress <= 0.0f) {
            vars->progress = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        petal_lift_pose(moby);
        break;
    case 6:
        vars->progress += 0.00999999978f;
        if (vars->progress >= 2.0f) {
            vars->progress = 2.0f;
            moby_set_state(moby, 3, -1);
        }
        petal_lift_pose(moby);
        break;
    case 7:
        vars->progress -= 0.00999999978f;
        if (vars->progress <= 1.0f) {
            vars->progress = 1.0f;
            moby_set_state(moby, 2, -1);
        }
        petal_lift_pose(moby);
        break;
    }
}
/* localdecomp:end func_L07_003D3260 */
