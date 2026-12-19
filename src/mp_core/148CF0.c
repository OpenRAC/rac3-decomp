#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00148CF0 */
/* Polls func_00192960 until it reports 1, waiting between tries; the five nops in the wait loop
   are the assembler's short-loop padding. */
s32 func_00148CF0(void *c) {
    extern s32 func_00192960(void *, s32);
    s32 r;
    s32 i;

    for (;;) {
        r = func_00192960(c, 0);
        if (r < 0) {
            return -0x21C;
        }
        if (r == 1) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    return 0;
}
/* localdecomp:end func_00148CF0 */
