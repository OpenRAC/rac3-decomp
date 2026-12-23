#include "common.h"

/* localdecomp:start func_L20_003EE688 */
extern unsigned int D_00142C58[];
extern void func_003C2880(void *);

/* Removes the moby once bit 0x2000000 of the flag word at D_00142C58 is set. */
void func_L20_003EE688(int moby) {
    if (D_00142C58[0] & 0x2000000)
        func_003C2880((void *)moby);
}
/* localdecomp:end func_L20_003EE688 */

/* localdecomp:start func_L20_003EE6B8 */
extern unsigned int D_00142C58[];
extern void func_003C2880(void *);

/* Removes the moby once bit 0x2000000 of the flag word at D_00142C58 is set. */
void func_L20_003EE6B8(int moby) {
    if (D_00142C58[0] & 0x2000000)
        func_003C2880((void *)moby);
}
/* localdecomp:end func_L20_003EE6B8 */
