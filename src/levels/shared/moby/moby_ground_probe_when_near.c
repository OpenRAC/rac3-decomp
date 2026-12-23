#include "common.h"

/* localdecomp:start func_L13_003B1218 */
extern u8 D_L13_001E2140[];
extern f32 func_L01_0040E548(void *a, void *b);
extern void func_L01_004472C0(void *a);

/* While byte +0x31 is set and the moby is within 32 units of D_L13_001E2140 (probably the
   camera), probes the ground under it and sets byte +0x6F to 30. */
void func_L13_003B1218(u8 *moby)
{
    if (moby[49] != 0) {
        if (func_L01_0040E548(D_L13_001E2140, moby + 16) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[111] = 30;
        }
    }
}
/* localdecomp:end func_L13_003B1218 */
