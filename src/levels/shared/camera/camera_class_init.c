#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_003F3740 */
extern u8 camera_transform[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x124];
    /* 0x124 */ u8 *moby;
} CameraClassInitCamera;


/*
 * Clears word +0x98 (probably the collision data pointer) of the moby held of the player's camera,
 * if there is one.
 */
void camera_moby_collision_disable(s32 player) {
    CameraClassInitCamera *camera = camera_transform + player * 0x460;
    struct Moby *moby = camera->moby;
    if (moby != 0) {
        moby->collision = 0;
    }
}
/* localdecomp:end func_L01_003F3740 */

/* localdecomp:start func_L01_003F3768 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} CameraMobyCollisionRestoreRecordUnk24;


/*
 * Sets word +0x98 (probably the collision data pointer) of the moby of the player's camera back to
 * the value its class gives (class +0x10).
 */
void camera_moby_collision_restore(s32 player) {
    struct CameraMobyCollisionRestoreRecord *p;

    p = camera_transform + player * 0x460;
    p = p->unk_124;
    if (p != 0) {
        p->unk_98 = ((CameraMobyCollisionRestoreRecordUnk24 *)p->unk_24)->unk_10;
    }
}
/* localdecomp:end func_L01_003F3768 */

/* localdecomp:start func_L01_003F37A0 */
extern struct CameraModeTable camera_mode_table[];
/*
 * Calls the function at +8 of the camera object's class-table entry (index) with the object, if
 * the class has one; probably its initializer.
 */
void camera_class_init(struct CameraModeEligibleRecord *camera_object) {
    void (*handler)(u8 *) = (void (*)(u8 *))camera_mode_table[camera_object->camera_type_index].unk_08;
    if (handler != 0) {
        handler(camera_object);
    }
}
/* localdecomp:end func_L01_003F37A0 */
