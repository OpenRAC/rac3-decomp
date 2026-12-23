#include "common.h"

/* localdecomp:start func_L18_003E9DC8 */
extern void func_L18_003E9DC8(void *p);
extern void func_L18_003E9DC8(void *);

extern void func_L12_003D89F8_003E9DC8(void *, s32);

/* Runs the shared moby teardown func_L12_003D89F8 with its flag clear: it removes the moby's
   attached mobys, then hands the moby to its handler or removes it. */
void func_L18_003E9DC8(void *moby) {
    func_L12_003D89F8_003E9DC8(moby, 0);
}
/* localdecomp:end func_L18_003E9DC8 */
