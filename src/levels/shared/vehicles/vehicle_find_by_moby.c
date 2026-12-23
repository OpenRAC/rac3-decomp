#include "common.h"

/* localdecomp:start func_L39_00668620 */
typedef struct { s32 id; u8 p4[0x2CC]; s32 moby; u8 p2D4[0x340 - 0x2D4]; } E_665D48;
extern s32 D_L39_002461F8;
extern E_665D48 D_L39_00337700[];
/* Returns the vehicle whose moby is the given one, or 0. */
E_665D48 *func_L39_00668620(s32 moby) {
    s32 i;
    E_665D48 *vehicle;
    for (i = 0; i < D_L39_002461F8; i++) {
        vehicle = &D_L39_00337700[i];
        if (vehicle->moby == moby) return vehicle;
    }
    return 0;
}
/* localdecomp:end func_L39_00668620 */
