#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L07_0034AC60 */
extern s32 current_view_index;
extern struct AnnihilationCamera annihilation_camera[];

/* Spawns a small explosion (class 0xEAE) of the given size at pos and returns it, or 0. The
   counts set how many particles of each kind it throws; flash is kept only when the camera faces
   it, and shake_camera shakes the camera when it is within 48 units. */
void *explosion_mini_spawn(f32 size, vu0_q *pos, s32 shake_camera, s32 burst_count_a, s32 burst_count_b, s32 burst_count_c, s32 smoke_count, s32 glare_count, s32 flash,
                        s32 with_dome, s32 w1C)
{
    extern u8 *moby_spawn(s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec3_cross(void *, void *, void *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern f32 vec_distance(void *, void *);
    extern f32 vec3_dot(void *, void *);
    extern f32 fast_asin(f32);
    extern void explosion_mini_burst(void *, void *);
    vu0_v4 to_camera;
    vu0_v4 axis;
    vu0_v4 sphere;
    vu0_v4 from_camera;
    struct Moby *self = (struct Moby *)moby_spawn(0xEAE, 0x80);
    MiniExplosionSpawnVars *vars;

    if (self != 0) {
        self->update_dist = 0xFF;
        self->draw_dist = 0xFF;
        self->state = 0;
        vars = self->pvar;
        *(vu0_q *)&self->position = *pos;
        self->position.w = 1.0f;
        vec_sub_ba(&to_camera, &annihilation_camera[current_view_index].x, &self->position);
        vec_set_length(&to_camera, &to_camera, 1.0f);
        gravity_direction(&self->position, &axis, 1);
        self->matrix[0] = to_camera;
        vec3_cross(&self->matrix[1], &self->matrix[0], &axis);
        vec_set_length(&self->matrix[1], &self->matrix[1], 1.0f);
        vec3_cross(&self->matrix[2], &self->matrix[1], &self->matrix[0]);
        self->matrix[0].w = self->matrix[1].w = self->matrix[2].w = 0.0f;
        vars->burst_count_a = burst_count_a;
        vars->burst_count_b = burst_count_b;
        vars->burst_count_c = burst_count_c;
        vars->smoke_count = smoke_count;
        vars->glare_count = glare_count;
        vars->with_dome = with_dome;
        vars->unk_02 = vars->unk_00 = 50;
        vars->unk_08 = size + size;
        vars->unk_0C = size * 4.0f;
        vars->unk_1C = w1C;
        vars->unk_18 = flash;
        vars->size = size;
        sphere = self->position;
        sphere.w = size * 3.0f;
        if (sphere_frustum_classify(&sphere, 128.0f) == 1) {
            vars->unk_04 = 8;
            vars->unk_10 = 0.125f;
            if (shake_camera != 0) {
                if (vec_distance(pos, &annihilation_camera[current_view_index]) < 48.0f) {
                    annihilation_camera[0].timer = 0x21;
                    annihilation_camera[0].scale = 0.075f;
                    annihilation_camera[0].state = 0;
                }
            }
            if (vars->unk_18 != 0) {
                vec_sub_ab(&from_camera, &self->position, &annihilation_camera[current_view_index].x);
                vec_set_length(&from_camera, &from_camera, 1.0f);
                if (1.5707964f - fast_asin(vec3_dot(&from_camera, &annihilation_camera[current_view_index].direction)) < 0.4537856f) {
                    vars->unk_18 = 1;
                } else {
                    vars->unk_18 = 0;
                }
            }
        } else {
            vars->unk_04 = 0;
            vars->unk_18 = 0;
        }
        explosion_mini_burst(self, &axis);
    }
    return self;
}
/* localdecomp:end func_L07_0034AC60 */
