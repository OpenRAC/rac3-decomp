#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_00325460 */
typedef struct {
    s16 h0, h2, h4, pad6;
    f32 f8, fC, f10, f14;
    s32 w18, w1C, w20, w24, w28, w2C, w30, w34, w38;
    void *p3C;
} ExplosionVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30, pad31;
    s16 h32;
    u8 pad34[0x68 - 0x34];
    ExplosionVars *vars;
    u8 pad6C[0xC0 - 0x6C];
    vu0_v4 vC0, vD0, vE0;
} ExplosionMoby;
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 w28, w2C;
    u8 pad30[0x380 - 0x30];
    vu0_v4 v380;
    u8 pad390[0x460 - 0x390];
} ExplosionCameraView;
extern ExplosionMoby *moby_spawn(s32, s32);
extern ExplosionCameraView camera_transform_marcadia[];
extern s32 current_view_index;
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void moby_carry_delta(void *, void *, void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void explosion_emit_particles(void *, void *, void *, f32);
/* Spawns an explosion moby (class 0x13A0) at a position, sets its particle counts and flags and
   bursts its particles; returns the moby, or 0. With shake set, a fully visible blast within 48
   units of the camera also shakes it; the screen distortion is kept only when the camera faces
   the blast. */
ExplosionMoby *explosion_l04_spawn(vu0_v4 *pos, s32 shake, s32 flame_count, s32 orange_count, s32 red_count, s32 smoke_count, s32 spark_count, s32 distort,
                            s32 dome, s32 screen_flash, s32 w38, void *parent, f32 scale, f32 blast_size) {
    vu0_v4 to_camera, basis, carry, bounds, aim;
    ExplosionMoby *moby = moby_spawn(0x13A0, 0x80);
    if (moby) {
        ExplosionVars *pvars;
        moby->b30 = 0xFF;
        moby->h32 = 0x1FF;
        moby->b20 = 0;
        pvars = moby->vars;
        *(vu0_q *)&moby->pos = *(vu0_q *)pos;
        moby->pos.w = 1.0f;
        vec_sub_ba(&to_camera, &camera_transform_marcadia[current_view_index].pos, &moby->pos);
        vec_set_length(&to_camera, &to_camera, 1.0f);
        gravity_direction(&moby->pos, &basis, 1);
        moby->vC0 = to_camera;
        vec3_cross(&moby->vD0, &moby->vC0, &basis);
        vec_set_length(&moby->vD0, &moby->vD0, 1.0f);
        vec3_cross(&moby->vE0, &moby->vD0, &moby->vC0);
        moby->vC0.w = moby->vD0.w = moby->vE0.w = 0.0f;
        pvars->f14 = scale;
        pvars->h0 = 50;
        pvars->w20 = flame_count;
        pvars->w24 = orange_count;
        pvars->w28 = red_count;
        pvars->w2C = smoke_count;
        pvars->w30 = spark_count;
        pvars->w34 = dome;
        pvars->h2 = 50;
        pvars->f8 = scale + scale;
        pvars->fC = scale * 4.0f;
        pvars->w1C = screen_flash;
        pvars->w38 = w38;
        pvars->w18 = distort;
        pvars->p3C = parent;
        qzero(&carry);
        if (parent) moby_carry_delta(moby, parent, &moby->pos, &carry);
        bounds = moby->pos;
        bounds.w = scale * 3.0f;
        if (sphere_frustum_classify(&bounds, 511.0f) == 1) {
            pvars->h4 = 8;
            pvars->f10 = 0.125f;
            if (shake && vec_distance_squared(pos, &camera_transform_marcadia[current_view_index].pos) < 2304.0f) {
                camera_transform_marcadia[0].w28 = 33;
                camera_transform_marcadia[0].f20 = 0.075f;
                camera_transform_marcadia[0].w2C = 0;
            }
            if (pvars->w18) {
                f32 angle;
                vec_sub_ab(&aim, &moby->pos, &camera_transform_marcadia[current_view_index].pos);
                vec_set_length(&aim, &aim, 1.0f);
                angle = fast_asin(vec3_dot(&aim, &camera_transform_marcadia[current_view_index].v380));
                if (1.5707963705062866f - angle < 0.45378559827804565f) pvars->w18 = 1;
                else pvars->w18 = 0;
            }
        } else {
            pvars->h4 = 0;
            pvars->w18 = 0;
        }
        explosion_emit_particles(moby, &basis, &carry, blast_size);
    }
    return moby;
}
/* localdecomp:end func_L04_00325460 */
