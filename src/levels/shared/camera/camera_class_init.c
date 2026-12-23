#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003F3740 */
extern u8 camera_transform[];

/* Clears word +0x98 (probably the collision data pointer) of the moby held at +0x124 of the
   player's camera, if there is one. */
void camera_moby_collision_disable(s32 player) {
    u8 *camera = camera_transform + player * 0x460;
    u8 *moby = *(u8 **)(camera + 0x124);
    if (moby != 0) {
        *(s32 *)(moby + 0x98) = 0;
    }
}
/* localdecomp:end func_L01_003F3740 */

/* localdecomp:start func_L01_003F3768 */
extern u8 camera_transform[];

/* Sets word +0x98 (probably the collision data pointer) of the moby at +0x124 of the player's
   camera back to the value its class gives (class +0x10). */
void camera_moby_collision_restore(s32 player) {
    u8 *p;

    p = camera_transform + player * 0x460;
    p = *(u8 **)(p + 0x124);
    if (p != 0) {
        *(s32 *)(p + 0x98) = *(s32 *)(*(u8 **)(p + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L01_003F3768 */

/* localdecomp:start func_L01_003F37A0 */
typedef struct { s32 a, b, c, d, e; } CameraClassHandlers;
extern CameraClassHandlers camera_mode_table[];
/* Calls the function at +8 of the camera object's class-table entry (index at +0x8C) with the
   object, if the class has one; probably its initializer. */
void camera_class_init(u8 *camera_object) {
    void (*handler)(u8 *) = (void (*)(u8 *))camera_mode_table[*(s16 *)(camera_object + 0x8C)].c;
    if (handler != 0) {
        handler(camera_object);
    }
}
/* localdecomp:end func_L01_003F37A0 */
