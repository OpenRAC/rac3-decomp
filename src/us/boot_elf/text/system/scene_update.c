#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/globals_vehicles.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `scene_update` in src/boot_elf/text/system/scene_update_mobys.c: (boot_elf):
 * 80 -> 96.
 */
/* localdecomp:start func_U_003BDEC0 */
extern void front_scene_load_set(s32);
extern void screen_sound_play(s32);
extern s32 scene_apply_camera_key(void);
extern void scene_update_mobys(void);
extern s32 scene_finished_count_us;
extern s32 scene_current_index_us[];
extern CutscenePlayback cutscene_playback_us[];

/*
 * Goes to the next frame of the scene: loads the next set of data every 96 frames, applies the
 * camera key and updates the mobys. Returns 1 after the last frame.
 */
s32 scene_advance_frame_us(void) {
    CutscenePlayback *p = cutscene_playback_us;
    s32 frame;
    s32 scene_index;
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
            scene_index = p->chunk + 1;
            p->chunk = scene_index;
            front_scene_load_set(scene_index);
        }
        scene_apply_camera_key();
        scene_update_mobys();
    } else {
        var_17 = 1;
        scene_finished_count_us = scene_finished_count_us + 1;
    }
    return var_17;
}
/* localdecomp:end func_U_003BDEC0 */
