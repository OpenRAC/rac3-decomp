#include "common.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_item_machines_init.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00332040 */
extern u8 *annihilation_moby_base;
extern void item_machine_init(u8 *);

/* Initializes the arena's eight item machines. */
void arena_item_machines_init(struct Moby *controller) {
    s32 *machine = (controller->pvar + 0x50);
    s32 i;

    for (i = 7; i >= 0; i--) {
        item_machine_init(annihilation_moby_base + ((*machine) << 8));
        machine++;
    }
}
/* localdecomp:end func_L07_00332040 */
