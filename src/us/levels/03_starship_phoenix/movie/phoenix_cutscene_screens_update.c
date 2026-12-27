#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_movie.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `phoenix_cutscene_screens_update` in
 * src/levels/03_starship_phoenix/gameplay/phoenix_cutscene_screens_update.c: the cutscene frame
 * thresholds are compared as stored, where PAL scales each one by (n * 5 + 2) / 6.
 */
/* localdecomp:start func_L03_0040E258 */
extern CutsceneScreen phoenix_cutscene_screen_effect_us;
extern CutscenePlayback phoenix_playing_scene_us;
extern f32 D_L03_001D6B64_0040E258;
extern u8 phoenix_cutscene_screen_quad_buffer;
extern u8 phoenix_cutscene_screen_noise_full;
extern u8 D_L03_001D6B90_0040E258;
extern u8 D_L03_001D6BA8_0040E258;
extern u8 D_L03_001D6BC0_0040E258;
extern u8 D_L03_001D6BD8_0040E258;
extern u8 D_L03_001D6BF0_0040E258;
extern u8 D_L03_001D6C08_0040E258;
extern u8 D_L03_001D6C20_0040E258;
extern CutsceneScreenPictureTiming D_L03_001D6B90_0040E258a;
__asm__(".extern D_L03_001D6B90_0040E258a, 16");
extern CutsceneScreenPictureTiming D_L03_001D6BA8_0040E258a;
__asm__(".extern D_L03_001D6BA8_0040E258a, 16");
extern CutsceneScreenPictureTiming D_L03_001D6BC0_0040E258a;
__asm__(".extern D_L03_001D6BC0_0040E258a, 16");
extern CutsceneScreenPictureTiming D_L03_001D6BD8_0040E258a;
__asm__(".extern D_L03_001D6BD8_0040E258a, 16");
extern CutsceneScreenPictureTiming D_L03_001D6BF0_0040E258a;
__asm__(".extern D_L03_001D6BF0_0040E258a, 16");
extern CutsceneScreenPictureTiming D_L03_001D6C08_0040E258a;
__asm__(".extern D_L03_001D6C08_0040E258a, 16");
extern s32 D_L03_001D6C38_0040E258;
extern u8 D_L03_001D6C50_0040E258;
extern s32 D_L03_001D6C68_0040E258;
extern s32 D_L03_001D6C78_0040E258;
extern s32 D_L03_002E5D30[];
extern s32 D_L03_002E5D90[];
extern s32 D_L03_002E5E00[];
extern s32 D_L03_002E5E70[];
extern s32 D_L03_002E5ED0[];
extern s32 D_L03_002E5F30[];
extern s32 D_L03_002E5F90[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern void cutscene_screen_setup_us(void *, s32, s32, s32, s32, s32, s32);
extern void cutscene_screen_setup_corners_us(void *, void *, void *, s32);

/* Per-frame screen effects for the scenes on level 3: picks which effect records, picture and
   noise to use from the scene number and frame, then hands them to `cutscene_screen_setup` or
   `cutscene_screen_setup_corners`. Frame limits are stored for 60 Hz and converted to 50 Hz. */
void phoenix_cutscene_screens_update_us(void) {
    void *a;
    struct Picture *b;
    void *c;
    struct CutsceneScreenSetupRecord *d;
    s32 e;
    s32 i;
    s32 t;
    s32 *r;

    D_L03_001D6B64_0040E258 = 1.0f;
    phoenix_cutscene_screen_effect_us.corners = &phoenix_cutscene_screen_quad_buffer;
    phoenix_cutscene_screen_effect_us.has_glint = 1;
    a = 0;
    c = 0;
    b = 0;
    d = 0;
    e = 0;
    phoenix_cutscene_screen_noise_full = 0;
    if (level_current_us == 3) {
        switch (phoenix_playing_scene_us.slot) {
        case 0:
            t = phoenix_playing_scene_us.frame;
            a = D_L03_002E5D30;
            if (t < D_L03_001D6B90_0040E258a.unk_04) b = &D_L03_001D6B90_0040E258;
            else if (t < D_L03_001D6BA8_0040E258a.unk_04) b = &D_L03_001D6BA8_0040E258;
            else if (t < D_L03_001D6BC0_0040E258a.unk_04) b = &D_L03_001D6BC0_0040E258;
            else if (t < D_L03_001D6BD8_0040E258a.unk_04) b = &D_L03_001D6BD8_0040E258;
            else if (t < D_L03_001D6BF0_0040E258a.unk_04) b = &D_L03_001D6BF0_0040E258;
            else if (t < D_L03_001D6C08_0040E258a.unk_04) b = &D_L03_001D6C08_0040E258;
            else b = &D_L03_001D6C20_0040E258;
            break;
        case 2:
            r = &D_L03_001D6C38_0040E258;
            if (phoenix_playing_scene_us.frame < *r) {
                phoenix_cutscene_screen_effect_us.has_glint = 0;
                e = 1;
                for (i = 0; i < 4 && phoenix_cutscene_screen_noise_full == 0; i++) {
                    if (phoenix_playing_scene_us.frame >= (&D_L03_001D6C68_0040E258)[i]) {
                        if (phoenix_playing_scene_us.frame <= (&D_L03_001D6C78_0040E258)[i]) {
                            phoenix_cutscene_screen_noise_full = 1;
                        }
                    }
                }
                c = &D_L03_001D6C50_0040E258;
            } else {
                b = r;
            }
            if (phoenix_playing_scene_us.frame <= D_L03_002E5D90[21]) d = D_L03_002E5D90;
            else d = D_L03_002E5E00;
            break;
        case 12:
            if (phoenix_playing_scene_us.frame >= D_L03_002E5E70[14]) a = D_L03_002E5E70;
            break;
        case 13:
            if (phoenix_playing_scene_us.frame < D_L03_002E5ED0[15]) a = D_L03_002E5ED0;
            else a = D_L03_002E5F30;
            break;
        case 17:
            a = D_L03_002E5F90;
            break;
        }
    }
    if (a != 0) {
        cutscene_screen_setup_us(a, (s32)b, (s32)c, e, 0, 1, 0);
    } else if (d != 0) {
        cutscene_screen_setup_corners_us(d, b, c, e);
    }
}
/* localdecomp:end func_L03_0040E258 */
