#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004DB2C8 */
void init_particle_pool(void *);
extern u8 entity_slots[];

/* Initializes the particle pool at `entity_slots`, freeing all 512 entries. */
void entity_slots_pool_init_b(void) {
    init_particle_pool(entity_slots);
}
/* localdecomp:end func_L01_004DB2C8 */

/* localdecomp:start func_L01_004DB2E8 */
extern s8 D_L01_001DB910;

/* Clears the flag byte D_L01_001DB910. */
void entity_slots_flag_clear(void) {
    D_L01_001DB910 = 0;
}
/* localdecomp:end func_L01_004DB2E8 */
