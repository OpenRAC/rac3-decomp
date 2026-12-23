#include "common.h"

/* localdecomp:start func_L33_003AF628 */
__asm__(".extern D_L33_001E2190, 16");
extern void func_L33_003AF098(void *);
extern void func_L01_0040C8A0(void *, void *);
extern void func_L01_0040C948(void *, void *);
extern char D_L33_001E2190;

/* Draw callback of the electric arc: animates it, then wobbles and draws the jagged curve. */
void func_L33_003AF628(char *moby) {
    char *curve = *(char **)(moby + 0x68);
    func_L33_003AF098(moby);
    curve += 0x30;
    func_L01_0040C8A0(curve, &D_L33_001E2190);
    func_L01_0040C948(curve, &D_L33_001E2190);
}
/* localdecomp:end func_L33_003AF628 */
