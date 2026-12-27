#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"


/* localdecomp:start func_L01_00423068 */
extern CutscenePlayback playing_scene;
extern u8 cutscene_screen_quad_buffer;
extern u8 cutscene_screen_local_corners;
extern u8 cutscene_screen_offset;
extern f32 cutscene_screen_u_scale;
extern u8 cutscene_screen_noise_full;
__asm__(".extern D_L01_001D6B00, 1");
__asm__(".extern D_L01_001D6B40, 1");
__asm__(".extern D_L01_001D6B80, 1");
__asm__(".extern D_L01_001D6B94, 4");
__asm__(".extern D_L01_001D6AF5, 1");
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void draw_callback2_add(void *, s32);
extern void cutscene_screen_noise_draw(void);
extern CutsceneScreen cutscene_screen_effect;


void cutscene_screen_picture_save(vu0_q *a0, s32 a1);
void cutscene_screen_noise_save(vu0_q *a0, s32 a1);
void cutscene_screen_picture_draw(void);

/* Sets up this frame's quads for a screen effect in the playing scene while the scene frame is
   inside its time window: transforms the four corners onto a moby and registers the picture and
   static draw callbacks. Also sets or clears the scene's pointer to the effect record and its
   four extra mobys. */
void cutscene_screen_setup(CutsceneScreenQuad *screen, struct Picture *picture, s32 noise, s32 show_noise, struct Moby *moby, s32 a5, s32 slot) {
    vu0_q basis[3];
    vu0_v4 corner;
    vu0_v4 local;
    s32 keep_view;
    s32 i;
    s32 j;
    s32 c;
    s32 first_corner;
    f32 scale;
    f32 moby_scale;

    keep_view = 1;
    if ((screen->lo * 5 + 2) / 6 <= playing_scene.frame && playing_scene.frame <= (screen->hi * 5 + 2) / 6) {
        scale = -1.0f;
        if (cutscene_screen_effect.corners == 0) {
            cutscene_screen_effect.corners = &cutscene_screen_quad_buffer;
        }
        mat3_from_euler_vu0(basis, &screen->rot);
        for (i = 0; i < 4; i++) {
            *(vu0_q *)&local = 0;
            local.y = screen->size;
            if (i < 2) {
                local.y = -screen->size;
            }
            if (i & 1) {
                local.z = 1.0f;
            } else {
                local.z = -1.0f;
            }
            corner = local;
            vec_rotate_by_matrix((vu0_q *)&cutscene_screen_local_corners + i, &corner, basis);
            if (scale < 0.0f) {
                *(vu0_q *)&local = ((vu0_q *)&cutscene_screen_local_corners)[i];
                vec_set_length(&local, &local, 1.0f);
                scale = 1.0f / fabs_asm(local.z);
            }
        }
        cutscene_screen_effect.uv_scale_y = 1.0f / screen->size;
        cutscene_screen_effect.uv_scale_x = cutscene_screen_u_scale;
        cutscene_screen_effect.position = screen->pos;
        vec_rotate_by_matrix(&cutscene_screen_offset, screen, basis);
        if (moby == 0) {
            moby = playing_scene.actors[screen->idx];
        }
        moby_scale = moby->scale / ((CutsceneScreenMobyUnk24 *)moby->pclass)->unk_24;
        first_corner = slot * 4;
        for (j = 0; j < 4; j++) {
            vec_set_length(&corner, (vu0_q *)&cutscene_screen_local_corners + j, screen->unk_30 * scale);
            vec_rotate_by_matrix((vu0_q *)cutscene_screen_effect.corners + (first_corner + j), &corner, moby->matrix);
            vec_scale((vu0_q *)cutscene_screen_effect.corners + (first_corner + j), (vu0_q *)cutscene_screen_effect.corners + (first_corner + j), moby_scale);
            vec_add_ba(&((vu0_q *)cutscene_screen_effect.corners)[first_corner + j], &((vu0_q *)cutscene_screen_effect.corners)[first_corner + j], &moby->position);
            vec_add_ba(&((vu0_q *)cutscene_screen_effect.corners)[first_corner + j], &((vu0_q *)cutscene_screen_effect.corners)[first_corner + j], &cutscene_screen_offset);
        }
        if (picture != 0 && (picture->picture * 5 + 2) / 6 <= playing_scene.frame && playing_scene.frame <= (picture->unk_04 * 5 + 2) / 6) {
            cutscene_screen_picture_save((vu0_q *)cutscene_screen_effect.corners + first_corner, (s32)picture);
            draw_callback2_add(cutscene_screen_picture_draw, 0);
            if (picture->unk_14 == 0) {
                keep_view = 0;
            }
        }
        if (noise != 0 && show_noise != 0) {
            cutscene_screen_noise_save(cutscene_screen_effect.corners, noise);
            draw_callback2_add(cutscene_screen_noise_draw, 0);
            if (cutscene_screen_noise_full != 0) {
                keep_view = 0;
            }
        }
    } else {
        keep_view = 0;
    }
    if (keep_view != 0 && screen->unk_44[0] >= 0) {
        playing_scene.screen = &cutscene_screen_effect;
        for (c = 0; c < 4; c++) {
            if (screen->unk_44[c] >= 0) {
                playing_scene.screen->mobys[c] = playing_scene.actors[screen->unk_44[c]];
            } else {
                playing_scene.screen->mobys[c] = 0;
            }
        }
        playing_scene.screen->panel_count = a5;
    } else {
        playing_scene.screen = 0;
    }
}
/* localdecomp:end func_L01_00423068 */

LINKER_REMNANT("asm/levels", func_L01_004234E0);
