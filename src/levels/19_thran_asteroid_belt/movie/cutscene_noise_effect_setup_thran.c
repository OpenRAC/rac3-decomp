#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00418E68 */
typedef struct { u8 pad0[0x20]; void *f20; u8 pad24[0xC]; s32 f30; } CutsceneScreenEffect;
typedef struct { u8 pad0[0x30]; s32 f30; s32 f34; } CutsceneSceneFrame;
extern CutsceneScreenEffect cutscene_screen_effect;
extern CutsceneSceneFrame cutscene_scene;
extern u8 cutscene_noise_picture_thran[];
extern s32 level_current;
__asm__(".extern D_L19_001D6B84, 4");
extern f32 D_L19_001D6B84;
__asm__(".extern D_L19_001D6AE5, 1");
extern u8 cutscene_noise_active_thran;
__asm__(".extern D_L19_001D6AF0, 4");
extern s32 D_L19_001D6AF0;
__asm__(".extern D_L19_001D6BC8, 4");
extern s32 cutscene_noise_window_starts_thran;
__asm__(".extern D_L19_001D6BE0, 4");
extern s32 cutscene_noise_window_ends_thran;
__asm__(".extern D_L19_001D6BB0, 4");
extern s32 cutscene_noise_params_thran;
extern void cutscene_screen_setup(void *, s32, void *, s32, s32, s32, s32);

/* Sets up this level's in-scene screen effect. In scene 1 of level 19 the screen is drawn
   through `cutscene_screen_setup`, with noise while the scene frame is inside one of six windows. */
void cutscene_noise_effect_setup_thran(void) {
    CutsceneScreenEffect *effect = &cutscene_screen_effect;
    void *picture = 0;
    void *noise = 0;
    s32 show_noise = 0;
    s32 i;
    s32 frame = 0;
    s32 *window_start;
    s32 *window_end;
    D_L19_001D6B84 = 1.0f;
    effect->f20 = &D_L19_001D6AF0;
    cutscene_noise_active_thran = 0;
    effect->f30 = 1;
    if (level_current == 0x13 && cutscene_scene.f30 == 1) {
        effect->f30 = 0;
        show_noise = 1;
        frame = cutscene_scene.f34;
        D_L19_001D6B84 = -1.0f;
        window_start = &cutscene_noise_window_starts_thran;
        window_end = &cutscene_noise_window_ends_thran;
        for (i = 0; i < 6 && cutscene_noise_active_thran == 0; i++) {
            if (frame >= (window_start[i] * 5 + 2) / 6) {
                if (frame <= (window_end[i] * 5 + 2) / 6) {
                    cutscene_noise_active_thran = 1;
                }
            }
        }
        noise = &cutscene_noise_params_thran;
        picture = cutscene_noise_picture_thran;
    }
    if (picture) {
        cutscene_screen_setup(picture, 0, noise, show_noise, 0, 1, 0);
    }
}
/* localdecomp:end func_L19_00418E68 */
