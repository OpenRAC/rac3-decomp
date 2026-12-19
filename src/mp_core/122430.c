#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern unsigned long func_00122200(void *, const char *, char **, s32);

/* localdecomp:start func_00122430 */
unsigned long func_00122430(const char *text, char **end, s32 base) {
    return func_00122200(D_0019D880[0], text, end, base);
}
/* localdecomp:end func_00122430 */
TEXT_FILL(1);
