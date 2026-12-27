#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/globals_camera.h"


/* localdecomp:start func_L39_00570200 */
extern struct GameCamera mp_game_cameras[];
extern struct LevelCamerasMp *level_cameras_mp;
#include "structs/camera.h"
/* Copies one quadword (a 4-float vector) from source to dest. */
static __inline__ void copy_003EB438(void *dest, void *source) { *(vu0_q *)dest = *(vu0_q *)source; }
/* Returns the address of the camera's copy of the hero's position. */
static __inline__ vu0_q *hero_pos_003EB438(struct GameCamera *camera) { return (vu0_q *)&camera->hero_pos; }
/* camera_scripted_set: switches player's camera to the scripted camera (mode 5) at a position
   and facing; kind 3 starts from the old pose aimed at the hero; no_look_timer = 2 */
void camera_scripted_set_mp(s32 player, vu0_q *position, vu0_q *facing, s32 mode, s32 value, s32 owner) {
    extern struct CameraScriptedRecord *camera_find_by_class(s32, s32);
    extern void camera_switch(struct CameraScriptedRecord *, s32);
    extern s32 position_to_spherical(u8 *, vu0_q *, vu0_q *);
    f32 new_position[4] __attribute__((aligned(16)));
    f32 new_angles[4] __attribute__((aligned(16)));
    f32 old_position[4] __attribute__((aligned(16)));
    f32 old_angles[4] __attribute__((aligned(16)));
    struct CameraScriptedRecord *scripted_camera = camera_find_by_class(player, 5);
    u8 *record_pvars = (u8 *)level_cameras_mp[scripted_camera->unk_84].info;
    struct CameraScriptedCameraData *camera_data;
    struct CameraScriptedRecord6 *sub;
    copy_003EB438(new_position, position);
    copy_003EB438(new_angles, facing);
    copy_003EB438(old_position, &((struct GameCamera *)mp_game_cameras)[player].position);
    copy_003EB438(old_angles, &((struct GameCamera *)mp_game_cameras)[player].angles);
    camera_switch(scripted_camera, mode == 4);
    scripted_camera->unk_7D = 1;
    camera_data = scripted_camera->camera_data;
    sub = &camera_data->unk_E0;
    *(vu0_q *)&scripted_camera->position = *(vu0_q *)new_position;
    copy_003EB438(&((struct GameCamera *)mp_game_cameras)[player].position, new_position);
    *(vu0_q *)&scripted_camera->from = *(vu0_q *)new_angles;
    *(vu0_q *)&camera_data->unk_80 = *(vu0_q *)new_position;
    *(vu0_q *)&camera_data->unk_90 = *(vu0_q *)new_angles;
    sub->owner = owner;
    scripted_camera->mode = mode;
    record_pvars[0x20] = 0;
    if (mode == 2) goto set_value;
    if (mode == 3) {
        sub->unk_44 = 1.0f;
        sub->unk_48 = 0;
        *(vu0_q *)&scripted_camera->position = *(vu0_q *)old_position;
        *(vu0_q *)&scripted_camera->from = *(vu0_q *)old_angles;
        copy_003EB438((u8 *)camera_data + 0x110, &((struct GameCamera *)mp_game_cameras)[player].hero_pos);
        position_to_spherical((u8 *)camera_data+0xFC, (vu0_q *)old_position, hero_pos_003EB438(&((struct GameCamera *)mp_game_cameras)[player]));
set_value:
        sub->unk_04 = value;
        camera_data->unk_E0 = value;
    }
}
/* localdecomp:end func_L39_00570200 */
