#include "common.h"

#define L_fixdfdi
#include "src/libgcc/libgcc2.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The signed conversion uses the same unsigned helper for either sign. */
/* localdecomp:start func_0012FEA0 */
DItype func_0012FEA0(DFtype a) {
    if (a < 0) {
        return -__fixunsdfdi(-a);
    }
    return __fixunsdfdi(a);
}
/* localdecomp:end func_0012FEA0 */
TEXT_FILL(1);
