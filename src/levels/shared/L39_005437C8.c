#include "common.h"

/* localdecomp:start func_L39_005437C8 */
extern s32 D_L39_0024AEA0;
extern void func_L39_00545498(u8 *a);
extern void func_L39_00545028(u8 *a);
extern void func_L39_0066AA50(int a, u8 *b, int c, void *d);

/* Per-frame cosmetics of a vehicle: the hover bob, the animated joints and exhaust, and one more
   update over 6 entries of a table (purpose unknown). */
void func_L39_005437C8(u8 *moby)
{
    int vehicle = *(int *)(*(u8 **)(moby + 104) + 900);
    func_L39_00545498(moby);
    func_L39_00545028(moby);
    func_L39_0066AA50(vehicle, moby, 6, &D_L39_0024AEA0);
}
/* localdecomp:end func_L39_005437C8 */
