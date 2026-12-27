#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/globals_camera.h"
/* localdecomp:start func_L01_003303B8 */
#include "vu0.h"
extern s32 camera_active_index;
extern struct CameraTransform camera_transform[];
extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void moby_carry_delta(u8 *, s32, u8 *, void *);
extern s32 sphere_in_view(void *, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void explosion_burst_spawn(u8 *, void *, void *, f32);

/* Spawns an explosion moby (class 0x13A1) at a point and its first burst of effects. The
   arguments give particle counts, colors, damage and which extras to show; nearby in view it can
   also shake the camera. Returns the moby, or 0 if none was free. */
void *explosion_spawn(vu0_q *pos, s32 shake, s32 spark_count, s32 spark_count2, s32 spark_count3, s32 smoke_count, s16 glare_count, s16 debris_count,
                        f32 scale, f32 light_size, f32 damage, f32 damage_radius,
                        s16 ring, s16 dome, s16 screen_flash, s16 beam, s16 ground_burst, s16 spark_ring, s32 damage_flags, s32 platform,
                        s32 flame_color, s32 flame_color2, s32 spark_color, s32 spark_color2, s32 spark_color3, s32 spark_color4,
                        s32 smoke_color, s32 dome_color, s32 burst_color, s16 burst_variant)
{
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 drift;
    vu0_v4 sphere;
    vu0_v4 diff;
    struct Moby *moby = (struct Moby *)moby_spawn(0x13A1, 0x80);
    ExplosionPvars *vars;
    f32 view_angle;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->state = 0;
        moby->draw_dist = 0xFF;
        vars = moby->pvar;
        *(vu0_q *)&moby->position = *pos;
        moby->position.w = 1.0f;
        vec_sub_ba(&to_camera, &*(vu0_v4 *)&camera_transform[camera_active_index].pos, &moby->position);
        vec_set_length(&to_camera, &to_camera, 1.0f);
        gravity_direction(&moby->position, &up, 1);
        moby->matrix[0] = to_camera;
        vec3_cross(&moby->matrix[1], &moby->matrix[0], &up);
        vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
        vec3_cross(&moby->matrix[2], &moby->matrix[1], &moby->matrix[0]);
        moby->matrix[0].w = moby->matrix[1].w = moby->matrix[2].w = 0.0f;
        vars->unk_20 = spark_count;
        vars->unk_24 = spark_count2;
        vars->unk_28 = spark_count3;
        vars->smoke_count = smoke_count;
        vars->glare_count = glare_count;
        vars->dome = dome;
        vars->scale = scale;
        vars->debris_count = debris_count;
        vars->unk_12 = vars->unk_10 = 50;
        vars->unk_00 = scale * 2.0f;
        vars->unk_04 = scale * 4.0f;
        vars->unk_38 = platform;
        vars->unk_1A = screen_flash;
        vars->unk_1E = beam;
        vars->unk_18 = ring;
        vars->ground_burst = ground_burst;
        vars->spark_ring = spark_ring;
        vars->unk_3E = 7;
        vars->flame_color = flame_color;
        vars->flame_color2 = flame_color2;
        vars->unk_48 = spark_color;
        vars->unk_4C = spark_color2;
        vars->unk_50 = spark_color3;
        vars->unk_54 = spark_color4;
        vars->smoke_color = smoke_color;
        vars->dome_color = dome_color;
        vars->burst_color = burst_color;
        vars->damage = damage;
        vars->damage_radius = damage_radius;
        vars->damage_flags = damage_flags;
        vars->burst_variant = burst_variant;
        qzero(&drift);
        if (platform != 0) {
            moby_carry_delta((u8 *)moby, platform, (u8 *)&moby->position, &drift);
        }
        sphere = moby->position;
        sphere.w = scale * 3.0f;
        if (sphere_in_view(&sphere, 0, 128.0f) == 1) {
            vars->unk_14 = 8;
            vars->unk_08 = 0.125f;
            if (shake != 0 && vec_distance_squared(pos, &camera_transform[camera_active_index]) < 2304.0f) {
                camera_transform[0].timer = 0x21;
                camera_transform[0].shake = 0.075f;
                camera_transform[0].timer_2C = 0;
            }
            if (vars->unk_18 != 0) {
                vec_sub_ab(&diff, &moby->position, &*(vu0_v4 *)&camera_transform[camera_active_index].pos);
                vec_set_length(&diff, &diff, 1.0f);
                /* The ring is kept only when the explosion is within 26 degrees of where the
                   camera looks. */
                view_angle = 1.5707964f - fast_asin(vec3_dot(&diff, &*(vu0_v4 *)&camera_transform[camera_active_index].vector));
                vars->unk_18 = 0;
                if (view_angle < 0.45378560f) {
                    vars->unk_18 = 1;
                }
            }
        } else {
            vars->unk_14 = 0;
            vars->unk_18 = 0;
        }
        explosion_burst_spawn((u8 *)moby, &up, &drift, light_size);
    }
    return moby;
}
/* localdecomp:end func_L01_003303B8 */
