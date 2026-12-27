#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L04_00325460 */
extern struct Moby *moby_spawn(s32, s32);
extern struct CameraTransform camera_transform_marcadia[];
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
struct Moby *explosion_l04_spawn(vu0_v4 *pos, s32 shake, s32 flame_count, s32 orange_count, s32 red_count, s32 smoke_count, s32 spark_count, s32 distort,
                            s32 dome, s32 screen_flash, s32 w38, void *parent, f32 scale, f32 blast_size) {
    vu0_v4 to_camera, basis, carry, bounds, aim;
    struct Moby *moby = moby_spawn(0x13A0, 0x80);
    if (moby) {
        ExplosionL04SpawnExplosionVars *pvars;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->state = 0;
        pvars = moby->pvar;
        *(vu0_q *)&moby->position = *(vu0_q *)pos;
        moby->position.w = 1.0f;
        vec_sub_ba(&to_camera, &*(vu0_v4 *)&camera_transform_marcadia[current_view_index].pos, &moby->position);
        vec_set_length(&to_camera, &to_camera, 1.0f);
        gravity_direction(&moby->position, &basis, 1);
        moby->matrix[0] = to_camera;
        vec3_cross(&moby->matrix[1], &moby->matrix[0], &basis);
        vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
        vec3_cross(&moby->matrix[2], &moby->matrix[1], &moby->matrix[0]);
        moby->matrix[0].w = moby->matrix[1].w = moby->matrix[2].w = 0.0f;
        pvars->scale = scale;
        pvars->unk_00 = 50;
        pvars->flame_count = flame_count;
        pvars->orange_count = orange_count;
        pvars->red_count = red_count;
        pvars->smoke_count = smoke_count;
        pvars->spark_count = spark_count;
        pvars->dome = dome;
        pvars->unk_02 = 50;
        pvars->unk_08 = scale + scale;
        pvars->unk_0C = scale * 4.0f;
        pvars->screen_flash = screen_flash;
        pvars->unk_38 = w38;
        pvars->distort = distort;
        pvars->parent = parent;
        qzero(&carry);
        if (parent) moby_carry_delta(moby, parent, &moby->position, &carry);
        bounds = moby->position;
        bounds.w = scale * 3.0f;
        if (sphere_frustum_classify(&bounds, 511.0f) == 1) {
            pvars->unk_04 = 8;
            pvars->unk_10 = 0.125f;
            if (shake && vec_distance_squared(pos, &*(vu0_v4 *)&camera_transform_marcadia[current_view_index].pos) < 2304.0f) {
                camera_transform_marcadia[0].timer = 33;
                camera_transform_marcadia[0].shake = 0.075f;
                camera_transform_marcadia[0].timer_2C = 0;
            }
            if (pvars->distort) {
                f32 angle;
                vec_sub_ab(&aim, &moby->position, &*(vu0_v4 *)&camera_transform_marcadia[current_view_index].pos);
                vec_set_length(&aim, &aim, 1.0f);
                angle = fast_asin(vec3_dot(&aim, &*(vu0_v4 *)&camera_transform_marcadia[current_view_index].vector));
                if (1.5707963705062866f - angle < 0.45378559827804565f) pvars->distort = 1;
                else pvars->distort = 0;
            }
        } else {
            pvars->unk_04 = 0;
            pvars->distort = 0;
        }
        explosion_emit_particles(moby, &basis, &carry, blast_size);
    }
    return moby;
}
/* localdecomp:end func_L04_00325460 */
