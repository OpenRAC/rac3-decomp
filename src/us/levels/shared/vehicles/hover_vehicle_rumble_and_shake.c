#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_camera.h"

typedef void (*fn_3C5D58)(u8 *);






/* localdecomp:start func_L09_003C4F18 */
extern struct CameraTransform camera_transform_tyhrranosis_us;
extern void func_L09_00409960(s32, s32);

/* Starts rumble pattern 18 and sets up a 24-frame shake in the camera data; used when the hover
   vehicle takes a hit. */
void hover_vehicle_hit_shake_us(void *a0) {
    ((s32 (*)(s32, s32))func_L09_00409960)(0x12, 0);
    camera_transform_tyhrranosis_us.shake = 0.3f;
    camera_transform_tyhrranosis_us.unk_30 = 0.1f;
    camera_transform_tyhrranosis_us.unk_40 = 0.01f;
    camera_transform_tyhrranosis_us.timer = 0x18;
    camera_transform_tyhrranosis_us.unk_38 = 0x18;
    camera_transform_tyhrranosis_us.unk_48 = 0x18;
    camera_transform_tyhrranosis_us.timer_2C = 0;
}
/* localdecomp:end func_L09_003C4F18 */
