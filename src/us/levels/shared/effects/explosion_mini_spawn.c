#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L07_0034A120 */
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
extern s32 current_view_index_us;
extern MiniExplosionCamera annihilation_camera_us[];

void *explosion_mini_spawn(f32 size, vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s32 w30, s32 w18,
                        s32 w34, s32 w1C)
{
    extern u8 *func_003BCFB0(s32, s32);
    extern void func_00388830(void *, void *, f32);
    extern void func_003BFC18(void *, void *, s32);
    extern void func_00388758(void *, void *, void *);
    extern s32 func_003894E8(void *, f32);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_00388730(void *, void *);
    extern f32 func_00388990(f32);
    extern void explosion_mini_burst(void *, void *);
    vu0_v4 delta;
    vu0_v4 axis;
    vu0_v4 sphere;
    vu0_v4 diff;
    MiniExplosionSpawnMoby *self = (MiniExplosionSpawnMoby *)func_003BCFB0(0xEAE, 0x80);
    MiniExplosionSpawnVars *v;

    if (self != 0) {
        self->b30 = 0xFF;
        self->h32 = 0xFF;
        self->state = 0;
        v = self->vars;
        *(vu0_q *)&self->pos = *pos;
        self->pos.w = 1.0f;
        vec_sub_ba(&delta, &annihilation_camera_us[current_view_index_us].pos, &self->pos);
        func_00388830(&delta, &delta, 1.0f);
        func_003BFC18(&self->pos, &axis, 1);
        *(vu0_q *)&self->m[0] = *(vu0_q *)&delta;
        func_00388758(&self->m[1], &self->m[0], &axis);
        func_00388830(&self->m[1], &self->m[1], 1.0f);
        func_00388758(&self->m[2], &self->m[1], &self->m[0]);
        self->m[0].w = self->m[1].w = self->m[2].w = 0.0f;
        v->w20 = w20;
        v->w24 = w24;
        v->w28 = w28;
        v->w2C = w2C;
        v->w30 = w30;
        v->w34 = w34;
        v->h2 = v->h0 = 60;
        v->f8 = size + size;
        v->fC = size * 4.0f;
        v->w1C = w1C;
        v->w18 = w18;
        v->f14 = size;
        *(vu0_q *)&sphere = *(vu0_q *)&self->pos;
        sphere.w = size * 3.0f;
        if (func_003894E8(&sphere, 128.0f) == 1) {
            v->h4 = 10;
            v->f10 = 0.1f;
            if (notify != 0) {
                if (func_003887C8(pos, &annihilation_camera_us[current_view_index_us]) < 48.0f) {
                    annihilation_camera_us[0].w28 = 0x28;
                    annihilation_camera_us[0].f20 = 0.075f;
                    annihilation_camera_us[0].w2C = 0;
                }
            }
            if (v->w18 != 0) {
                vec_sub_ab(&diff, &self->pos, &annihilation_camera_us[current_view_index_us].pos);
                func_00388830(&diff, &diff, 1.0f);
                if (1.5707964f - func_00388990(func_00388730(&diff, &annihilation_camera_us[current_view_index_us].v380)) < 0.4537856f) {
                    v->w18 = 1;
                } else {
                    v->w18 = 0;
                }
            }
        } else {
            v->h4 = 0;
            v->w18 = 0;
        }
        explosion_mini_burst(self, &axis);
    }
    return self;
}
/* localdecomp:end func_L07_0034A120 */
