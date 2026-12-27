#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_0044AF68 */
/* Returns whether the moby's class is 0xCDB. */
s32 moby_is_class_cdb(struct Moby *moby) {
    return moby->oclass == 0xcdb;
}
/* localdecomp:end func_L01_0044AF68 */
