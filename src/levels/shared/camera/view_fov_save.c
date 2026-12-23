#include "common.h"

/* localdecomp:start func_L24_00402798 */
extern u8 D_L24_001D67CC;
extern f32 D_L24_001D67D0;
extern f32 D_L24_001E6DF0[];

/* Saves the view's horizontal half-angle tangent (D_L24_001E6DF0) once, so it can be restored
   later. Returns 1 if it saved it, 0 if a value was already saved. */
s32 func_L24_00402798(void) {
    if (D_L24_001D67CC != 0) {
        return 0;
    }
    D_L24_001D67CC = 1;
    D_L24_001D67D0 = D_L24_001E6DF0[0];
    return 1;
}
/* localdecomp:end func_L24_00402798 */

/* localdecomp:start func_L24_004027C8 */
extern unsigned char D_L24_001D67CC;
extern float D_L24_001D67D0;
extern float D_L24_001E6DF0[];
extern void func_003873C0(void);
/* Restores the saved view half-angle tangent and rebuilds the projection. Returns 1 if there was
   a saved value. */
int func_L24_004027C8(void)
{
    int restored;
    if (D_L24_001D67CC != 0) {
        D_L24_001E6DF0[0] = D_L24_001D67D0;
        func_003873C0();
        D_L24_001D67CC = 0;
        restored = 1;
    } else {
        restored = 0;
    }
    return restored;
}
/* localdecomp:end func_L24_004027C8 */
