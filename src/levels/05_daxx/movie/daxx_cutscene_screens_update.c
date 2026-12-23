#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/movie/daxx_cutscene_screens_update.h"

/* localdecomp:start func_L05_0041DB30 */
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } CutsceneScreenEffect;
typedef struct { u8 p0[0x30]; s32 f30; s32 f34; } CutsceneScreenSceneView;
typedef struct { u8 p0[0x3C]; s32 f3C; } CutsceneScreenQuad;
extern f32 D_001D6B44_sda;
extern u8 D_001D6AB0_sda;
extern u8 D_001D6AA5_sda;
extern u8 D_001D6AA4_sda;
extern u8 tyhrranosis_shot_offset_sda;
typedef struct { u8 p0[4]; s32 f4; } CutsceneScreenPictureTiming;
extern CutsceneScreenPictureTiming tyhrranosis_shot_offset_0041DB30;
__asm__(".extern D_001D6B70_0041DB30, 16");
extern u8 D_001D6B88_sda;
extern u8 D_001D6BA0_sda;
extern s32 D_001D6BB8_sda;
extern CutsceneScreenEffect daxx_cutscene_screen_effect;
extern CutsceneScreenSceneView daxx_playing_scene;
extern CutsceneScreenQuad daxx_screen_scene1_first;
extern u8 daxx_screen_scene0[];
extern u8 daxx_screen_scene1_second[];
extern u8 daxx_screen_scene2[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
extern void cutscene_screen_setup_corners(void *, void *, void *, s32);

/* Sets up the screen quads for the scenes of level 5: depending on which of three scenes is
   playing and its current frame, chooses the picture and noise to show and hands them to the
   quad routine. */
void daxx_cutscene_screens_update(void) {
    void *screen;
    void *picture;
    void *noise;
    void *quad;
    s32 show_noise;

    D_001D6B44_sda = 1.0f;
    daxx_cutscene_screen_effect.f20 = &D_001D6AB0_sda;
    daxx_cutscene_screen_effect.f30 = 1;
    screen = 0;
    noise = 0;
    picture = 0;
    quad = 0;
    show_noise = 0;
    D_001D6AA5_sda = 0;
    if (level_current == 5) {
        switch (daxx_playing_scene.f30) {
        case 0:
            quad = daxx_screen_scene0;
            picture = &D_001D6B88_sda;
            if (daxx_playing_scene.f34 < (tyhrranosis_shot_offset_0041DB30.f4 * 5 + 2) / 6) picture = &tyhrranosis_shot_offset_sda;
            break;
        case 1:
            D_001D6B44_sda = -1.0f;
            if (daxx_playing_scene.f34 < (daxx_screen_scene1_first.f3C * 5 + 2) / 6) screen = &daxx_screen_scene1_first;
            else screen = daxx_screen_scene1_second;
            break;
        case 2:
            D_001D6AA4_sda = 1;
            quad = daxx_screen_scene2;
            if (daxx_playing_scene.f34 >= (D_001D6BB8_sda * 5 + 2) / 6) show_noise = 1;
            else picture = &D_001D6BA0_sda;
            noise = &D_001D6BB8_sda;
            break;
        }
    }
    if (screen != 0) {
        cutscene_screen_setup(screen, (s32)picture, (s32)noise, show_noise, 0, 1, 0);
    } else if (quad != 0) {
        cutscene_screen_setup_corners(quad, picture, noise, show_noise);
    }
}
/* localdecomp:end func_L05_0041DB30 */
