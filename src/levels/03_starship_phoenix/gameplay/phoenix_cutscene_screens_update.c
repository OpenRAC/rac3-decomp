#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_cutscene_screens_update.h"
#include "structs/shared_movie_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_movie.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L03_00411220 */
extern CutsceneScreen phoenix_cutscene_screen_effect;
extern CutscenePlayback phoenix_playing_scene;
extern f32 phoenix_cutscene_screen_u_scale;
extern u8 phoenix_cutscene_screen_quad_buffer;
extern u8 phoenix_cutscene_screen_noise_full;
extern u8 phoenix_screen_picture_0;
extern u8 phoenix_screen_picture_1;
extern u8 phoenix_screen_picture_2;
extern u8 phoenix_screen_picture_3;
extern u8 phoenix_screen_picture_4;
extern u8 phoenix_screen_picture_5;
extern u8 phoenix_screen_picture_6;
extern CutsceneScreenPictureTiming phoenix_screen_picture_0_00411220;
__asm__(".extern D_L03_001D6B90_00411220, 16");
extern CutsceneScreenPictureTiming phoenix_screen_picture_1_00411220;
__asm__(".extern D_L03_001D6BA8_00411220, 16");
extern CutsceneScreenPictureTiming phoenix_screen_picture_2_00411220;
__asm__(".extern D_L03_001D6BC0_00411220, 16");
extern CutsceneScreenPictureTiming phoenix_screen_picture_3_00411220;
__asm__(".extern D_L03_001D6BD8_00411220, 16");
extern CutsceneScreenPictureTiming phoenix_screen_picture_4_00411220;
__asm__(".extern D_L03_001D6BF0_00411220, 16");
extern CutsceneScreenPictureTiming phoenix_screen_picture_5_00411220;
__asm__(".extern D_L03_001D6C08_00411220, 16");
extern s32 D_L03_001D6C38;
extern u8 phoenix_screen_noise;
extern s32 phoenix_screen_noise_burst_starts;
extern s32 phoenix_screen_noise_burst_ends;
extern s32 phoenix_screen_scene0[];
extern s32 phoenix_screen_scene2_first[];
extern s32 phoenix_screen_scene2_second[];
extern s32 phoenix_screen_scene12[];
extern s32 phoenix_screen_scene13_first[];
extern s32 phoenix_screen_scene13_second[];
extern s32 phoenix_screen_scene17[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
extern void cutscene_screen_setup_corners(void *, void *, void *, s32);

/* Per-frame screen effects for the scenes on level 3: picks which effect records, picture and
   noise to use from the scene number and frame, then hands them to `cutscene_screen_setup` or
   `cutscene_screen_setup_corners`. Frame limits are stored for 60 Hz and converted to 50 Hz. */
void phoenix_cutscene_screens_update(void) {
    void *screen;
    struct Picture *picture;
    void *noise;
    void *quad;
    s32 show_noise;
    s32 i;
    s32 frame;
    s32 *limit;

    phoenix_cutscene_screen_u_scale = 1.0f;
    phoenix_cutscene_screen_effect.corners = &phoenix_cutscene_screen_quad_buffer;
    phoenix_cutscene_screen_effect.has_glint = 1;
    screen = 0;
    noise = 0;
    picture = 0;
    quad = 0;
    show_noise = 0;
    phoenix_cutscene_screen_noise_full = 0;
    if (level_current == 3) {
        switch (phoenix_playing_scene.slot) {
        case 0:
            frame = phoenix_playing_scene.frame;
            screen = phoenix_screen_scene0;
            if (frame < (phoenix_screen_picture_0_00411220.unk_04 * 5 + 2) / 6) picture = &phoenix_screen_picture_0;
            else if (frame < (phoenix_screen_picture_1_00411220.unk_04 * 5 + 2) / 6) picture = &phoenix_screen_picture_1;
            else if (frame < (phoenix_screen_picture_2_00411220.unk_04 * 5 + 2) / 6) picture = &phoenix_screen_picture_2;
            else if (frame < (phoenix_screen_picture_3_00411220.unk_04 * 5 + 2) / 6) picture = &phoenix_screen_picture_3;
            else if (frame < (phoenix_screen_picture_4_00411220.unk_04 * 5 + 2) / 6) picture = &phoenix_screen_picture_4;
            else if (frame < (phoenix_screen_picture_5_00411220.unk_04 * 5 + 2) / 6) picture = &phoenix_screen_picture_5;
            else picture = &phoenix_screen_picture_6;
            break;
        case 2:
            limit = &D_L03_001D6C38;
            if (phoenix_playing_scene.frame < (*limit * 5 + 2) / 6) {
                phoenix_cutscene_screen_effect.has_glint = 0;
                show_noise = 1;
                for (i = 0; i < 4 && phoenix_cutscene_screen_noise_full == 0; i++) {
                    if (phoenix_playing_scene.frame >= ((&phoenix_screen_noise_burst_starts)[i] * 5 + 2) / 6) {
                        if (phoenix_playing_scene.frame <= ((&phoenix_screen_noise_burst_ends)[i] * 5 + 2) / 6) {
                            phoenix_cutscene_screen_noise_full = 1;
                        }
                    }
                }
                noise = &phoenix_screen_noise;
            } else {
                picture = limit;
            }
            if (phoenix_playing_scene.frame <= (phoenix_screen_scene2_first[21] * 5 + 2) / 6) quad = phoenix_screen_scene2_first;
            else quad = phoenix_screen_scene2_second;
            break;
        case 12:
            if (phoenix_playing_scene.frame >= (phoenix_screen_scene12[14] * 5 + 2) / 6) screen = phoenix_screen_scene12;
            break;
        case 13:
            if (phoenix_playing_scene.frame < (phoenix_screen_scene13_first[15] * 5 + 2) / 6) screen = phoenix_screen_scene13_first;
            else screen = phoenix_screen_scene13_second;
            break;
        case 17:
            screen = phoenix_screen_scene17;
            break;
        }
    }
    if (screen != 0) {
        cutscene_screen_setup(screen, (s32)picture, (s32)noise, show_noise, 0, 1, 0);
    } else if (quad != 0) {
        cutscene_screen_setup_corners(quad, picture, noise, show_noise);
    }
}
/* localdecomp:end func_L03_00411220 */
