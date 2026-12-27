#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"


/* declared by functions of L18_00350FB0.c, which this file was cut from */

/* localdecomp:start func_L18_00352BE0 */

extern struct GameCameraBlock game_camera_block_l18_us[];
extern void func_L18_00402F60(s32, s32);
extern s32 func_L18_004B9918(s32, s32, void *);

/* Feedback for the vehicle taking a hit: starts rumble 18, writes values into the camera block
   that probably set off a screen shake, and plays the moby's sound 6. */
void vehicle_hit_feedback_us(void *obj) {
    ((s32 (*)(s32, s32))func_L18_00402F60)(18, 0);
    game_camera_block_l18_us[2].unk_08 = 30;
    game_camera_block_l18_us[3].unk_08 = 30;
    game_camera_block_l18_us[2].unk_00 = 0.5f;
    game_camera_block_l18_us[3].unk_00 = 0.2f;
    game_camera_block_l18_us[4].unk_00 = 0.02f;
    game_camera_block_l18_us[4].unk_08 = 30;
    game_camera_block_l18_us[2].unk_0C = 0;
    func_L18_004B9918(6, 0, obj);
}
/* localdecomp:end func_L18_00352BE0 */
