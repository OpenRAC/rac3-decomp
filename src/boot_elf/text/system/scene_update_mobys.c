#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/scene_update_mobys.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/sound.h"
#include "structs/system_types.h"
#include "structs/ui_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
s32 play_movie(s32);

/* localdecomp:start func_003BDE10 */
extern CutscenePlayback cutscene_playback_003BDE10;
extern void vec_scale(f32 *, void *, f32);
extern void moby_anim_keys();
extern void moby_update_bounds();
extern void scene_moby_add_engine_glow(u8 *);
/*
 * Poses every moby in the scene for the current scene frame. Positions come from a per-moby key
 * list in its pvars at half the frame rate, blending halfway on odd frames; the animation frames
 * are set to match, and mobys of certain classes also get the engine glow. PROVISIONAL, VU0
 * j-constraint form.
 */
void scene_update_mobys(void) {
    s32 i;
    for (i = 0; i < cutscene_playback_003BDE10.actor_count; i++) {
        vu0_v4 a, b;
        vu0_q x, y, r;
        struct Moby *moby = cutscene_playback_003BDE10.actors[i];
        s32 frame = cutscene_playback_003BDE10.chunk_frame;
        s32 key = frame >> 1;
        u8 *keys = moby->pvar;
        s32 class_id;
        moby->anim_time = (f32)(frame & 1) * 0.5f;
        vec_scale(&a.x, keys + key * 16, 1.0f - moby->anim_time);
        vec_scale(&b.x, keys + (key + 1) * 16, moby->anim_time);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&a));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(r));
        moby->prev_seq = ((SceneUpdateMobysSceneMobyClass *)moby->pclass)->c - 1;
        moby->cur_seq = ((SceneUpdateMobysSceneMobyClass *)moby->pclass)->c - 1;
        moby->prev_key = key;
        moby->cur_key = key + 1;
        moby_anim_keys(moby);
        moby->lod_dist = 0xFF;
        moby->bounds_frame = 0xFF;
        moby->draw_dist = 0x1FF;
        moby_update_bounds(moby);
        moby->prev_seq = ((SceneUpdateMobysSceneMobyClass *)moby->pclass)->c - 1;
        moby->cur_seq = ((SceneUpdateMobysSceneMobyClass *)moby->pclass)->c - 1;
        class_id = moby->oclass;
        if (class_id == 10 || class_id == 0x19C9 || class_id == 0x1159 || class_id == 0x57 || class_id == 0x259 || class_id == 0x1F6B) {
            scene_moby_add_engine_glow((u8 *)moby);
        }
    }
}
/* localdecomp:end func_003BDE10 */


/* localdecomp:start func_003BDFB0 */
extern void front_scene_load_set(s32);
extern void screen_sound_play(s32);
extern s32 scene_apply_camera_key(void);
extern void scene_update_mobys(void);
extern s32 scene_finished_count;
extern s32 scene_current_index[];
extern CutscenePlayback cutscene_playback_003BDFB0[];
/* Advances the current scene by one frame, starting its sound on the first frame and updating
   the camera and mobys. Returns 1, and counts the scene as finished, once the frame counter has
   passed the scene's length; from frame 0x50 it also loads the next set through `front_scene_load_set`
   every frame. */
s32 scene_update(void) {
    CutscenePlayback *scene = cutscene_playback_003BDFB0;
    s32 frame;
    s32 next_set;
    s32 finished;

    finished = 0;
        scene->chunk_frame = scene->chunk_frame + 1;
        frame = scene->frame + 1;
        scene->frame = frame;
    if (frame == 1) {
        screen_sound_play(scene_current_index[0]);
    }
    if (scene->length >= scene->frame) {
        if (scene->chunk_frame >= 0x50) {
            next_set = scene->chunk + 1;
            scene->chunk = next_set;
            front_scene_load_set(next_set);
        }
        scene_apply_camera_key();
        scene_update_mobys();
    } else {
        finished = 1;
        scene_finished_count = scene_finished_count + 1;
    }
    return finished;
}
/* localdecomp:end func_003BDFB0 */
