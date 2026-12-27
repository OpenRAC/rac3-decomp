#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "vu0.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L03_004109D8 */
typedef struct {
    vu0_q unk_00;
    u8 pad10[0x10];
    vu0_q *list;
    f32 unk_24;
    f32 unk_28;
    u8 pad2C[0x14];
    s32 unk_40[4];
} CutsceneScreenEffect;
typedef struct {
    vu0_q v[4];
    vu0_q unk_40;
    s32 start;
    s32 end;
    s32 idx[4];
} CutsceneScreenCorners;
extern CutscenePlayback phoenix_playing_scene;
extern CutsceneScreenEffect phoenix_cutscene_screen_effect;
extern u8 phoenix_cutscene_screen_quad_buffer;
extern u8 phoenix_cutscene_screen_noise_full;
extern f32 vec_distance_xy(void *, void *);
extern void cutscene_screen_picture_save(vu0_q *, struct Picture *);
extern void cutscene_screen_noise_save(vu0_q *, void *);
extern void cutscene_screen_picture_draw(void);
extern void cutscene_screen_noise_draw(void);
extern void draw_callback2_add(void *, s32);

/* Sets up the quad effect for the current sequence frame: while the frame is inside the quad's
   window it copies the corners and UV aspect into `phoenix_cutscene_screen_effect`, queues the optional picture
   and noise draws, and fills the four texture slots. The active pointer is cleared when outside
   the window or when a queued draw takes its place. */
void cutscene_screen_setup_corners(CutsceneScreenCorners *quad, struct Picture *picture, void *noise, void *d) {
    s32 visible = 1;
    f32 width;
    f32 height;
    s32 i;
    s32 j;

    if (phoenix_playing_scene.frame >= (quad->start * 5 + 2) / 6 &&
        (quad->end * 5 + 2) / 6 >= phoenix_playing_scene.frame) {
        width = (vec_distance_xy(quad, &quad->v[2]) + vec_distance_xy(&quad->v[1], &quad->v[3])) * 0.5f;
        height = (vec_distance_xy(quad, &quad->v[1]) + vec_distance_xy(&quad->v[1], &quad->v[2])) * 0.5f;
        if (phoenix_cutscene_screen_effect.list == 0) {
            phoenix_cutscene_screen_effect.list = (vu0_q *)&phoenix_cutscene_screen_quad_buffer;
        }
        if (height < width) {
            phoenix_cutscene_screen_effect.unk_24 = 1.0f;
            phoenix_cutscene_screen_effect.unk_28 = height / width;
        } else {
            phoenix_cutscene_screen_effect.unk_28 = 1.0f;
            phoenix_cutscene_screen_effect.unk_24 = width / height;
        }
        phoenix_cutscene_screen_effect.unk_00 = quad->unk_40;
        for (i = 0; i < 4; i++) {
            phoenix_cutscene_screen_effect.list[i] = quad->v[i];
        }
        if (picture != 0 && phoenix_playing_scene.frame >= (picture->picture * 5 + 2) / 6 &&
            (picture->unk_04 * 5 + 2) / 6 >= phoenix_playing_scene.frame) {
            cutscene_screen_picture_save(phoenix_cutscene_screen_effect.list, picture);
            draw_callback2_add(cutscene_screen_picture_draw, 0);
            if (picture->unk_14 == 0) {
                visible = 0;
            }
        }
        if (noise != 0 && d != 0) {
            cutscene_screen_noise_save(phoenix_cutscene_screen_effect.list, noise);
            draw_callback2_add(cutscene_screen_noise_draw, 0);
            if (phoenix_cutscene_screen_noise_full != 0) {
                visible = 0;
            }
        }
    } else {
        visible = 0;
    }
    if (visible && quad->idx[0] >= 0) {
        phoenix_playing_scene.screen = &phoenix_cutscene_screen_effect;
        for (j = 0; j < 4; j++) {
            if (quad->idx[j] >= 0) {
                phoenix_playing_scene.screen->mobys[j] = phoenix_playing_scene.actors[quad->idx[j]];
            } else {
                phoenix_playing_scene.screen->mobys[j] = 0;
            }
        }
    } else {
        phoenix_playing_scene.screen = 0;
    }
}
/* localdecomp:end func_L03_004109D8 */
