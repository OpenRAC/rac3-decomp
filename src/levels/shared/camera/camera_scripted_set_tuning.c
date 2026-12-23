#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L22_003F21E8 */
typedef struct {
    u8 pad[80];
    u8 *obj;
    u8 pad2[1120 - 84];
} GameCameraModeRef;

extern GameCameraModeRef game_camera[];

/* Writes six tuning values into the data of entry i of `game_camera` (probably a camera): a, b
   and c into the block at its moby's +0x70, and d, e and f into the part of that block starting
   at +0x30. */
void camera_scripted_set_tuning(s32 i, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    GameCameraModeRef *entry = &game_camera[i];
    u8 *cam_moby = entry->obj;
    f32 *v = (f32 *)(*(u8 **)(cam_moby + 112) + 48);
    f32 *w;
    v[8] = e;
    v[9] = d;
    v[10] = f;
    w = (f32 *)*(u8 **)(cam_moby + 112);
    w[4] = b;
    w[5] = a;
    w[6] = c;
}
/* localdecomp:end func_L22_003F21E8 */
