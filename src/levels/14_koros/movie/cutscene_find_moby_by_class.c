#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/variants/levels/14_koros/movie/cutscene_find_moby_by_class.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L14_0040E5C8 */


extern CutscenePlayback cutscene_scene;

/* Returns the first moby of the given class in the playing cutscene's moby list, or 0. */
struct Moby *cutscene_find_moby_by_class(s32 class_id) {
    s32 i;
    for (i = 0; i < cutscene_scene.actor_count; i++) {
        struct Moby *moby = ((struct Moby **)&cutscene_scene.actors[0])[i];
        if (moby != 0 && moby->oclass == class_id) {
            return moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_0040E5C8 */

/* localdecomp:start func_L14_0040E620 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 start_frame;
    /* 0x3C */ s32 end_frame;
} CutsceneScreenTimedQuad;
extern CutsceneScreen koros_cutscene_screen_effect;
extern CutsceneScreenTimedQuad koros_screen_a;
extern CutsceneScreenTimedQuad koros_screen_b;
extern CutsceneScreenTimedQuad koros_screen_c;
extern CutsceneScreenTimedQuad koros_screen_picture_quad;
extern CutscenePlayback cutscene_playback_koros;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 D_001D6AB0_sda;
__asm__(".extern D_001D6AB0_sda, 4");
extern u8 D_001D6AA5_sda;
__asm__(".extern D_001D6AA5_sda, 4");
extern f32 D_001D6B44_sda;
__asm__(".extern D_001D6B44_sda, 4");
extern u8 tyhrranosis_shot_offset;
__asm__(".extern D_001D6B70_sda, 4");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);

/* Resets screen effect settings and, in scene 1 on level 14, picks the screen effect record for
   the current scene frame and starts it. */
void koros_cutscene_screens_update(void)
{
    CutsceneScreenTimedQuad *effect = 0;
    s32 picture = 0;
    D_001D6B44_sda = 1.0f;
    koros_cutscene_screen_effect.corners = &D_001D6AB0_sda;
    koros_cutscene_screen_effect.has_glint = 1;
    D_001D6AA5_sda = 0;
    if (level_current == 14 && cutscene_playback_koros.slot == 1) {
        if (cutscene_playback_koros.frame >= (koros_screen_picture_quad.start_frame * 5 + 2) / 6
            && cutscene_playback_koros.frame <= (koros_screen_picture_quad.end_frame * 5 + 2) / 6) {
            picture = (s32)&tyhrranosis_shot_offset;
            effect = &koros_screen_picture_quad;
        } else if (cutscene_playback_koros.frame < (koros_screen_b.start_frame * 5 + 2) / 6) {
            effect = &koros_screen_a;
        } else if (cutscene_playback_koros.frame < (koros_screen_c.start_frame * 5 + 2) / 6) {
            effect = &koros_screen_b;
        } else {
            effect = &koros_screen_c;
        }
    }
    if (effect != 0) {
        cutscene_screen_setup(effect, picture, 0, 0, 0, 1, 0);
    }
}
/* localdecomp:end func_L14_0040E620 */
