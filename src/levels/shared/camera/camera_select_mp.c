#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x30];
    f32 pos[3];
    u8 pad3C[0x28];
    f32 last[3];
    u8 pad70[0x1C];
    s16 kind;
    u8 pad8E[0x22];
} CameraObjectMp;
typedef struct {
    u8 pad0[0x50];
    CameraObjectMp *cur;
    u8 pad54[0x460 - 0x54];
} PlayerCameraMp;
typedef struct {
    s32 e[5];
} CameraClassRowMp;
typedef void (*ObjFn_005796D0)(CameraObjectMp *);

/* localdecomp:start func_L39_005796D0 */
extern PlayerCameraMp mp_game_cameras[];
extern CameraObjectMp camera_objects[];
extern u8 camera_object_used[];
extern CameraClassRowMp camera_mode_table[];

extern void camera_class_check(CameraObjectMp *);
extern s32 camera_mode_eligible_mp(s32, CameraObjectMp *, CameraObjectMp *);
extern void camera_switch(CameraObjectMp *, s32);
extern void func_00382D48(s32, void *);
extern void camera_view_callbacks_run_mp(s32);

/* Picks the player's camera for this frame: runs the current mode's check, switches to any
   eligible mode object, runs the chosen mode's update, remembers its position and runs the
   queued callbacks. Returns -1. */
s32 camera_select_mp(s32 player) {
    CameraObjectMp *chosen = ((PlayerCameraMp *)((u8 *)mp_game_cameras + player * 0x460))->cur;
    s32 switched;
    s32 i;
    ObjFn_005796D0 update_fn;
    CameraObjectMp *o;
    u8 *act;

    camera_class_check(chosen);
    switched = 0;
    for (i = 0; i < 48; i++) {
        if (camera_object_used[player * 48 + i] != 0 && &camera_objects[player * 48 + i] != chosen && camera_mode_eligible_mp(player, &camera_objects[player * 48 + i], chosen)) {
            chosen = &camera_objects[player * 48 + i];
            switched = 1;
        }
    }
    if (switched) camera_switch(chosen, 0);
    update_fn = (ObjFn_005796D0)camera_mode_table[chosen->kind].e[3];
    func_00382D48(player, chosen);
    if (update_fn != 0) update_fn(chosen);
    {
        f32 *src = chosen->pos;
        f32 *dst = chosen->last;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
    camera_view_callbacks_run_mp(player);
    return -1;
}
/* localdecomp:end func_L39_005796D0 */
