#include "common.h"

/* localdecomp:start func_L01_003F3740 */
extern u8 D_L01_001E2A40[];

/* Clears word +0x98 (probably the collision data pointer) of the moby held at +0x124 of the
   player's camera, if there is one. */
void func_L01_003F3740(s32 player) {
    u8 *camera = D_L01_001E2A40 + player * 0x460;
    u8 *moby = *(u8 **)(camera + 0x124);
    if (moby != 0) {
        *(s32 *)(moby + 0x98) = 0;
    }
}
/* localdecomp:end func_L01_003F3740 */

/* localdecomp:start func_L01_003F3768 */
extern u8 D_L01_001E2A40[];

/* Sets word +0x98 (probably the collision data pointer) of the moby at +0x124 of the player's
   camera back to the value its class gives (class +0x10). */
void func_L01_003F3768(s32 player) {
    u8 *p;

    p = D_L01_001E2A40 + player * 0x460;
    p = *(u8 **)(p + 0x124);
    if (p != 0) {
        *(s32 *)(p + 0x98) = *(s32 *)(*(u8 **)(p + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L01_003F3768 */

/* localdecomp:start func_L01_003F37A0 */
typedef struct { s32 a, b, c, d, e; } S_37D000;
extern S_37D000 D_L01_002F7680[];
/* Calls the function at +8 of the camera object's class-table entry (index at +0x8C) with the
   object, if the class has one; probably its initializer. */
void func_L01_003F37A0(u8 *camera_object) {
    void (*handler)(u8 *) = (void (*)(u8 *))D_L01_002F7680[*(s16 *)(camera_object + 0x8C)].c;
    if (handler != 0) {
        handler(camera_object);
    }
}
/* localdecomp:end func_L01_003F37A0 */
