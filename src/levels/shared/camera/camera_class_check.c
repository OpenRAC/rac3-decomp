#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/shared.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_003F3D10 */
extern struct CameraModeTable camera_mode_table[];
/*
 * Calls the function of the camera object's class-table entry (index) with the object, if the
 * class has one.
 */
void camera_class_check(struct CameraModeEligibleRecord *camera_object) {
    void (*handler)(u8 *) = (void (*)(u8 *))camera_mode_table[camera_object->camera_type_index].unk_10;
    if (handler != 0) {
        handler(camera_object);
    }
}
/* localdecomp:end func_L01_003F3D10 */
