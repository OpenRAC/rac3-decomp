#include "common.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_00431BE8 */
extern void moby_look_at_update(int, void *, int, int, int);
/* Runs the look-at update of two joint layers, with the split argument set when the word at look
   +0x12C is non-zero. */
void aquatos_actor_look_at_update(int moby, int *look, int first_joint, int second_joint)
{
    moby_look_at_update(moby, look, first_joint, second_joint, look[0x12c / 4] != 0);
}
/* localdecomp:end func_L08_00431BE8 */
