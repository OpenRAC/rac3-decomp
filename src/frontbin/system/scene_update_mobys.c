#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/scene_update_mobys.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } SceneMobyList;
extern SceneMobyList moby_display_holder;


/* localdecomp:start func_003BDA58 */
/* PROVISIONAL, VU0 j-constraint form. */
typedef int Q_3B8560 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B8560;
typedef struct { u8 p0[0xC]; u8 c; } SceneMobyClass;
typedef struct {
    u8 p0[0x10];
    V4_3B8560 v10;
    u8 p20[0x4];
    SceneMobyClass *f24;
    u8 p28[0xA];
    s16 f32;
    u8 p34[0xC];
    u8 f40, f41, f42, f43;
    f32 f44;
    u8 p48[0x19];
    u8 f61, f62;
    u8 p63[0x5];
    u8 *f68;
    u8 p6C[0x3E];
    s16 fAA;
} SceneMoby;
typedef struct { u8 p0[0x38]; s32 f38; u8 p3C[0x8]; s16 n; u8 p46[0x15A]; SceneMoby *slot[1]; } SceneMobyBlock;
extern SceneMobyBlock moby_display_holder_003BDA58;
extern void vec_scale(f32 *, void *, f32);
extern void moby_anim_keys();
extern void moby_update_bounds();
extern void scene_moby_add_engine_glow(u8 *);
/* Poses every moby in the scene for the current scene frame. Positions come from a per-moby key
   list in its pvars at half the frame rate, blending halfway on odd frames; the animation frames
   are set to match, and mobys of certain classes also get the engine glow. */
void scene_update_mobys(void) {
    s32 i;
    for (i = 0; i < moby_display_holder_003BDA58.n; i++) {
        V4_3B8560 a, b;
        Q_3B8560 x, y, r;
        SceneMoby *moby = moby_display_holder_003BDA58.slot[i];
        s32 frame = moby_display_holder_003BDA58.f38;
        s32 key = frame >> 1;
        u8 *keys = moby->f68;
        s32 class_id;
        moby->f44 = (f32)(frame & 1) * 0.5f;
        vec_scale(&a.x, keys + key * 16, 1.0f - moby->f44);
        vec_scale(&b.x, keys + (key + 1) * 16, moby->f44);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Q_3B8560 *)&a));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Q_3B8560 *)&b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(moby->v10) : "j"(r));
        moby->f42 = moby->f24->c - 1;
        moby->f43 = moby->f24->c - 1;
        moby->f40 = key;
        moby->f41 = key + 1;
        moby_anim_keys(moby);
        moby->f62 = 0xFF;
        moby->f61 = 0xFF;
        moby->f32 = 0x1FF;
        moby_update_bounds(moby);
        moby->f42 = moby->f24->c - 1;
        moby->f43 = moby->f24->c - 1;
        class_id = moby->fAA;
        if (class_id == 10 || class_id == 0x19C9 || class_id == 0x1159 || class_id == 0x57 || class_id == 0x259 || class_id == 0x1F6B) {
            scene_moby_add_engine_glow((u8 *)moby);
        }
    }
}
/* localdecomp:end func_003BDA58 */

/* US draft of `scene_update` (rac3-uya-decomp func_003B8700, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003BDBF8 */
extern void front_scene_load_set(s32);
extern void screen_sound_play(s32);
extern s32 scene_apply_camera_key(void);
extern void scene_update_mobys(void);
__asm__(".extern D_001D8CDC, 4");
extern s32 scene_finished_count;
extern s32 scene_current_index[];
typedef struct { u8 pad0[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; } SceneFrameState;
extern SceneFrameState moby_display_holder_003BDBF8[];
/* Advances the current scene by one frame, starting its sound on the first frame and updating
   the camera and mobys. Returns 1, and counts the scene as finished, once the frame counter has
   passed the scene's length; from frame 0x50 it also loads the next set through `front_scene_load_set`
   every frame. */
s32 scene_update(void) {
    SceneFrameState *scene = moby_display_holder_003BDBF8;
    s32 frame;
    s32 next_set;
    s32 finished;

    finished = 0;
        scene->f38 = scene->f38 + 1;
        frame = scene->f34 + 1;
        scene->f34 = frame;
    if (frame == 1) {
        screen_sound_play(scene_current_index[0]);
    }
    if (scene->f40 >= scene->f34) {
        if (scene->f38 >= 0x50) {
            next_set = scene->f3C + 1;
            scene->f3C = next_set;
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
extern s32 scene_pool_list[];
extern s8 scene_pool_used[];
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

typedef struct { u8 pad[0x64]; s32 f64; } S_16C580_3B8840;
extern S_16C580_3B8840 D_16C580_003BDD38;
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
    current_scene = D_16C580_003BDD38.f64;
    do {
        pick = rand_below(scene_pool_count);
    } while (pick == current_scene || *(u8 *)(pick + (s32)used) != 0);
    do {
        *(u8 *)(pick + (s32)used) = 1;
        return scene_pool_list_003BDD38[pick];
    } while (0);
}
/* localdecomp:end func_003BDD38 */

/* localdecomp:start func_003BDE20 */
typedef struct { u8 pad[0x64]; s32 f64; s32 f68; } SceneLoadState;
extern SceneLoadState D_16C580;
extern void screen_scene_data_setup_003BDE20(s32);
extern void front_scene_load_set(s32);
/* Loads a scene and makes it current: resets the word at +0x68 of the state and uploads the
   scene's first set. */
void scene_start(s32 scene) {
    screen_scene_data_setup_003BDE20(scene);
    D_16C580.f64 = scene;
    D_16C580.f68 = 0;
    front_scene_load_set(0);
}
/* localdecomp:end func_003BDE20 */

/* localdecomp:start func_003BDE60 */
extern void screen_scene_data_setup_003BDE60(s32);
extern void front_scene_load_set(s32);
extern void scene_update_mobys(void);
extern void moby_anim_keys();
/* Switches to another scene while the screen is running: loads it, poses its mobys and resolves
   their animation frame data. */
void scene_switch(s32 scene) {
    s32 i;
    screen_scene_data_setup_003BDE60(scene);
    D_16C580.f64 = scene;
    front_scene_load_set(0);
    scene_update_mobys();
    for (i = 0; i < moby_display_holder.n; i++) {
        if (moby_display_holder.slot[i] != 0) {
            moby_anim_keys(moby_display_holder.slot[i]);
        }
    }
}
/* localdecomp:end func_003BDE60 */

/* localdecomp:start func_003BDEF0 */
extern s32 scene_current_index[];
 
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
extern s32 scene_finished_count;
/* Returns how many times a scene has reached its end. */
s32 scene_get_finished_count(void) { return scene_finished_count; }
/* localdecomp:end func_003BDF10 */

/* `level_load_past_step_2`: from the US C of func_003B8A20 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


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
/* func_003BDF40: init the three globals of the "frontbin" state.
 *
 * The retail code addresses the first two through a lui/lo pair that the
 * assembler built from a plain symbol reference (`lui $at` +
 * `sw ..., %lo(sym)($at)`).  An unsized array would make gcc split the
 * address itself into a register it allocates ($v0/$a0).  So the two are
 * declared sized (gcc leaves the store to the assembler as one macro), with an
 * `.extern X, 16` hint before their first use, so the assembler expands the
 * macro with `lui $at`
 * (as SN's single-pass Ps2EeAs did for a global whose size it had not seen
 * yet).  D_001DA5CC is small data and is reached through $gp, as in retail. */

extern s32 D_001DA5C4;
extern s32 D_001DA5C8;
__asm__(".extern D_001DA5C4, 16");
__asm__(".extern D_001DA5C8, 16");
extern s32 D_001DA5CC;

/* Resets three words of state: D_001DA5C4 to 0, D_001DA5C8 to -1 and D_001DA5CC to 0. */
void func_003BDF40(void) {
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
extern f32 screen_fade_strength;
/* Sets the screen fade amount directly: 0 is clear, 1 is black. */
void screen_fade_set(f32 amount) {
    screen_fade_strength = amount;
}
/* localdecomp:end func_003BE008 */
