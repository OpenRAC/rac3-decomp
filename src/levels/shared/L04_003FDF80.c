#include "common.h"

/* localdecomp:start func_L04_003FDF80 */
typedef struct {
    u8 pad[1120];
} Ent1120;
extern Ent1120 D_L04_001E2840[];

/* Sets the flag byte at +0x88 of a viewport's current camera. */
void func_L04_003FDF80(s32 viewport) {
    u8 *camera_state = (u8 *)&D_L04_001E2840[viewport];
    (*(u8 **)(camera_state + 80))[136] = 1;
}
/* localdecomp:end func_L04_003FDF80 */
