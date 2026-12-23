#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00508B30 */
extern u8 D_L39_0046F030[];

/* alg_get_table_46f030: Stores the address D_L39_0046F030 in *arg0 and returns 1.
 * Parameter arg0 receives the pointer. */
s32 alg_get_table_46f030(void **out) {
    *out = D_L39_0046F030;
    return 1;
}
/* localdecomp:end func_L39_00508B30 */
