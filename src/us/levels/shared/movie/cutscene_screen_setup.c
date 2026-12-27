#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "vu0.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"
#include "structs/moby.h"


/*
 * NTSC-U version of `cutscene_screen_setup` in src/levels/shared/movie/cutscene_screen_setup.c:
 * both frame ranges are already in 60 Hz units.
 */
/* localdecomp:start func_L01_004203A8 */
typedef struct {
    vu0_v4 pos;
    u8 unk_10[0x10];
    vu0_q *buf;
    f32 unk_24;
    f32 unk_28;
    s32 unk_2C;
    u8 unk_30[0x10];
    void *unk_40[4];
} S_004203A8;
extern CutscenePlayback playing_scene_us;
extern u8 cutscene_screen_quad_buffer;
extern u8 cutscene_screen_local_corners;
extern u8 cutscene_screen_offset;
extern f32 cutscene_screen_u_scale;
extern u8 D_L01_001D6AF5;
__asm__(".extern D_L01_001D6B00, 1");
__asm__(".extern D_L01_001D6B40, 1");
__asm__(".extern D_L01_001D6B80, 1");
__asm__(".extern D_L01_001D6B94, 4");
__asm__(".extern D_L01_001D6AF5, 1");
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void draw_callback2_add(void *, s32);
extern void cutscene_screen_noise_draw_us(void);
extern S_004203A8 D_L01_002E6920;


void cutscene_screen_picture_save(vu0_q *a0, s32 a1);
void cutscene_screen_noise_save(vu0_q *a0, s32 a1);
void cutscene_screen_picture_draw(void);

/* Sets up this frame's quads for a screen effect in the playing scene while the scene frame is
   inside its time window: transforms the four corners onto a moby and registers the picture and
   static draw callbacks. Also sets or clears the scene's pointer to the effect record and its
   four extra mobys. */
void cutscene_screen_setup_us(CutsceneScreenQuad *l, struct Picture *a1, s32 a2, s32 a3, struct Moby *a4, s32 a5, s32 a6) {
    vu0_q mtx[3];
    vu0_v4 tmp;
    vu0_v4 q;
    s32 flag;
    s32 i;
    s32 j;
    s32 c;
    s32 base;
    f32 scale;
    f32 r;

    flag = 1;
    if (l->lo <= playing_scene_us.frame && playing_scene_us.frame <= l->hi) {
        scale = -1.0f;
        if (D_L01_002E6920.buf == 0) {
            D_L01_002E6920.buf = (vu0_q *)&cutscene_screen_quad_buffer;
        }
        mat3_from_euler_vu0_us(mtx, &l->rot);
        for (i = 0; i < 4; i++) {
            *(vu0_q *)&q = 0;
            q.y = l->size;
            if (i < 2) {
                q.y = -l->size;
            }
            if (i & 1) {
                q.z = 1.0f;
            } else {
                q.z = -1.0f;
            }
            tmp = q;
            vec_rotate_by_matrix_us((vu0_q *)&cutscene_screen_local_corners + i, &tmp, mtx);
            if (scale < 0.0f) {
                *(vu0_q *)&q = ((vu0_q *)&cutscene_screen_local_corners)[i];
                vec_set_length_us(&q, &q, 1.0f);
                scale = 1.0f / fabs_asm(q.z);
            }
        }
        D_L01_002E6920.unk_28 = 1.0f / l->size;
        D_L01_002E6920.unk_24 = cutscene_screen_u_scale;
        D_L01_002E6920.pos = l->pos;
        vec_rotate_by_matrix_us(&cutscene_screen_offset, l, mtx);
        if (a4 == 0) {
            a4 = playing_scene_us.actors[l->idx];
        }
        r = a4->scale / ((CutsceneScreenMobyUnk24 *)a4->pclass)->unk_24;
        base = a6 * 4;
        for (j = 0; j < 4; j++) {
            vec_set_length_us(&tmp, (vu0_q *)&cutscene_screen_local_corners + j, l->unk_30 * scale);
            vec_rotate_by_matrix_us(D_L01_002E6920.buf + (base + j), &tmp, a4->matrix);
            vec_scale_us(D_L01_002E6920.buf + (base + j), D_L01_002E6920.buf + (base + j), r);
            vec_add_ba(&D_L01_002E6920.buf[base + j], &D_L01_002E6920.buf[base + j], &a4->position);
            vec_add_ba(&D_L01_002E6920.buf[base + j], &D_L01_002E6920.buf[base + j], &cutscene_screen_offset);
        }
        if (a1 != 0 && a1->picture <= playing_scene_us.frame && playing_scene_us.frame <= a1->unk_04) {
            cutscene_screen_picture_save(D_L01_002E6920.buf + base, (s32)a1);
            draw_callback2_add(cutscene_screen_picture_draw, 0);
            if (a1->unk_14 == 0) {
                flag = 0;
            }
        }
        if (a2 != 0 && a3 != 0) {
            cutscene_screen_noise_save(D_L01_002E6920.buf, a2);
            draw_callback2_add(cutscene_screen_noise_draw_us, 0);
            if (D_L01_001D6AF5 != 0) {
                flag = 0;
            }
        }
    } else {
        flag = 0;
    }
    if (flag != 0 && l->unk_44[0] >= 0) {
        playing_scene_us.screen = &D_L01_002E6920;
        for (c = 0; c < 4; c++) {
            if (l->unk_44[c] >= 0) {
                playing_scene_us.screen->mobys[c] = playing_scene_us.actors[l->unk_44[c]];
            } else {
                playing_scene_us.screen->mobys[c] = 0;
            }
        }
        playing_scene_us.screen->panel_count = a5;
    } else {
        playing_scene_us.screen = 0;
    }
}
/* localdecomp:end func_L01_004203A8 */
