#include "common.h"
#include "names/us/frontbin.h"
#include "structs/system_types.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `scene_update` in src/frontbin/system/scene_update_mobys.c: (frontbin): 80 ->
 * 96.
 */
/* localdecomp:start func_U_003B8700 */
extern void front_scene_load_set(s32);
extern void screen_sound_play(s32);
extern s32 scene_apply_camera_key(void);
extern void scene_update_mobys(void);
extern s32 scene_finished_count_us;
extern s32 scene_current_index_us[];
extern CutscenePlayback D_U_00225780[];
/* Advances the current scene by one frame, starting its sound on the first frame and updating the
   camera and mobys. Returns 1, and counts the scene as finished, once the frame counter has
   passed the scene's length; from frame 0x60 it also loads the next set through
   `front_scene_load_set` every frame. */
s32 scene_update(void) {
    CutscenePlayback *p = D_U_00225780;
    s32 frame;
    s32 next_set;
    s32 var_17;

    var_17 = 0;
        p->chunk_frame = p->chunk_frame + 1;
        frame = p->frame + 1;
        p->frame = frame;
    if (frame == 1) {
        screen_sound_play(scene_current_index_us[0]);
    }
    if (p->length >= p->frame) {
        if (p->chunk_frame >= 0x60) {
            next_set = p->chunk + 1;
            p->chunk = next_set;
            front_scene_load_set(next_set);
        }
        scene_apply_camera_key();
        scene_update_mobys();
    } else {
        var_17 = 1;
        scene_finished_count_us = scene_finished_count_us + 1;
    }
    return var_17;
}
/* localdecomp:end func_U_003B8700 */
