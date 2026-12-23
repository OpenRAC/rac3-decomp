#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"

/* localdecomp:start func_L20_003EE688 */
extern unsigned int D_00142C58[];
extern void moby_remove(void *);

/* Removes the moby once bit 0x2000000 of the flag word at D_00142C58 is set. */
void final_boss_flag_prop_update_1(int moby) {
    if (D_00142C58[0] & 0x2000000)
        moby_remove((void *)moby);
}
/* localdecomp:end func_L20_003EE688 */

/* localdecomp:start func_L20_003EE6B8 */
extern unsigned int D_00142C58[];
extern void moby_remove(void *);

/* Removes the moby once bit 0x2000000 of the flag word at D_00142C58 is set. */
void final_boss_flag_prop_update_2(int moby) {
    if (D_00142C58[0] & 0x2000000)
        moby_remove((void *)moby);
}
/* localdecomp:end func_L20_003EE6B8 */
