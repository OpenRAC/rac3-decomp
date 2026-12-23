#include "common.h"

/* localdecomp:start func_L39_00570C98 */
extern void func_L01_003EBA68(u8 *);
extern void func_L01_003F6048(s32, u8 *, f32);

/* Runs the camera object's common update; while the owner stored in its data is set, clears the
   object's byte at +0x89 and moves the player's camera to its position with a swept sphere of
   radius 0.5. */
void func_L39_00570C98(u8 *camera_object) {
    u8 *script_data = (u8 *)*(s32 *)(camera_object + 112) + 224;
    func_L01_003EBA68(camera_object);
    if (*(s32 *)(script_data + 64)) {
        camera_object[137] = 0;
        func_L01_003F6048(*(s32 *)(camera_object + 148), camera_object + 48, 0.5f);
    }
}
/* localdecomp:end func_L39_00570C98 */
