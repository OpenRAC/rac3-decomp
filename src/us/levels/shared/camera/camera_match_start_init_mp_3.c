#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"

typedef struct {
    u8 pad0[0x46];
    s16 timer;
    s16 age;
} Object;


/* localdecomp:start func_L39_00572710 */
extern struct LevelCamerasMp *level_cameras_mp_us;
extern u8 *func_L39_00577EE8(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s16 unk_84;
} CameraMatchStartInitMp3Current;


/* Looks up an object's age and timer from the entry chosen by func_L39_00577EE8(0, 0x21); returns 1
 * if age >= 0x97 (in mode 0 also requires the timer to be 0 or less), else 0. */
s32 camera_match_start_is_done_mp_us(s32 mode) {
    CameraMatchStartInitMp3Current *current = func_L39_00577EE8(0, 0x21);
    s32 result = 0;
    s32 index = current->unk_84;
    Object *object = (Object *)level_cameras_mp_us[index].info;
    if (mode != 0) {
        if (object->age >= 0x97) {
            goto yes;
        }
        goto done;
    } else {
        if (object->age < 0x97) {
            goto done;
        }
        if (object->timer > 0) {
            goto done;
        }
    }
yes:
    result = 1;
done:
    return result;
}
/* localdecomp:end func_L39_00572710 */
