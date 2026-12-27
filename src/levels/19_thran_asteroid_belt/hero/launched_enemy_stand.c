#include "common.h"
#include "names/levels/level_19.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L19_003C0910 */
extern void launched_enemy_move(struct Moby *, float, char *, int);

/* Moves the walker in mode 0: in place, turned to its current heading. */
void launched_enemy_stand(struct Moby *moby)
{
    launched_enemy_move(moby, moby->rotation.z, &moby->position, 0);
}
/* localdecomp:end func_L19_003C0910 */
