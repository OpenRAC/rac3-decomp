#include "common.h"

/* localdecomp:start func_L39_00501130 */
extern u8 D_L39_0046EAA8[];

/* Returns the address of the table at D_L39_0046EAA8, which callers pass to the certificate
   store to add a lookup method (probably the file lookup). */
void *func_L39_00501130(void) {
    return D_L39_0046EAA8;
}
/* localdecomp:end func_L39_00501130 */
