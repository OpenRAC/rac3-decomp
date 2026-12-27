#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"


/* localdecomp:start func_L01_0032F718 */
/* m2c3 */
void megaturret_barrel_point(void *, void *);              /* extern */
f32 quad_ease_out(f32);                             /* extern */
void dir_turn_towards(void *, void *, void *, s32, f32); /* extern */

/* Turns the upgraded turret's barrel one step from its old direction towards the new one, with
   an ease-out curve. Flags it as locked past 0.9 of the way and as finished at the end. */
void megaturret_turn_step(struct Moby *moby) {
    void *facing;
    struct MegaturretTurnStepVars *vars;

    vars = (moby->pvar);
    facing = &vars->unk_20[16];
    dir_turn_towards(facing, vars->unk_10, vars->unk_20, 0, quad_ease_out((vars->unk_54)));
    (vars->unk_54) = (f32) ((vars->unk_54) + (vars->unk_58));
    megaturret_barrel_point(moby, facing);
    if ((vars->unk_54) > 0.9f) {
        (vars->unk_50) = 1;
    } else {
        (vars->unk_50) = 0;
    }
    if ((vars->unk_54) >= 1.0f) {
        (vars->unk_54) = 1.0f;
        (vars->unk_4C) = 1;
    }
}
/* localdecomp:end func_L01_0032F718 */
