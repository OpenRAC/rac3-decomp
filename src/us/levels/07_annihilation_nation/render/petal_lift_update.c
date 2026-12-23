#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003D4DB8 (src/levels/07_annihilation_nation/L07_003D48D0.c): 0.012 -> 0.01 */
#include "vu0.h"

/* localdecomp:start func_L07_003D3260 */
typedef struct { s32 id; u8 pad4[4]; u8 stage; u8 pad9[0x24 - 9]; s32 index; f32 progress; } PetalLiftVars;
extern u8 *D_L07_001DF41C_003D3260[] __attribute__((section(".sdata")));
extern void petal_lift_init(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern void moby_set_triggered(u8 *, s32);
extern s32 arena_challenge_result(s32);
extern void petal_lift_pose(u8 *);

void petal_lift_update_us(u8 *moby) {
    PetalLiftVars *vars;
    petal_lift_init(moby);
    vars = *(PetalLiftVars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        if (vars->stage >= 2) moby_set_state(moby, 4, -1);
        break;
    case 2:
        if (vars->stage >= 3) moby_set_state(moby, 6, -1);
        if (vars->stage < 2) moby_set_state(moby, 5, -1);
        break;
    case 3:
        if (moby_state_entered(moby)) moby_set_triggered(D_L07_001DF41C_003D3260[0] + (vars->index << 8), 1);
        if (arena_challenge_result(vars->id) != 4) moby_set_triggered(D_L07_001DF41C_003D3260[0] + (vars->index << 8), 0);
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
