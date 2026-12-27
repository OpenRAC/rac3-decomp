#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/scene_start.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/sound.h"
#include "structs/system_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern CutscenePlayback cutscene_playback;
s32 play_movie(s32);
extern void moby_anim_keys();
extern void front_scene_load_set(s32);
extern void scene_update_mobys(void);
extern s32 scene_finished_count;
extern s32 scene_current_index[];
typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 unk_40;
} S_003B8700;

/* localdecomp:start func_003BE1D8 */
extern SceneUpdateMobysSceneLoadState D_16C580;
extern void screen_scene_data_setup(s32);
/*
 * Loads a scene and makes it current: resets the word of the state and uploads the scene's first
 * set.
 */
void scene_start(s32 scene) {
    screen_scene_data_setup(scene);
    D_16C580.scene = scene;
    D_16C580.pvar = 0;
    front_scene_load_set(0);
}
/* localdecomp:end func_003BE1D8 */

/* localdecomp:start func_003BE218 */
/* Switches to another scene while the screen is running: loads it, poses its mobys and resolves
   their animation frame data. */
void scene_switch(s32 scene) {
    s32 i;
    screen_scene_data_setup(scene);
    D_16C580.scene = scene;
    front_scene_load_set(0);
    scene_update_mobys();
    for (i = 0; i < cutscene_playback.actor_count; i++) {
        if (cutscene_playback.actors[i] != 0) {
            moby_anim_keys(cutscene_playback.actors[i]);
        }
    }
}
/* localdecomp:end func_003BE218 */

/* localdecomp:start func_003BE2A8 */
 
/* Returns the number of the current scene. */
s32 scene_get_current(void) {
    return scene_current_index[0];
}
/* localdecomp:end func_003BE2A8 */

/* localdecomp:start func_003BE2B8 */
extern s32 scene_frame_count[];
/* Returns the current scene's frame counter. */
s32 scene_get_frame(void) {
    return scene_frame_count[0];
}
/* localdecomp:end func_003BE2B8 */

/* localdecomp:start func_003BE2C8 */
/* Returns how many times a scene has reached its end. */
s32 scene_get_finished_count(void) { return scene_finished_count; }
/* localdecomp:end func_003BE2C8 */
