#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "structs/moby.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_00573158 */

extern struct GameCamera mp_game_cameras[];
extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 mp_menu_frame_count_l39;

typedef struct {
    /* 0x000 */ u8 pad_00[0x458];
    /* 0x458 */ s32 unk_458;
} CameraClass20CheckMpCamera;

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraClass20CheckMpCurrent;

typedef struct {
    /* 0x00 */ u8 pad_00[0xFC];
    /* 0xFC */ s32 unk_FC;
} CameraClass20CheckMpHeroCopy;




/* Condition of a camera mode: returns 1 when camera class 0x20 is requested, the current camera
   is class 0 and the game mode is 0. In the first two frames of the mode it also sets the
   camera's reset timer to 1. */
s32 camera_class_20_check_mp(struct Moby *camera_object, CameraClass20CheckMpCurrent *current) {
    u8 *camera = (u8 *)&mp_game_cameras[*(s32 *)&camera_object->prev_state];
    CameraClass20CheckMpHeroCopy *hero_copy = camera + 0x150;

    if (mp_current_mode == 0 && hero_copy->unk_FC == 0x20 && current->unk_86 == 0) {
        if (mp_menu_frame_count_l39 < 2) {
            ((CameraClass20CheckMpCamera *)camera)->unk_458 = 1;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00573158 */
