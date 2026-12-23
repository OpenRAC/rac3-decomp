#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050B050 */
extern void *bn_one_value __attribute__((section(".data")));

/* from rac2-decomp's func_00115210, renamed */
/* bn_one_ptr: Returns the address of the constant `bn_one_value`, the big number 1 used by the modular exponentiation code. */
void **bn_one_ptr(void)
{
    return &bn_one_value;
}
/* localdecomp:end func_L39_0050B050 */
