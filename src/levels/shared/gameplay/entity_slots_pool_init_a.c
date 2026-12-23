#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D9EE8 */
void init_particle_pool(void *);
extern u8 entity_slots[];

/* Initializes the particle pool at `entity_slots`, freeing all 512 entries. */
void entity_slots_pool_init_a(void) {
    init_particle_pool(entity_slots);
}
/* localdecomp:end func_L01_004D9EE8 */
