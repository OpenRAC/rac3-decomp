#include "common.h"

/* localdecomp:start func_L39_0050B050 */
extern void *D_L39_004797E8 __attribute__((section(".data")));

/* from rac2-decomp's func_00115210, renamed */
/* bn_one_ptr: Returns the address of the constant D_L39_004797E8, the big number 1 used by the modular exponentiation code. */
void **func_L39_0050B050(void)
{
    return &D_L39_004797E8;
}
/* localdecomp:end func_L39_0050B050 */
