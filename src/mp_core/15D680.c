#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0015D680(s32 *);
/* --- end of declarations from other files --- */

extern u16 D_001B8BF8;

/* localdecomp:start func_0015D680 */
void func_0015D680(s32 *out) {
    if ((D_001B8BF8 >> 8) == 0x23) {
        *out = 1;
    } else {
        *out = 0;
    }
}
/* localdecomp:end func_0015D680 */
