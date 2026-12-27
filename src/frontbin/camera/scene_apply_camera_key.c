#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/camera/scene_apply_camera_key.h"
#include "structs/cutscene.h"
#include "structs/frontbin_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/camera_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


/* localdecomp:start func_003BD648 */
extern CutscenePlayback cutscene_playback;
extern f32 render_view_fov_tangent[];
typedef struct {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ vu0_q q;
    /* 0x150 */ u8 p1[0x10];
    /* 0x160 */ f32 m[3][4];
} SceneKeyCameraView;
extern u8 front_render_camera[];
extern void view_projection_setup();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);


/* Sets the camera from the current scene's camera track: copies the position of the 32-byte key
   selected by the scene frame, builds the orientation from its three angles and stores the key's
   fourth float (probably the field of view). Returns whether the key's byte at 0xC is set. */
s32 scene_apply_camera_key(void) {
    f32 rotation[16];
    SceneKeyCameraView *camera;
    CutscenePlayback *scene = &cutscene_playback;
    struct SceneApplyCameraRecord2 *key = scene->camera_keys + scene->chunk_frame * 32;
    f32 *angles = &key->angles_x;
    s32 key_flag = *(u8 *)&key->unk_00.w != 0;
    render_view_fov_tangent[0] = angles[3];
    view_projection_setup();
    *(vu0_q *)&((ViewMatricesData *)front_render_camera)->unk_140 = *(vu0_q *)&key->unk_00;
    func_12FF40(rotation);
    func_130088(rotation, rotation, key->angles_x);
    func_130130(rotation, rotation, angles[1]);
    func_12FFE0(rotation, rotation, angles[2]);
    camera = (SceneKeyCameraView *)front_render_camera;
    camera->m[0][0] = -rotation[8];
    camera->m[1][0] = -rotation[0];
    camera->m[2][0] = rotation[4];
    camera->m[0][1] = -rotation[9];
    camera->m[1][1] = -rotation[1];
    camera->m[2][1] = rotation[5];
    camera->m[0][2] = -rotation[10];
    camera->m[1][2] = -rotation[2];
    camera->m[2][2] = rotation[6];
    return key_flag;
}
/* localdecomp:end func_003BD648 */
