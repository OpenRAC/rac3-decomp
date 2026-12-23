#include "common.h"

/* localdecomp:start func_L19_0044B008 */
extern int D_L19_001D67B4;
extern int D_L19_001EE428[];

/* Appends the pointer to a list of up to 64 entries; further ones are dropped. */
void func_L19_0044B008(int moby) {
    int count = D_L19_001D67B4;
    if (count < 64) {
        D_L19_001D67B4 = count + 1;
        D_L19_001EE428[count] = moby;
    }
}
/* localdecomp:end func_L19_0044B008 */
