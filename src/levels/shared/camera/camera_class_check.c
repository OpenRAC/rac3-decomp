#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003F3D10 */
typedef struct { s32 a, b, c, d, e; } CameraClassHandlers;
extern CameraClassHandlers camera_mode_table[];
/* Calls the function at +0x10 of the camera object's class-table entry (index at +0x8C) with the
   object, if the class has one. */
void camera_class_check(u8 *camera_object) {
    void (*handler)(u8 *) = (void (*)(u8 *))camera_mode_table[*(s16 *)(camera_object + 0x8C)].e;
    if (handler != 0) {
        handler(camera_object);
    }
}
/* localdecomp:end func_L01_003F3D10 */
