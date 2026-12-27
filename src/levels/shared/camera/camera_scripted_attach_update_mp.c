#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"

/* localdecomp:start func_L39_00570C98 */
extern void camera_scripted_move(struct CameraScriptedRecord *);
extern void camera_move_collide(s32, u8 *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
} CameraScriptedAttachUpdateMpScriptData;


/*
 * Runs the camera object's common update; while the owner stored in its data is set, clears the
 * object's byte and moves the player's camera to its position with a swept sphere of radius 0.5.
 */
void camera_scripted_attach_update_mp(struct CameraScriptedRecord *camera_object) {
    CameraScriptedAttachUpdateMpScriptData *script_data = (u8 *)camera_object->camera_data + 224;
    camera_scripted_move(camera_object);
    if (script_data->unk_40) {
        camera_object->unk_89 = 0;
        camera_move_collide(camera_object->player, &camera_object->position, 0.5f);
    }
}
/* localdecomp:end func_L39_00570C98 */
