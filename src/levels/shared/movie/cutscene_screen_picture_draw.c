#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/cutscene_screen_picture_draw.h"
#include "vu0.h"


/* localdecomp:start func_L01_004234E8 */
extern s32 cutscene_screen_picture_settings;
extern vu0_q cutscene_screen_picture_corners[];

/* Saves the picture quad's four corners (w forced to 1) and its settings for the draw callback
   `cutscene_screen_picture_draw`. */
void cutscene_screen_picture_save(vu0_q *corners, s32 settings) {
    s32 i;

    cutscene_screen_picture_settings = settings;
    for (i = 0; i < 4; i++) {
        cutscene_screen_picture_corners[i] = corners[i];
        ((f32 *)&cutscene_screen_picture_corners[i])[3] = 1.0f;
    }
}
/* localdecomp:end func_L01_004234E8 */

/* localdecomp:start func_L01_00423530 */
extern s32 D_L01_001DFE60;
extern vu0_q cutscene_screen_noise_corners[];

/* Saves the noise quad's four corners (w forced to 1) and its settings for the draw callback
   `cutscene_screen_noise_draw`. */
void cutscene_screen_noise_save(vu0_q *corners, s32 settings) {
    s32 i;

    D_L01_001DFE60 = settings;
    for (i = 0; i < 4; i++) {
        cutscene_screen_noise_corners[i] = *corners++;
        ((f32 *)&cutscene_screen_noise_corners[i])[3] = 1.0f;
    }
}
/* localdecomp:end func_L01_00423530 */

LINKER_REMNANT("asm/levels", func_L01_00423578);

/* localdecomp:start func_L01_00423580 */
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 color;
    /* 0x10 */ s32 blend;
} CutsceneScreenPicture;
typedef struct { vu0_q pos[4]; s32 rgba[4]; f32 uv[4][2]; long a, tex, c, d; } CutsceneScreenPictureQuad;
extern CutsceneScreenPicture *cutscene_screen_picture_settings_00423580;
extern u8 cutscene_screen_picture_unflipped;
__asm__(".extern D_L01_001D6AF4, 1");
extern u8 cutscene_screen_effect[];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void draw_screen_glint(void *, void *, s32);

/* Draw callback for the picture quad: draws the saved corners with its texture and color,
   flipping the texture vertically unless `cutscene_screen_picture_unflipped` is set, then clears that flag. */
void cutscene_screen_picture_draw(void) {
    CutsceneScreenPictureQuad prim;
    s32 color;
    s32 i;

    fx_quad_setup(&prim, cutscene_screen_picture_settings_00423580->unk_08, cutscene_screen_picture_settings_00423580->blend, 0x80);
    color = cutscene_screen_picture_settings_00423580->color;
    prim.rgba[3] = color;
    prim.rgba[2] = color;
    prim.rgba[1] = color;
    prim.rgba[0] = color;
    if (cutscene_screen_picture_unflipped == 0) {
        prim.uv[0][0] = 0.0f;
        prim.uv[0][1] = 1.0f;
        prim.uv[1][0] = 0.0f;
        prim.uv[1][1] = 0.0f;
        prim.uv[2][0] = 1.0f;
        prim.uv[2][1] = 1.0f;
        prim.uv[3][0] = 1.0f;
        prim.uv[3][1] = 0.0f;
    } else {
        prim.uv[0][0] = 0.0f;
        prim.uv[0][1] = 0.0f;
        prim.uv[1][0] = 0.0f;
        prim.uv[1][1] = 1.0f;
        prim.uv[2][0] = 1.0f;
        prim.uv[2][1] = 0.0f;
        prim.uv[3][0] = 1.0f;
        prim.uv[3][1] = 1.0f;
    }
    cutscene_screen_picture_unflipped = 0;
    for (i = 0; i < 4; i++) {
        prim.pos[i] = cutscene_screen_picture_corners[i];
        ((f32 *)&prim.pos[i])[3] = 1.0f;
    }
    fx_quad_draw(&prim, 0, 0);
    draw_screen_glint(&cutscene_screen_effect, &prim, cutscene_screen_picture_settings_00423580->unk_08);
}
/* localdecomp:end func_L01_00423580 */
