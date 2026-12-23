#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_0059C540);

/* localdecomp:start func_L39_0059C5C0 */
extern s32 D_L39_0024BD40[];
extern void *D_L39_0024BD48[];
extern s32 D_L39_00242B20;
extern s32 D_L39_00242AD8;
/* Sets the first word of D_L39_0024BD40 to 8, points the first entry of D_L39_0024BD48 at
   D_L39_00242B20 and clears D_L39_00242AD8. */
void func_L39_0059C5C0(void) {
    D_L39_0024BD40[0] = 8;
    D_L39_0024BD48[0] = &D_L39_00242B20;
    D_L39_00242AD8 = 0;
}
/* localdecomp:end func_L39_0059C5C0 */
