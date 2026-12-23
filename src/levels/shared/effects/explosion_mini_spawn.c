#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L07_0034AC60 */
typedef struct { vu0_v4 pos; u8 pad10[0x10]; f32 f20; u8 pad24[4]; s32 w28; s32 w2C; u8 pad30[0x350]; vu0_v4 v380; u8 pad390[0xD0]; } MiniExplosionCamera;
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
} MiniExplosionSpawnVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 pad31;
    s16 h32;
    u8 pad34[0x68 - 0x34];
    MiniExplosionSpawnVars *vars;
    u8 pad6C[0xC0 - 0x6C];
    vu0_v4 m[3];
} MiniExplosionSpawnMoby;
extern s32 current_view_index;
extern MiniExplosionCamera annihilation_camera[];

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
    MiniExplosionSpawnMoby *self = (MiniExplosionSpawnMoby *)moby_spawn(0xEAE, 0x80);
    MiniExplosionSpawnVars *vars;

    if (self != 0) {
        self->b30 = 0xFF;
        self->h32 = 0xFF;
        self->state = 0;
        vars = self->vars;
        *(vu0_q *)&self->pos = *pos;
        self->pos.w = 1.0f;
        vec_sub_ba(&to_camera, &annihilation_camera[current_view_index].pos, &self->pos);
        vec_set_length(&to_camera, &to_camera, 1.0f);
        gravity_direction(&self->pos, &axis, 1);
        *(vu0_q *)&self->m[0] = *(vu0_q *)&to_camera;
        vec3_cross(&self->m[1], &self->m[0], &axis);
        vec_set_length(&self->m[1], &self->m[1], 1.0f);
        vec3_cross(&self->m[2], &self->m[1], &self->m[0]);
        self->m[0].w = self->m[1].w = self->m[2].w = 0.0f;
        vars->w20 = burst_count_a;
        vars->w24 = burst_count_b;
        vars->w28 = burst_count_c;
        vars->w2C = smoke_count;
        vars->w30 = glare_count;
        vars->w34 = with_dome;
        vars->h2 = vars->h0 = 50;
        vars->f8 = size + size;
        vars->fC = size * 4.0f;
        vars->w1C = w1C;
        vars->w18 = flash;
        vars->f14 = size;
        *(vu0_q *)&sphere = *(vu0_q *)&self->pos;
        sphere.w = size * 3.0f;
        if (sphere_frustum_classify(&sphere, 128.0f) == 1) {
            vars->h4 = 8;
            vars->f10 = 0.125f;
            if (shake_camera != 0) {
                if (vec_distance(pos, &annihilation_camera[current_view_index]) < 48.0f) {
                    annihilation_camera[0].w28 = 0x21;
                    annihilation_camera[0].f20 = 0.075f;
                    annihilation_camera[0].w2C = 0;
                }
            }
            if (vars->w18 != 0) {
                vec_sub_ab(&from_camera, &self->pos, &annihilation_camera[current_view_index].pos);
                vec_set_length(&from_camera, &from_camera, 1.0f);
                if (1.5707964f - fast_asin(vec3_dot(&from_camera, &annihilation_camera[current_view_index].v380)) < 0.4537856f) {
                    vars->w18 = 1;
                } else {
                    vars->w18 = 0;
                }
            }
        } else {
            vars->h4 = 0;
            vars->w18 = 0;
        }
        explosion_mini_burst(self, &axis);
    }
    return self;
}
/* localdecomp:end func_L07_0034AC60 */
