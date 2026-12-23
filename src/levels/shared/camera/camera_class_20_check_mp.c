#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_00573158 */
typedef struct {
    u8 pad0[0x460];
} CameraClass20ViewSlotMp;

extern CameraClass20ViewSlotMp mp_game_cameras[];
extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 mp_menu_frame_count_l39;

/* Condition of a camera mode: returns 1 when camera class 0x20 is requested, the current camera
   is class 0 and the game mode is 0. In the first two frames of the mode it also sets the
   camera's reset timer to 1. */
s32 camera_class_20_check_mp(u8 *camera_object, u8 *current) {
    u8 *camera = (u8 *)&mp_game_cameras[*(s32 *)(camera_object + 0x94)];
    u8 *hero_copy = camera + 0x150;

    if (mp_current_mode == 0 && *(s32 *)(hero_copy + 0xFC) == 0x20 && *(s16 *)(current + 0x86) == 0) {
        if (mp_menu_frame_count_l39 < 2) {
            *(s32 *)(camera + 0x458) = 1;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00573158 */
