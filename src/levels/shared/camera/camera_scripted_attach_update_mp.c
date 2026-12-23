#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00570C98 */
extern void camera_scripted_move(u8 *);
extern void camera_move_collide(s32, u8 *, f32);

/* Runs the camera object's common update; while the owner stored in its data is set, clears the
   object's byte at +0x89 and moves the player's camera to its position with a swept sphere of
   radius 0.5. */
void camera_scripted_attach_update_mp(u8 *camera_object) {
    u8 *script_data = (u8 *)*(s32 *)(camera_object + 112) + 224;
    camera_scripted_move(camera_object);
    if (*(s32 *)(script_data + 64)) {
        camera_object[137] = 0;
        camera_move_collide(*(s32 *)(camera_object + 148), camera_object + 48, 0.5f);
    }
}
/* localdecomp:end func_L39_00570C98 */
