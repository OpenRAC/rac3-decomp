#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00505BB8 */
extern void *D_L39_0046EBD8 __attribute__((section(".data")));

/* from rac2-decomp's func_00115210, renamed */
void **mp_crypto_method_get(void)
{
    return &D_L39_0046EBD8;
}
/* localdecomp:end func_L39_00505BB8 */
