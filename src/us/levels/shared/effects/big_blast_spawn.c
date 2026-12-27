#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"


/* localdecomp:start func_L01_00348FF0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) Vector;
extern u8 camera_transform_us[];
/* Spawns the big blast moby (class 0xD4E) at position, facing along direction, and fires its
   opening burst. Returns the moby, or 0 if none is free. detail_level 1 is the full effect and
   higher values emit fewer particles; a ground_height of 6 or more units below the blast is
   discarded. The screen flash, rays and frame warp are only set up when the camera can see it. */
struct Moby *big_blast_spawn_us(s32 unused, vu0_q *position, vu0_q *direction, f32 height, s32 owner) {
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void func_L01_0044DF40_00348FF0(void *, f32 *, s32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern f32 func_L01_00440978_00348FF0(void);
    extern s32 coll_line_us(void *, void *, s32, s32, s32);
    extern s32 func_L01_004562A0_00348FF0(void *, s32, f32);
    extern void func_L01_003499E8_00348FF0(struct Moby *, f32 *, s32);
    Vector matrix;
    Vector offset;
    Vector test;
    struct Moby *m = moby_spawn_us(0xD4E, 0x80);
    struct BigBlastVars *v;
    if (m != 0) {
        f32 zero = 0.0f;
        m->update_dist = 255;
        m->draw_dist = 255;
        m->state = 0;
        v = m->pvar;
        *(vu0_q *)&m->position = *position;
        m->position.w = 1.0f;
        func_L01_0044DF40_00348FF0(&m->position, matrix.v, 1);
        *(vu0_q *)&m->matrix[0] = *direction;
        vec3_cross_us(&m->matrix[1], m->matrix, &matrix);
        vec_set_length_us(&m->matrix[1], &m->matrix[1], 1.0f);
        vec3_cross_us(&m->matrix[2], &m->matrix[1], m->matrix);
        m->matrix[2].w = zero;
        m->matrix[1].w = zero;
        m->matrix[0].w = zero;
        v->detail_level = owner;
        vec_scale_us(offset.v, &m->matrix[0].x, 0.5f);
        vec_add_ab(&m->position, &m->position, &offset);
        if (height != zero && m->position.z - height >= 6.0f) height = zero;
        v->ground_height = height;
        v->angle_0 = func_L01_00440978_00348FF0();
        v->angle_4 = func_L01_00440978_00348FF0();
        v->angle_8 = func_L01_00440978_00348FF0();
        v->angle_C = func_L01_00440978_00348FF0();
        v->angle_10 = func_L01_00440978_00348FF0();
        v->angle_14 = func_L01_00440978_00348FF0();
        v->core_frames = 20;
        v->life_frames = 60;
        v->core_per_frame = 0.05f;
        v->life_per_frame = 0.016666668f;
        v->core_fade_frames = 17;
        v->core_fade_per_frame = 0.05882353f;
        v->glow_fade_frames = 40;
        v->glow_fade_per_frame = 0.025f;
        if (coll_line_us(&m->position, camera_transform_us, 18, 0, 0)) {
            v->ray_frames = 0;
        } else {
            v->ray_frames = 16;
            v->ray_per_frame = 0.0625f;
            *(vu0_q *)&test = *(vu0_q *)&m->position;
            test.v[3] = 1.0f;
            if (func_L01_004562A0_00348FF0(&test, 0, 128.0f) == 1) {
                f32 fade_step = 0.25f;
                s32 fade_time = 4;
                f32 step = 0.06666667f;
                s32 duration = 16;
                v->flash_frames = fade_time;
                v->flash_per_frame = fade_step;
                v->warp_per_frame = step;
                v->warp_frames = duration;
            } else {
                v->flash_frames = 0;
                v->warp_frames = 0;
            }
        }
        func_L01_003499E8_00348FF0(m, matrix.v, owner);
    }
    return m;
}
/* localdecomp:end func_L01_00348FF0 */
