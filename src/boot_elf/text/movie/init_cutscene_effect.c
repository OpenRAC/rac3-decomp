#include "common.h"
#include "names/boot_elf.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/audio_types.h"
#include "structs/movie_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void init_cutscene_effect(void);
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))

extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;

/* localdecomp:start func_003A83E8 */
extern CutscenePlayback cutscene_playback;
extern CutsceneScreen cutscene_effect_record[];
extern s32 cutscene_effect_local_points;
extern void *cutscene_effect_local_points_ptr;
extern s32 cutscene_effect_points;
/* For cutscene slot 0 only, sets up the extra effect record `cutscene_effect_record`: points it at its own
   four-point buffer and at actor 3. */
void init_cutscene_effect(void) {
    CutscenePlayback *cutscene = &cutscene_playback;
    s32 actor_index = -1;
    CutsceneScreen *effect;
    if (cutscene->slot == 0) actor_index = 3;
    if (actor_index != -1) {
        effect = cutscene_effect_record;
        cutscene->screen = effect;
        cutscene_effect_local_points_ptr = &cutscene_effect_local_points;
        effect->corners = &cutscene_effect_points;
        effect->mobys[0] = cutscene->actors[actor_index];
    }
}
/* localdecomp:end func_003A83E8 */
