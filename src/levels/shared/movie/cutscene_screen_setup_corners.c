#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_004109D8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q0;
    u8 pad10[0x10];
    u128_t *list;
    f32 x24;
    f32 x28;
    u8 pad2C[0x14];
    s32 x40[4];
} CutsceneScreenEffect;
typedef struct {
    u8 pad0[0x34];
    s32 frame;
    u8 pad38[0x18];
    CutsceneScreenEffect *cur;
    u8 pad54[0x1A0 - 0x54];
    s32 tab[1];
} CutsceneScreenSceneView;
typedef struct {
    u128_t v[4];
    u128_t x40;
    s32 start;
    s32 end;
    s32 idx[4];
} CutsceneScreenCorners;
extern CutsceneScreenSceneView phoenix_playing_scene;
extern CutsceneScreenEffect phoenix_cutscene_screen_effect;
extern u8 phoenix_cutscene_screen_quad_buffer;
extern u8 phoenix_cutscene_screen_noise_full;
extern f32 vec_distance_xy(void *, void *);
extern void cutscene_screen_picture_save(u128_t *, s32 *);
extern void cutscene_screen_noise_save(u128_t *, void *);
extern void cutscene_screen_picture_draw(void);
extern void cutscene_screen_noise_draw(void);
extern void draw_callback2_add(void *, s32);

/* Sets up the quad effect for the current sequence frame: while the frame is inside the quad's
   window it copies the corners and UV aspect into `phoenix_cutscene_screen_effect`, queues the optional picture
   and noise draws, and fills the four texture slots. The active pointer is cleared when outside
   the window or when a queued draw takes its place. */
void cutscene_screen_setup_corners(CutsceneScreenCorners *quad, s32 *picture, void *noise, void *d) {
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
            phoenix_cutscene_screen_effect.list = (u128_t *)&phoenix_cutscene_screen_quad_buffer;
        }
        if (height < width) {
            phoenix_cutscene_screen_effect.x24 = 1.0f;
            phoenix_cutscene_screen_effect.x28 = height / width;
        } else {
            phoenix_cutscene_screen_effect.x28 = 1.0f;
            phoenix_cutscene_screen_effect.x24 = width / height;
        }
        phoenix_cutscene_screen_effect.q0 = quad->x40;
        for (i = 0; i < 4; i++) {
            phoenix_cutscene_screen_effect.list[i] = quad->v[i];
        }
        if (picture != 0 && phoenix_playing_scene.frame >= (picture[0] * 5 + 2) / 6 &&
            (picture[1] * 5 + 2) / 6 >= phoenix_playing_scene.frame) {
            cutscene_screen_picture_save(phoenix_cutscene_screen_effect.list, picture);
            draw_callback2_add(cutscene_screen_picture_draw, 0);
            if (picture[5] == 0) {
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
        phoenix_playing_scene.cur = &phoenix_cutscene_screen_effect;
        for (j = 0; j < 4; j++) {
            if (quad->idx[j] >= 0) {
                phoenix_playing_scene.cur->x40[j] = phoenix_playing_scene.tab[quad->idx[j]];
            } else {
                phoenix_playing_scene.cur->x40[j] = 0;
            }
        }
    } else {
        phoenix_playing_scene.cur = 0;
    }
}
/* localdecomp:end func_L03_004109D8 */
