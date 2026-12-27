#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003F34E0 */
extern u8 camera_objects[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraFindByClassCameraObject;


/* Returns the player's camera object of the given class, searching the 48 objects of 0xB0 bytes
   in that player's block, or 0 if there is none. */
u8 *camera_find_by_class(s32 player, s32 camera_class) {
    u8 *camera_object = camera_objects + player * 8448;
    s32 i;
    for (i = 0; i < 48; i++) {
        if (((CameraFindByClassCameraObject *)camera_object)->unk_86 == camera_class) {
            return camera_object;
        }
        camera_object += 176;
    }
    return 0;
}
/* localdecomp:end func_L01_003F34E0 */
