#include "common.h"

/* localdecomp:start func_L01_003F3698 */
typedef struct {
    u8 pad[80];
    u8 *current;
    u8 pad2[1120 - 84];
} Slot;

extern Slot D_L01_001E2A40[];

/* Asks the player's current camera object to end: sets its ending flag (+0x7E) and clears its
   asked_for flag (+0x7D). */
void func_L01_003F3698(s32 player) {
    Slot *camera = &D_L01_001E2A40[player];
    *(s16 *)(camera->current + 126) = 1;
    *(camera->current + 125) = 0;
}
/* localdecomp:end func_L01_003F3698 */
