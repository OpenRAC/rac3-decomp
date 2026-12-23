#include "common.h"

/* localdecomp:start func_L01_003F34E0 */
extern u8 D_L01_001E2FD0[];

/* Returns the player's camera object of the given class, searching the 48 objects of 0xB0 bytes
   in that player's block, or 0 if there is none. */
u8 *func_L01_003F34E0(s32 player, s32 camera_class) {
    u8 *camera_object = D_L01_001E2FD0 + player * 8448;
    s32 i;
    for (i = 0; i < 48; i++) {
        if (*(s16 *)(camera_object + 134) == camera_class) {
            return camera_object;
        }
        camera_object += 176;
    }
    return 0;
}
/* localdecomp:end func_L01_003F34E0 */
