#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003F3698 */
typedef struct {
    u8 pad[80];
    u8 *current;
    u8 pad2[1120 - 84];
} Slot;

extern Slot camera_transform[];

/* Asks the player's current camera object to end: sets its ending flag (+0x7E) and clears its
   asked_for flag (+0x7D). */
void camera_current_end(s32 player) {
    Slot *camera = &camera_transform[player];
    *(s16 *)(camera->current + 126) = 1;
    *(camera->current + 125) = 0;
}
/* localdecomp:end func_L01_003F3698 */
