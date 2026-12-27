#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/globals_camera.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_00324BA8 */
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 unk_20;
    u8 pad21[0x30 - 0x21];
    u8 unk_30, pad31;
    s16 unk_32;
    u8 pad34[0x68 - 0x34];
    ExplosionL04SpawnExplosionVars *vars;
    u8 pad6C[0xC0 - 0x6C];
    vu0_v4 dir, unk_D0, unk_E0;
} M_325460;
extern struct Moby *moby_spawn_us(s32, s32);
extern struct CameraTransform camera_transform_marcadia_us[];
extern s32 current_view_index_us;
extern void vec_set_length_us(void *, void *, f32);
extern void gravity_direction_us(void *, void *, s32);
extern void vec3_cross_us(void *, void *, void *);
extern void moby_carry_delta(void *, void *, void *, void *);
extern s32 sphere_frustum_classify_us(void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern void explosion_emit_particles_us(void *, void *, void *, f32);
/* Spawns an explosion moby (class 0x13A0) at a position, sets its particle counts and flags and
   bursts its particles; returns the moby, or 0. */
M_325460 *explosion_l04_spawn_us(vu0_v4 *pos, s32 flag, s32 w20, s32 w24, s32 w28, s32 w2C, s32 w30, s32 w18,
                            s32 w34, s32 w1C, s32 w38, void *parent, f32 scale, f32 extra) {
    vu0_v4 dir, basis, shift, box, aim;
    struct Moby *m = moby_spawn_us(0x13A0, 0x80);
    if (m) {
        ExplosionL04SpawnExplosionVars *p;
        m->update_dist = 0xFF;
        m->draw_dist = 0x1FF;
        m->state = 0;
        p = m->pvar;
        *(vu0_q *)&m->position = *(vu0_q *)pos;
        m->position.w = 1.0f;
        vec_sub_ba(&dir, &*(vu0_v4 *)&camera_transform_marcadia_us[current_view_index_us].pos, &m->position);
        vec_set_length_us(&dir, &dir, 1.0f);
        gravity_direction_us(&m->position, &basis, 1);
        m->matrix[0] = dir;
        vec3_cross_us(&m->matrix[1], &m->matrix[0], &basis);
        vec_set_length_us(&m->matrix[1], &m->matrix[1], 1.0f);
        vec3_cross_us(&m->matrix[2], &m->matrix[1], &m->matrix[0]);
        m->matrix[0].w = m->matrix[1].w = m->matrix[2].w = 0.0f;
        p->scale = scale;
        p->unk_00 = 60;
        p->flame_count = w20;
        p->orange_count = w24;
        p->red_count = w28;
        p->smoke_count = w2C;
        p->spark_count = w30;
        p->dome = w34;
        p->unk_02 = 60;
        p->unk_08 = scale + scale;
        p->unk_0C = scale * 4.0f;
        p->screen_flash = w1C;
        p->unk_38 = w38;
        p->distort = w18;
        p->parent = parent;
        qzero(&shift);
        if (parent) moby_carry_delta(m, parent, &m->position, &shift);
        box = m->position;
        box.w = scale * 3.0f;
        if (sphere_frustum_classify_us(&box, 511.0f) == 1) {
            p->unk_04 = 10;
            p->unk_10 = 0.1f;
            if (flag && vec_distance_squared(pos, &*(vu0_v4 *)&camera_transform_marcadia_us[current_view_index_us].pos) < 2304.0f) {
                camera_transform_marcadia_us[0].timer = 40;
                camera_transform_marcadia_us[0].shake = 0.075f;
                camera_transform_marcadia_us[0].timer_2C = 0;
            }
            if (p->distort) {
                f32 a;
                vec_sub_ab(&aim, &m->position, &*(vu0_v4 *)&camera_transform_marcadia_us[current_view_index_us].pos);
                vec_set_length_us(&aim, &aim, 1.0f);
                a = fast_asin_us(vec3_dot_us(&aim, &*(vu0_v4 *)&camera_transform_marcadia_us[current_view_index_us].vector));
                if (1.5707963705062866f - a < 0.45378559827804565f) p->distort = 1;
                else p->distort = 0;
            }
        } else {
            p->unk_04 = 0;
            p->distort = 0;
        }
        explosion_emit_particles_us(m, &basis, &shift, extra);
    }
    return m;
}
/* localdecomp:end func_L04_00324BA8 */
