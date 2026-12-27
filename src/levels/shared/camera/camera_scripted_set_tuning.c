#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/moby.h"
#include "structs/camera.h"

/* localdecomp:start func_L22_003F21E8 */

extern struct GameCamera game_camera[];

/*
 * Writes six tuning values into the data of entry i of `game_camera` (probably a camera): a, b and
 * c into the block at its moby's +0x70, and d, e and f into the part of that block starting.
 */
void camera_scripted_set_tuning(s32 i, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    struct GameCamera *entry = &game_camera[i];
    struct Moby *cam_moby = entry->update_cur;
    struct CameraScriptedSetRecord2 *v = (struct CameraScriptedSetRecord2 *)(*(u8 **)&cam_moby->ground_offset + 48);
    struct CameraScriptedSetRecord *w;
    v->unk_20 = e;
    v->unk_24 = d;
    v->unk_28 = f;
    w = (struct CameraScriptedSetRecord *)*(u8 **)&cam_moby->ground_offset;
    w->unk_10 = b;
    w->unk_14 = a;
    w->unk_18 = c;
}
/* localdecomp:end func_L22_003F21E8 */
