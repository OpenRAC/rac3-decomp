#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/level_10.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/variants/levels/14_koros/movie/cutscene_find_moby_by_class.h"

/* localdecomp:start func_L14_0040E5C8 */
typedef struct {
    u8 pad0[170];
    s16 id;
} SceneListedMoby;

typedef struct {
    u8 pad0[68];
    s16 count;
    u8 pad46[416 - 70];
    SceneListedMoby *items[1];
} SceneMobyList;

extern SceneMobyList cutscene_scene;

/* Returns the first moby of the given class in the playing cutscene's moby list, or 0. */
SceneListedMoby *cutscene_find_moby_by_class(s32 class_id) {
    s32 i;
    for (i = 0; i < cutscene_scene.count; i++) {
        SceneListedMoby *moby = cutscene_scene.items[i];
        if (moby != 0 && moby->id == class_id) {
            return moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_0040E5C8 */

/* localdecomp:start func_L14_0040E620 */
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } CutsceneScreenEffect;
typedef struct { u8 p0[0x38]; s32 start_frame; s32 end_frame; } CutsceneScreenTimedQuad;
typedef struct { u8 p0[0x30]; s32 f30; s32 f34; } CutsceneScreenSceneView;
extern CutsceneScreenEffect koros_cutscene_screen_effect;
extern CutsceneScreenTimedQuad koros_screen_a;
extern CutsceneScreenTimedQuad koros_screen_b;
extern CutsceneScreenTimedQuad koros_screen_c;
extern CutsceneScreenTimedQuad koros_screen_picture_quad;
extern CutsceneScreenSceneView cutscene_playback_koros;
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
    koros_cutscene_screen_effect.f20 = &D_001D6AB0_sda;
    koros_cutscene_screen_effect.f30 = 1;
    D_001D6AA5_sda = 0;
    if (level_current == 14 && cutscene_playback_koros.f30 == 1) {
        if (cutscene_playback_koros.f34 >= (koros_screen_picture_quad.start_frame * 5 + 2) / 6
            && cutscene_playback_koros.f34 <= (koros_screen_picture_quad.end_frame * 5 + 2) / 6) {
            picture = (s32)&tyhrranosis_shot_offset;
            effect = &koros_screen_picture_quad;
        } else if (cutscene_playback_koros.f34 < (koros_screen_b.start_frame * 5 + 2) / 6) {
            effect = &koros_screen_a;
        } else if (cutscene_playback_koros.f34 < (koros_screen_c.start_frame * 5 + 2) / 6) {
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
