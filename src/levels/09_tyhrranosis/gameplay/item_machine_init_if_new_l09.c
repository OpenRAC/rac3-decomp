#include "common.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003B1980 */
void item_machine_init();

/* Runs `item_machine_init` while the moby is in state 0; the call takes the same moby, still in
   the first argument register. */
void item_machine_init_if_new_l09(struct Moby *moby) {
    if ((moby->state) == 0) {
        item_machine_init();
    }
}
/* localdecomp:end func_L09_003B1980 */
