#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern void func_0011D5F8(void *);
extern void *func_0011C468(void *, u32, u32);
extern void func_0011D678(void *);

/* localdecomp:start func_0011C400 */
void *func_0011C400(u32 alignment, u32 size) {
    void *result;

    func_0011D5F8(D_0019D880[0]);
    result = func_0011C468(D_0019D880[0], alignment, size);
    func_0011D678(D_0019D880[0]);
    return result;
}
/* localdecomp:end func_0011C400 */
TEXT_FILL(1);
