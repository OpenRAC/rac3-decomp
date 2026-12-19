#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern char *func_0011C0B8(void *, const char *, s32 *);

LINKER_REMNANT("asm/mp_core/remnants", func_0011C088);

/* localdecomp:start func_0011C090 */
char * func_0011C090(const char *name) {
    s32 index;

    return func_0011C0B8(D_0019D880[0], name, &index);
}
/* localdecomp:end func_0011C090 */
