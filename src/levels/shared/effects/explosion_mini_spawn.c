#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L07_0034AC60 */
typedef struct { vu0_v4 pos; u8 pad10[0x10]; f32 f20; u8 pad24[4]; s32 w28; s32 w2C; u8 pad30[0x350]; vu0_v4 v380; u8 pad390[0xD0]; } C_0034AC60;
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
} V_0034AC60;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 pad31;
    s16 h32;
    u8 pad34[0x68 - 0x34];
    V_0034AC60 *vars;
    u8 pad6C[0xC0 - 0x6C];
    vu0_v4 m[3];
} M_0034AC60;
extern s32 D_001D52F0;
extern C_0034AC60 D_L07_001E1EC0[];

/* Spawns a small explosion (class 0xEAE) of the given size at pos and returns it, or 0. The
   counts set how many particles of each kind it throws; flash is kept only when the camera faces
   it, and shake_camera shakes the camera when it is within 48 units. */
void *func_L07_0034AC60(f32 size, vu0_q *pos, s32 shake_camera, s32 burst_count_a, s32 burst_count_b, s32 burst_count_c, s32 smoke_count, s32 glare_count, s32 flash,
                        s32 with_dome, s32 w1C)
{
    extern u8 *func_003C24B0(s32, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CE90(void *, void *, void *);
    extern s32 func_0038DC20(void *, f32);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038D0C8(f32);
    extern void func_L07_0034B180(void *, void *);
    vu0_v4 to_camera;
    vu0_v4 axis;
    vu0_v4 sphere;
    vu0_v4 from_camera;
    M_0034AC60 *self = (M_0034AC60 *)func_003C24B0(0xEAE, 0x80);
    V_0034AC60 *vars;

    if (self != 0) {
        self->b30 = 0xFF;
        self->h32 = 0xFF;
        self->state = 0;
        vars = self->vars;
        *(vu0_q *)&self->pos = *pos;
        self->pos.w = 1.0f;
        vec_sub_ba(&to_camera, &D_L07_001E1EC0[D_001D52F0].pos, &self->pos);
        func_0038CF68(&to_camera, &to_camera, 1.0f);
        func_003C5180(&self->pos, &axis, 1);
        *(vu0_q *)&self->m[0] = *(vu0_q *)&to_camera;
        func_0038CE90(&self->m[1], &self->m[0], &axis);
        func_0038CF68(&self->m[1], &self->m[1], 1.0f);
        func_0038CE90(&self->m[2], &self->m[1], &self->m[0]);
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
        if (func_0038DC20(&sphere, 128.0f) == 1) {
            vars->h4 = 8;
            vars->f10 = 0.125f;
            if (shake_camera != 0) {
                if (func_0038CF00(pos, &D_L07_001E1EC0[D_001D52F0]) < 48.0f) {
                    D_L07_001E1EC0[0].w28 = 0x21;
                    D_L07_001E1EC0[0].f20 = 0.075f;
                    D_L07_001E1EC0[0].w2C = 0;
                }
            }
            if (vars->w18 != 0) {
                vec_sub_ab(&from_camera, &self->pos, &D_L07_001E1EC0[D_001D52F0].pos);
                func_0038CF68(&from_camera, &from_camera, 1.0f);
                if (1.5707964f - func_0038D0C8(func_0038CE68(&from_camera, &D_L07_001E1EC0[D_001D52F0].v380)) < 0.4537856f) {
                    vars->w18 = 1;
                } else {
                    vars->w18 = 0;
                }
            }
        } else {
            vars->h4 = 0;
            vars->w18 = 0;
        }
        func_L07_0034B180(self, &axis);
    }
    return self;
}
/* localdecomp:end func_L07_0034AC60 */
