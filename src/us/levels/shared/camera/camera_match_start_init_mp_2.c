#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"


/* localdecomp:start func_L39_005726D0 */
extern struct LevelCamerasMp *level_cameras_mp_us;
extern u8 *func_L39_00577EE8(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x46];
    /* 0x46 */ s16 unk_46;
} CameraMatchStartInitMp2Item;

typedef struct {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s16 unk_84;
} CameraMatchStartInitMp2Object;



/* Looks up an object with func_L39_00577EE8(0, 0x21) and sets field 0x46 of its table item to 30. */
void camera_match_start_fade_out_mp_us(void) {
    CameraMatchStartInitMp2Object *object = func_L39_00577EE8(0, 0x21);
    s32 index = object->unk_84;
    CameraMatchStartInitMp2Item *item = (u8 *)level_cameras_mp_us[index].info;
    item->unk_46 = 30;
}
/* localdecomp:end func_L39_005726D0 */
