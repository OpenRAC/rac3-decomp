#include "common.h"

/* localdecomp:start func_L01_00425198 */
typedef struct {
    u8 pad0[8];
    s16 x8;
    s16 xA;
    u16 *xC;
    s32 x10;
    u8 pad1[0x1C];
} S_1F1CC0;

extern S_1F1CC0 D_L01_001F1C40[];
extern void func_003D0A08(u16 *, u16 *, s32);

/* For each of the 8 point lights that has a piece list buffer, removes the light from the pieces
   on its third list and empties that list. */
void func_L01_00425198(void) {
    S_1F1CC0 *light = D_L01_001F1C40;
    s32 i;

    for (i = 0; i < 8; i++, light++) {
        if (light->x10 != 0 && light->xC != 0) {
            u16 *list = light->xC + light->x8;
            func_003D0A08(list, list + light->xA, i);
            light->x8 = 0;
            light->xA = 0;
        }
    }
}
/* localdecomp:end func_L01_00425198 */
