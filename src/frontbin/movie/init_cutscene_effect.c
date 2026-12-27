#include "common.h"
#include "names/frontbin.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void init_cutscene_effect(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))


extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;

/* localdecomp:start func_003A7FE8 */
extern CutscenePlayback cutscene_playback;
extern InitCutsceneEffectCutsceneEffectRecord D_00334B90[];
extern s32 D_001D7000;
extern void *front_cutscene_effect_local_points_ptr;
extern s32 D_001D7090;
/* For cutscene slot 0 only, sets up the extra effect record D_00334B90: points it at its own
   four-point buffer and at actor 3. */
void init_cutscene_effect(void) {
    CutscenePlayback *cutscene = &cutscene_playback;
    s32 actor_index = -1;
    InitCutsceneEffectCutsceneEffectRecord *effect;
    if (cutscene->slot == 0) actor_index = 3;
    if (actor_index != -1) {
        effect = D_00334B90;
        cutscene->screen = effect;
        front_cutscene_effect_local_points_ptr = &D_001D7000;
        effect->corners = &D_001D7090;
        effect->unk_40 = cutscene->actors[actor_index];
    }
}
/* localdecomp:end func_003A7FE8 */
