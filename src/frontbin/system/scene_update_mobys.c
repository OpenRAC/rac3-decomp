#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/scene_update_mobys.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/system_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern CutscenePlayback cutscene_playback;


/* localdecomp:start func_003BDA58 */
extern CutscenePlayback cutscene_playback_003BDA58;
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
    for (i = 0; i < cutscene_playback_003BDA58.actor_count; i++) {
        vu0_v4 a, b;
        vu0_q x, y, r;
        struct Moby *moby = cutscene_playback_003BDA58.actors[i];
        s32 frame = cutscene_playback_003BDA58.chunk_frame;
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
/* localdecomp:end func_003BDA58 */


/* localdecomp:start func_003BDBF8 */
extern void front_scene_load_set(s32);
extern void screen_sound_play(s32);
extern s32 scene_apply_camera_key(void);
extern void scene_update_mobys(void);
__asm__(".extern D_001D8CDC, 4");
extern s32 scene_finished_count;
extern s32 scene_current_index[];
extern CutscenePlayback cutscene_playback_003BDBF8[];
/* Advances the current scene by one frame, starting its sound on the first frame and updating
   the camera and mobys. Returns 1, and counts the scene as finished, once the frame counter has
   passed the scene's length; from frame 0x50 it also loads the next set through `front_scene_load_set`
   every frame. */
s32 scene_update(void) {
    CutscenePlayback *scene = cutscene_playback_003BDBF8;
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
/* localdecomp:end func_003BDBF8 */

extern s32 scene_pool_skip_index;
extern s32 scene_pool_count;
/* localdecomp:start func_003BDCB0 */
__asm__(".extern D_001D8CFC, 4");
__asm__(".extern D_001D8CF8, 4");
extern s32 scene_pool_list_003BDCB0[10] __attribute__((section(".sdata")));
extern s8 scene_pool_used_003BDCB0[10] __attribute__((section(".sdata")));
/* Sets the list of up to 10 scenes that `scene_pool_pick_random` picks from, marks them all unused, and
   records the list length and an index to leave out of the all-used test. */
void scene_pool_set(s32 count, s32 *scenes, s32 skip_index) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (i < count) scene_pool_list_003BDCB0[i] = scenes[i];
        else scene_pool_list_003BDCB0[i] = -1;
        scene_pool_used_003BDCB0[i] = 0;
    }
    scene_pool_skip_index = skip_index;
    scene_pool_count = count;
}
/* localdecomp:end func_003BDCB0 */

extern s8 D_001DA299[];
/* localdecomp:start func_003BDD08 */
/* Clears the ten used marks of the scene list. */
void scene_pool_clear_used(void) {
    s32 i;
    s8 *used;

    i = 9;
    do { used = D_001DA299; } while (0);
    do {
        *used = 0;
        i -= 1;
        used -= 1;
    } while (i >= 0);
}
/* localdecomp:end func_003BDD08 */

typedef struct {
    /* 0x00 */ u8 pad[0x64];
    /* 0x64 */ s32 current_scene;
} S_16C580;
extern S_16C580 D_16C580_003BDD38;
extern u8 scene_pool_used_003BDD38[1];
extern s32 scene_pool_list_003BDD38[2];
extern s32 rand_below(s32);
extern void scene_pool_clear_used(void);
/* localdecomp:start func_003BDD38 */
__asm__(".extern D_001D8CF8, 4");
__asm__(".extern D_001D8CFC, 4");
/* Picks a random scene from the list that has not been used yet and whose index differs from the
   current scene number, marks it used and returns it. The marks are cleared first when every
   entry other than the skipped one has been used. */
s32 scene_pool_pick_random(void) {
    s32 i;
    s32 pick;
    s32 current_scene;
    u8 *used;
    used = scene_pool_used_003BDD38;
    for (i = 0; i < scene_pool_count; i++) {
        if (i != scene_pool_skip_index && *(u8 *)(i + (s32)used) == 0) break;
    }
    if (i == scene_pool_count) scene_pool_clear_used();
    current_scene = D_16C580_003BDD38.current_scene;
    do {
        pick = rand_below(scene_pool_count);
    } while (pick == current_scene || *(u8 *)(pick + (s32)used) != 0);
    do {
        *(u8 *)(pick + used) = 1;
        return scene_pool_list_003BDD38[pick];
    } while (0);
}
/* localdecomp:end func_003BDD38 */

/* localdecomp:start func_003BDE20 */
extern SceneUpdateMobysSceneLoadState D_16C580;
extern void screen_scene_data_setup_003BDE20(s32);
/*
 * Loads a scene and makes it current: resets the word of the state and uploads the scene's first
 * set.
 */
void scene_start(s32 scene) {
    screen_scene_data_setup_003BDE20(scene);
    D_16C580.scene = scene;
    D_16C580.pvar = 0;
    front_scene_load_set(0);
}
/* localdecomp:end func_003BDE20 */

/* localdecomp:start func_003BDE60 */
extern void screen_scene_data_setup_003BDE60(s32);
/* Switches to another scene while the screen is running: loads it, poses its mobys and resolves
   their animation frame data. */
void scene_switch(s32 scene) {
    s32 i;
    screen_scene_data_setup_003BDE60(scene);
    D_16C580.scene = scene;
    front_scene_load_set(0);
    scene_update_mobys();
    for (i = 0; i < cutscene_playback.actor_count; i++) {
        if (cutscene_playback.actors[i] != 0) {
            moby_anim_keys(cutscene_playback.actors[i]);
        }
    }
}
/* localdecomp:end func_003BDE60 */

/* localdecomp:start func_003BDEF0 */
 
/* Returns the number of the current scene. */
s32 scene_get_current(void) {
    return scene_current_index[0];
}
/* localdecomp:end func_003BDEF0 */

/* localdecomp:start func_003BDF00 */
extern s32 scene_frame_count[];
/* Returns the current scene's frame counter. */
s32 scene_get_frame(void) {
    return scene_frame_count[0];
}
/* localdecomp:end func_003BDF00 */

/* localdecomp:start func_003BDF10 */
/* Returns how many times a scene has reached its end. */
s32 scene_get_finished_count(void) { return scene_finished_count; }
/* localdecomp:end func_003BDF10 */

/* From the NTSC decomp's func_003B8A20. */


/* localdecomp:start func_003BDF18 */
extern s32 transition_load_started[];
extern s32 transition_load_progress;
/* Returns 1 when the flag at `transition_load_started` (set when a level transition starts) is nonzero and the
   background load has reached step 2. */
s32 level_load_past_step_2(void)
{
  s32 new_var;
  if (new_var)
  {
    new_var = transition_load_started[0];
  }
  else
  {
    new_var = transition_load_started[0];
  }
  if ((new_var != 0) && (transition_load_progress >= 2))
  {
    return 1;
  }
  return 0;
}
/* localdecomp:end func_003BDF18 */

/* localdecomp:start func_003BDF40 */
/*
 * The retail code addresses the first two through a lui/lo pair that the assembler built from a
 * plain symbol reference (`lui $at` + `sw ..., %lo(sym)($at)`). An unsized array would make gcc
 * split the address itself into a register it allocates ($v0/$a0). So the two are declared sized
 * (gcc leaves the store to the assembler as one macro), with an `.extern X, 16` hint before their
 * first use, so the assembler expands the macro with `lui $at` (as SN's single-pass Ps2EeAs did
 * for a global whose size it had not seen yet). D_001DA5CC is small data and is reached through
 * $gp, as in retail.
 */

extern s32 D_001DA5C4;
extern s32 D_001DA5C8;
__asm__(".extern D_001DA5C4, 16");
__asm__(".extern D_001DA5C8, 16");
extern s32 D_001DA5CC;

/*
 * Resets three words of state: D_001DA5C4 to 0, D_001DA5C8 to -1 and D_001DA5CC to 0. Init the
 * three globals of the "frontbin" state.
 */
void level_load_words_reset(void) {
    s32 v = -1;
    D_001DA5C4 = 0;
    D_001DA5C8 = v;
    D_001DA5CC = 0;
}
/* localdecomp:end func_003BDF40 */

/* localdecomp:start func_003BDF60 */
__asm__(".extern D_001D8CF0, 4");
extern f32 screen_fade_strength;
/* Sets the screen fade for a frame of a timed sequence: fully black outside it, ramping from
   black over the first fade_in frames and back to black over the last fade_out frames, and clear
   in between. */
void screen_fade_update(s32 frame, s32 length, s32 fade_in, s32 fade_out) {
  length = length - 1;
  if (frame <= 0 || frame >= length) {
    screen_fade_strength = 0.0f;
  } else if (fade_in >= frame) {
    screen_fade_strength = (f32)frame / (f32)fade_in;
  } else if (length - fade_out < frame) {
    screen_fade_strength = (f32)(length - frame) / (f32)fade_out;
  } else {
    screen_fade_strength = 1.0f;
  }
  screen_fade_strength = 1.0f - screen_fade_strength;
}
/* localdecomp:end func_003BDF60 */

/* localdecomp:start func_003BE008 */
/* Sets the screen fade amount directly: 0 is clear, 1 is black. */
void screen_fade_set(f32 amount) {
    screen_fade_strength = amount;
}
/* localdecomp:end func_003BE008 */
