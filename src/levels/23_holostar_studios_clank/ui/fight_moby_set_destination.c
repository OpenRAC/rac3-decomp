#include "common.h"
#include "names/levels/level_23.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L23_0039B990 */
/*
 * Gives the moby a new destination: stores pos in its pvars, sets the value to 2 and raises the
 * flag.
 */
void fight_moby_set_destination(struct Moby *moby, vu0_v4 pos) {
    struct FightMobySetDestinationVars *vars = moby->pvar;
    *(vu0_v4 *)&vars->unk_550 = pos;
    vars->unk_3D4 = 2;
    vars->unk_3B8 = 1;
}
/* localdecomp:end func_L23_0039B990 */
