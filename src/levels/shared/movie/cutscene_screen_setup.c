#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00423068 */
typedef struct {
    vu0_v4 pos;
    u8 p10[0x10];
    s128 *buf;
    f32 f24;
    f32 f28;
    s32 f2C;
    u8 p30[0x10];
    void *f40[4];
} CutsceneScreenEffect;
typedef struct {
    u8 p0[0x34];
    s32 f34;
    u8 p38[0x18];
    CutsceneScreenEffect *f50;
    u8 p54[0x1A0 - 0x54];
    void *list[1];
} CutsceneScreenSceneView;
typedef struct {
    vu0_v4 dir;
    vu0_v4 pos;
    vu0_v4 rot;
    f32 f30;
    f32 size;
    s32 lo;
    s32 hi;
    s32 idx;
    s32 f44[4];
} CutsceneScreenQuad;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[4];
    u8 *f24;
    u8 p28[4];
    f32 f2C;
    u8 p30[0xC0 - 0x30];
    u8 mtx[0x40];
} CutsceneScreenMoby;
extern CutsceneScreenSceneView playing_scene;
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
extern CutsceneScreenEffect cutscene_screen_effect;
void cutscene_screen_picture_save(s128 *a0, s32 a1);
void cutscene_screen_noise_save(s128 *a0, s32 a1);
void cutscene_screen_picture_draw(void);

/* Sets up this frame's quads for a screen effect in the playing scene while the scene frame is
   inside its time window: transforms the four corners onto a moby and registers the picture and
   static draw callbacks. Also sets or clears the scene's pointer to the effect record and its
   four extra mobys. */
void cutscene_screen_setup(CutsceneScreenQuad *screen, s32 *picture, s32 noise, s32 show_noise, CutsceneScreenMoby *moby, s32 a5, s32 slot) {
    s128 basis[3];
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
    if ((screen->lo * 5 + 2) / 6 <= playing_scene.f34 && playing_scene.f34 <= (screen->hi * 5 + 2) / 6) {
        scale = -1.0f;
        if (cutscene_screen_effect.buf == 0) {
            cutscene_screen_effect.buf = (s128 *)&cutscene_screen_quad_buffer;
        }
        mat3_from_euler_vu0(basis, &screen->rot);
        for (i = 0; i < 4; i++) {
            *(s128 *)&local = 0;
            local.y = screen->size;
            if (i < 2) {
                local.y = -screen->size;
            }
            if (i & 1) {
                local.z = 1.0f;
            } else {
                local.z = -1.0f;
            }
            *(s128 *)&corner = *(s128 *)&local;
            vec_rotate_by_matrix((s128 *)&cutscene_screen_local_corners + i, &corner, basis);
            if (scale < 0.0f) {
                *(s128 *)&local = ((s128 *)&cutscene_screen_local_corners)[i];
                vec_set_length(&local, &local, 1.0f);
                scale = 1.0f / fabs_asm(local.z);
            }
        }
        cutscene_screen_effect.f28 = 1.0f / screen->size;
        cutscene_screen_effect.f24 = cutscene_screen_u_scale;
        *(s128 *)&cutscene_screen_effect.pos = *(s128 *)&screen->pos;
        vec_rotate_by_matrix(&cutscene_screen_offset, screen, basis);
        if (moby == 0) {
            moby = playing_scene.list[screen->idx];
        }
        moby_scale = moby->f2C / *(f32 *)(moby->f24 + 0x24);
        first_corner = slot * 4;
        for (j = 0; j < 4; j++) {
            vec_set_length(&corner, (s128 *)&cutscene_screen_local_corners + j, screen->f30 * scale);
            vec_rotate_by_matrix(cutscene_screen_effect.buf + (first_corner + j), &corner, moby->mtx);
            vec_scale(cutscene_screen_effect.buf + (first_corner + j), cutscene_screen_effect.buf + (first_corner + j), moby_scale);
            vec_add_ba(&cutscene_screen_effect.buf[first_corner + j], &cutscene_screen_effect.buf[first_corner + j], &moby->pos);
            vec_add_ba(&cutscene_screen_effect.buf[first_corner + j], &cutscene_screen_effect.buf[first_corner + j], &cutscene_screen_offset);
        }
        if (picture != 0 && (picture[0] * 5 + 2) / 6 <= playing_scene.f34 && playing_scene.f34 <= (picture[1] * 5 + 2) / 6) {
            cutscene_screen_picture_save(cutscene_screen_effect.buf + first_corner, (s32)picture);
            draw_callback2_add(cutscene_screen_picture_draw, 0);
            if (picture[5] == 0) {
                keep_view = 0;
            }
        }
        if (noise != 0 && show_noise != 0) {
            cutscene_screen_noise_save(cutscene_screen_effect.buf, noise);
            draw_callback2_add(cutscene_screen_noise_draw, 0);
            if (cutscene_screen_noise_full != 0) {
                keep_view = 0;
            }
        }
    } else {
        keep_view = 0;
    }
    if (keep_view != 0 && screen->f44[0] >= 0) {
        playing_scene.f50 = &cutscene_screen_effect;
        for (c = 0; c < 4; c++) {
            if (screen->f44[c] >= 0) {
                playing_scene.f50->f40[c] = playing_scene.list[screen->f44[c]];
            } else {
                playing_scene.f50->f40[c] = 0;
            }
        }
        playing_scene.f50->f2C = a5;
    } else {
        playing_scene.f50 = 0;
    }
}
/* localdecomp:end func_L01_00423068 */

LINKER_REMNANT("asm/levels", func_L01_004234E0);
