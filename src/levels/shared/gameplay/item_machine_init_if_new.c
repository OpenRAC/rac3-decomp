#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/item_machine_init_if_new.h"
#include "structs/moby.h"


/* localdecomp:start func_L02_003A0030 */
extern void item_machine_init(struct Moby *);

/* Initializes the item machine while it is still in state 0. */
void item_machine_init_if_new(struct Moby *moby) {
    if (moby->state == 0) {
        item_machine_init(moby);
    }
}
/* localdecomp:end func_L02_003A0030 */
