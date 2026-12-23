#include "common.h"

/* localdecomp:start func_L01_003F3D10 */
typedef struct { s32 a, b, c, d, e; } S_37D000;
extern S_37D000 D_L01_002F7680[];
/* Calls the function at +0x10 of the camera object's class-table entry (index at +0x8C) with the
   object, if the class has one. */
void func_L01_003F3D10(u8 *camera_object) {
    void (*handler)(u8 *) = (void (*)(u8 *))D_L01_002F7680[*(s16 *)(camera_object + 0x8C)].e;
    if (handler != 0) {
        handler(camera_object);
    }
}
/* localdecomp:end func_L01_003F3D10 */
