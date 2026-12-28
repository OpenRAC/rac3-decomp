#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"

/* localdecomp:start func_L01_003E6E60 */
extern u8 camera_transform_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *camera_obj;
} CameraSetExtraYawEntry;


/* Sets the angle and the scaled vertical and horizontal values (converted from degrees) in the
 * parts block of the object of table entry `index`, only when that object's field at 134 is 0. */
void camera_set_extra_yaw_us(s32 index, f32 angle, f32 vertical, f32 horizontal) {
    CameraSetExtraYawEntry *entry = camera_transform_us + index * 1120;
    struct CameraSetExtraYawObject *object = entry->camera_obj;
    if (object->unk_86 == 0) {
        struct CameraSetExtraLookup *parts = ((u8 *)object->unk_70) + 32;
        parts->yaw = angle;
        parts->unk_34 = vertical * (3.1415927f / 180.0f) * 0.0002777777845f;
        parts->unk_38 = horizontal * (3.1415927f / 180.0f) * 0.0002777777845f;
    }
}
/* localdecomp:end func_L01_003E6E60 */
