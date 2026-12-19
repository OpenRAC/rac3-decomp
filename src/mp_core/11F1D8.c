#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern void func_0011D5F8(void *);
extern void *func_0011F240(void *, void *, u32);
extern void func_0011D678(void *);

/* localdecomp:start func_0011F1D8 */
void *func_0011F1D8(void *arg0, u32 arg1) {
    void *result;

    func_0011D5F8(D_0019D880[0]);
    result = func_0011F240(D_0019D880[0], arg0, arg1);
    func_0011D678(D_0019D880[0]);
    return result;
}
/* localdecomp:end func_0011F1D8 */
TEXT_FILL(1);
