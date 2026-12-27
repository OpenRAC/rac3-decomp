#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "vu0.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L03_0040DA90 */
typedef struct {
    u8 pad_0[0x20];
    vu0_v4 *corners;
    f32 unk_24;
    f32 unk_28;
    u8 pad_2C[0x14];
    s32 unk_40[4];
} CutsceneScreenEffect;

extern CutscenePlayback phoenix_playing_scene_us;
extern CutsceneScreenEffect phoenix_cutscene_screen_effect_us;
extern s32 phoenix_cutscene_screen_quad_buffer;
__asm__(".extern D_L03_001D6AD0, 4");
extern u8 phoenix_cutscene_screen_noise_full;
__asm__(".extern D_L03_001D6AC5, 1");

extern f32 vec_distance_xy_us(void *, void *);
extern void cutscene_screen_picture_save(void *, struct Picture *);
extern void cutscene_screen_noise_save(void *, s32 *);
extern void draw_callback2_add(void (*)(void), s32);
extern void cutscene_screen_picture_draw(void);
extern void cutscene_screen_noise_draw_us(void);

/* Builds a draw-transform record from a quad's corner points (aspect ratios from vec_distance_xy),
 * submits it through up to two draw callbacks, and stores or clears the result in the global. */
void cutscene_screen_setup_corners_us(struct CutsceneScreenSetupRecord *a, struct Picture *b, s32 *c, s32 d) {
    s32 ok = 1;
    s32 i;
    s32 j;
    f32 m1;
    f32 m2;

    if (phoenix_playing_scene_us.frame >= a->unk_50 && phoenix_playing_scene_us.frame <= a->unk_54) {
        m1 = (vec_distance_xy_us(a, a->unk_20) + vec_distance_xy_us(a->unk_10, a->unk_30)) * 0.5f;
        m2 = (vec_distance_xy_us(a, a->unk_10) + vec_distance_xy_us(a->unk_10, a->unk_20)) * 0.5f;
        if (phoenix_cutscene_screen_effect_us.corners == 0) {
            phoenix_cutscene_screen_effect_us.corners = (vu0_v4 *)&phoenix_cutscene_screen_quad_buffer;
        }
        if (m2 < m1) {
            phoenix_cutscene_screen_effect_us.unk_24 = 1.0f;
            phoenix_cutscene_screen_effect_us.unk_28 = m2 / m1;
        } else {
            phoenix_cutscene_screen_effect_us.unk_28 = 1.0f;
            phoenix_cutscene_screen_effect_us.unk_24 = m1 / m2;
        }
        *(vu0_v4 *)&phoenix_cutscene_screen_effect_us = a->unk_40;
        for (i = 0; i < 4; i++) {
            phoenix_cutscene_screen_effect_us.corners[i] = ((vu0_v4 *)a)[i];
        }
        if (b != 0) {
            if (b->picture <= phoenix_playing_scene_us.frame && phoenix_playing_scene_us.frame <= b->unk_04) {
                cutscene_screen_picture_save(phoenix_cutscene_screen_effect_us.corners, b);
                draw_callback2_add(cutscene_screen_picture_draw, 0);
                if (b->unk_14 == 0) {
                    ok = 0;
                }
            }
        }
        if (c != 0 && d != 0) {
            cutscene_screen_noise_save(phoenix_cutscene_screen_effect_us.corners, c);
            draw_callback2_add(cutscene_screen_noise_draw_us, 0);
            if (phoenix_cutscene_screen_noise_full != 0) {
                ok = 0;
            }
        }
    } else {
        ok = 0;
    }
    if (ok != 0 && a->unk_58 >= 0) {
        phoenix_playing_scene_us.screen = &phoenix_cutscene_screen_effect_us;
        for (j = 0; j < 4; j++) {
            s32 idx = (&a->unk_58)[j];
            if (idx >= 0) {
                phoenix_playing_scene_us.screen->mobys[j] = phoenix_playing_scene_us.actors[idx];
            } else {
                phoenix_playing_scene_us.screen->mobys[j] = 0;
            }
        }
    } else {
        phoenix_playing_scene_us.screen = 0;
    }
}
/* localdecomp:end func_L03_0040DA90 */
