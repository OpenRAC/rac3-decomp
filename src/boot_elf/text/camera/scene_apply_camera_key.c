#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/scene_apply_camera_key.h"
#include "structs/cutscene.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/ui_types.h"
#include "structs/system_types.h"
#include "structs/camera_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern void view_projection_setup();
s32 play_movie(s32);

/* localdecomp:start func_003BDA00 */
extern CutscenePlayback cutscene_playback;
extern f32 render_view_fov_tangent[];
typedef struct {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ vu0_q q;
    /* 0x150 */ u8 p1[0x10];
    /* 0x160 */ f32 m[3][4];
} SceneCamera;
extern u8 view_matrices[];
extern void matrix_unit(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);


/* Sets the camera from the current scene's camera track: copies the position of the 32-byte key
   selected by the scene frame, builds the orientation from its three angles and stores the key's
   fourth float (probably the field of view). Returns whether the key's byte at 0xC is set. */
s32 scene_apply_camera_key(void) {
    f32 rotation[16];
    SceneCamera *camera;
    CutscenePlayback *scene = &cutscene_playback;
    struct SceneApplyCameraRecord *key = scene->camera_keys + scene->chunk_frame * 32;
    f32 *angles = &key->angles_x;
    s32 key_flag = *(u8 *)&key->unk_00.w != 0;
    render_view_fov_tangent[0] = angles[3];
    view_projection_setup();
    *(vu0_q *)&((ViewMatricesData *)view_matrices)->unk_140 = *(vu0_q *)&key->unk_00;
    matrix_unit(rotation);
    func_130088(rotation, rotation, key->angles_x);
    func_130130(rotation, rotation, angles[1]);
    func_12FFE0(rotation, rotation, angles[2]);
    camera = (SceneCamera *)view_matrices;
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
/* localdecomp:end func_003BDA00 */
