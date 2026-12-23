#include "common.h"

LINKER_REMNANT("asm/levels", func_L01_003B0F10);

/* localdecomp:start func_L01_003B0F18 */
extern void func_L01_003B1040(void *);
extern void func_L01_003B0F18(void *);

extern void func_L01_003B0F48();
/* Runs func_L01_003B0F48 and then func_L01_003B1040 on the same argument. */
void func_L01_003B0F18(void *moby) {
    func_L01_003B0F48(moby);
    func_L01_003B1040(moby);
}
/* localdecomp:end func_L01_003B0F18 */
