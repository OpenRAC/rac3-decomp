#include "common.h"

/* localdecomp:start func_L09_003B1980 */
void func_L02_003A0200();

/* Runs func_L02_003A0200 while the moby is in state 0; the call takes the same moby, still in
   the first argument register. */
void func_L09_003B1980(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        func_L02_003A0200();
    }
}
/* localdecomp:end func_L09_003B1980 */
