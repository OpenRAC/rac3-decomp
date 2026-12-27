#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"
#include "structs/globals_camera.h"


/* declared by functions of L12_003D4B18.c, which this file was cut from */
extern void moby_set_state(HomingRocketSpawnView *, int, int);

/* localdecomp:start func_L12_003D5A50 */
#include "vu0.h"


extern s32 current_view_index;
__asm__(".extern D_001D52F0, 16");
extern struct CameraTransform camera_transform_rilgar[];
extern const s32 homing_rocket_shake_enabled;
__asm__(".extern D_L12_001DEFB0, 4");
extern const s32 homing_rocket_flash_enabled;
__asm__(".extern D_L12_001DEFC8, 4");
extern void moby_play_sound(s32, s32, void *);
extern void particle_free(void *);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void homing_rocket_blast_particles(void *, void *);

/* Starts the rocket's explosion: hides it, sets state 4, plays a sound, frees the trail, turns
   it to face the camera and shakes the view or flags a screen flash when the blast is on screen
   and close. Then spawns the explosion particles. */
void homing_rocket_explode(struct Moby *moby, struct HomingRocketVars *pvars) {
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 sphere;
    vu0_v4 to_blast;
    struct CameraTransform *camera;

    moby->in_view = 0;
    moby->update_dist = 0xFF;
    moby->mode_flags |= 1;
    moby_set_state((HomingRocketSpawnView *)moby, 4, -1);
    moby_play_sound(1, 0, moby);
    if (pvars->unk_2C != 0) {
        particle_free((void *)pvars->unk_2C);
        pvars->unk_2C = 0;
    }
    camera = &camera_transform_rilgar[current_view_index];
    moby->position.w = 1.0f;
    vec_sub_ba(&to_camera, camera, &moby->position);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    gravity_direction(&moby->position, &up, 1);
    moby->matrix[0] = to_camera;
    vec3_cross(&moby->matrix[1], moby->matrix, &up);
    vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
    vec3_cross(&moby->matrix[2], &moby->matrix[1], moby->matrix);
    {
        f32 z = 0.0f;
        moby->matrix[2].w = z;
        moby->matrix[1].w = z;
        moby->matrix[0].w = z;
    }
    pvars->timer_24 = 42;
    sphere = moby->position;
    sphere.w = 5.25f;
    if (sphere_frustum_classify(&sphere, 128.0f) == 1) {
        pvars->timer_34 = 8;
        if (homing_rocket_shake_enabled != 0) {
            if (vec_distance_squared(&moby->position, &camera_transform_rilgar[current_view_index]) < 2304.0f) {
                camera_transform_rilgar[0].timer = 33;
                camera_transform_rilgar[0].shake = 0.075f;
                camera_transform_rilgar[0].timer_2C = 0;
            }
        }
        if (homing_rocket_flash_enabled != 0) {
            f32 a;
            vec_sub_ab(&to_blast, &moby->position, &camera_transform_rilgar[current_view_index]);
            vec_set_length(&to_blast, &to_blast, 1.0f);
            a = fast_asin(vec3_dot(&to_blast, &camera_transform_rilgar[current_view_index].vector));
            pvars->unk_30 = 0;
            if (1.5707964f - a < 0.45378560f) {
                pvars->unk_30 = 1;
            }
        }
    } else {
        pvars->timer_34 = 0;
        pvars->unk_30 = 0;
    }
    homing_rocket_blast_particles(moby, &up);
}
/* localdecomp:end func_L12_003D5A50 */
