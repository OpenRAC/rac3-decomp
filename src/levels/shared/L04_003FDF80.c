#include "common.h"
#include "names/levels/level_04.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L04_003FDF80 */
extern struct CameraTransform camera_transform_marcadia[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *unk_50;
} CameraStateView;


/* Sets the flag byte of a viewport's current camera. */
void func_L04_003FDF80(s32 viewport) {
    CameraStateView *camera_state = (u8 *)&camera_transform_marcadia[viewport];
    (camera_state->unk_50)[136] = 1;
}
/* localdecomp:end func_L04_003FDF80 */
