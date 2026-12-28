#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L07_0034A120 */
extern s32 current_view_index_us;
extern struct AnnihilationCamera annihilation_camera_us[];

/* Spawns a small explosion (class 0xEAE) of the given size at pos and returns it, or 0. */
void *explosion_mini_spawn_us(f32 size, vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s32 w30, s32 w18,
                        s32 w34, s32 w1C)
{
    extern u8 *moby_spawn_us(s32, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void gravity_direction_us(void *, void *, s32);
    extern void vec3_cross_us(void *, void *, void *);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern f32 vec_distance_us(void *, void *);
    extern f32 vec3_dot_us(void *, void *);
    extern f32 fast_asin_us(f32);
    extern void explosion_mini_burst_us(void *, void *);
    vu0_v4 delta;
    vu0_v4 axis;
    vu0_v4 sphere;
    vu0_v4 diff;
    struct Moby *self = (struct Moby *)moby_spawn_us(0xEAE, 0x80);
    MiniExplosionSpawnVars *v;

    if (self != 0) {
        self->update_dist = 0xFF;
        self->draw_dist = 0xFF;
        self->state = 0;
        v = self->pvar;
        *(vu0_q *)&self->position = *pos;
        self->position.w = 1.0f;
        vec_sub_ba(&delta, &annihilation_camera_us[current_view_index_us].x, &self->position);
        vec_set_length_us(&delta, &delta, 1.0f);
        gravity_direction_us(&self->position, &axis, 1);
        self->matrix[0] = delta;
        vec3_cross_us(&self->matrix[1], &self->matrix[0], &axis);
        vec_set_length_us(&self->matrix[1], &self->matrix[1], 1.0f);
        vec3_cross_us(&self->matrix[2], &self->matrix[1], &self->matrix[0]);
        self->matrix[0].w = self->matrix[1].w = self->matrix[2].w = 0.0f;
        v->burst_count_a = w20;
        v->burst_count_b = w24;
        v->burst_count_c = w28;
        v->smoke_count = w2C;
        v->glare_count = w30;
        v->with_dome = w34;
        v->unk_02 = v->unk_00 = 60;
        v->unk_08 = size + size;
        v->unk_0C = size * 4.0f;
        v->unk_1C = w1C;
        v->unk_18 = w18;
        v->size = size;
        sphere = self->position;
        sphere.w = size * 3.0f;
        if (sphere_frustum_classify_us(&sphere, 128.0f) == 1) {
            v->unk_04 = 10;
            v->unk_10 = 0.1f;
            if (notify != 0) {
                if (vec_distance_us(pos, &annihilation_camera_us[current_view_index_us]) < 48.0f) {
                    annihilation_camera_us[0].timer = 0x28;
                    annihilation_camera_us[0].scale = 0.075f;
                    annihilation_camera_us[0].state = 0;
                }
            }
            if (v->unk_18 != 0) {
                vec_sub_ab(&diff, &self->position, &annihilation_camera_us[current_view_index_us].x);
                vec_set_length_us(&diff, &diff, 1.0f);
                if (1.5707964f - fast_asin_us(vec3_dot_us(&diff, &annihilation_camera_us[current_view_index_us].direction)) < DEG_TO_RAD(26.0f)) {
                    v->unk_18 = 1;
                } else {
                    v->unk_18 = 0;
                }
            }
        } else {
            v->unk_04 = 0;
            v->unk_18 = 0;
        }
        explosion_mini_burst_us(self, &axis);
    }
    return self;
}
/* localdecomp:end func_L07_0034A120 */
