#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L10_004F76E8 */
extern s32 hero_state[];

/* Returns the hero's current state. */
s32 hero_state_get(void) {
    return hero_state[0];
}
/* localdecomp:end func_L10_004F76E8 */
