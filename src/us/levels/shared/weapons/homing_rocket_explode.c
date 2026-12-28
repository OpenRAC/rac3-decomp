#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/globals_camera.h"

/* NTSC-U version of `homing_rocket_explode`: 60, 10 and 40 for 42, 8 and 33; data moved. */
/* localdecomp:start func_L12_003D3DA0 */

extern s32 current_view_index_us;
__asm__(".extern D_001D52F0, 16");
extern struct CameraTransform camera_transform_rilgar_us[];
extern const s32 homing_rocket_shake_enabled_us;
__asm__(".extern D_L12_001DEFF0, 4");
extern const s32 homing_rocket_flash_enabled_us;
__asm__(".extern D_L12_001DF008, 4");
extern void moby_play_sound_us(s32, s32, void *);
extern void particle_free_us(void *);
extern void gravity_direction_us(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern s32 sphere_frustum_classify_us(void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern void homing_rocket_blast_particles_us(void *, void *);
extern void moby_set_state(void *, s32, s32);

/* Starts the rocket's explosion: hides it, sets state 4, plays a sound, frees the trail, turns it
   to face the camera and shakes the view or flags a screen flash when the blast is on screen and
   close. Then spawns the explosion particles. */
void homing_rocket_explode_us(struct Moby *self, struct HomingRocketVars *v) {
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 g;
    vu0_v4 h;
    struct CameraTransform *p;

    self->in_view = 0;
    self->update_dist = 0xFF;
    self->mode_flags |= 1;
    moby_set_state(self, 4, -1);
    moby_play_sound_us(1, 0, self);
    if (v->unk_2C != 0) {
        particle_free_us((void *)v->unk_2C);
        v->unk_2C = 0;
    }
    p = &camera_transform_rilgar_us[current_view_index_us];
    self->position.w = 1.0f;
    vec_sub_ba(&d, p, &self->position);
    vec_set_length_us(&d, &d, 1.0f);
    gravity_direction_us(&self->position, &e, 1);
    self->matrix[0] = d;
    vec3_cross_us(&self->matrix[1], self->matrix, &e);
    vec_set_length_us(&self->matrix[1], &self->matrix[1], 1.0f);
    vec3_cross_us(&self->matrix[2], &self->matrix[1], self->matrix);
    {
        f32 z = 0.0f;
        self->matrix[2].w = z;
        self->matrix[1].w = z;
        self->matrix[0].w = z;
    }
    v->timer_24 = 60;
    g = self->position;
    g.w = 5.25f;
    if (sphere_frustum_classify_us(&g, 128.0f) == 1) {
        v->timer_34 = 10;
        if (homing_rocket_shake_enabled_us != 0) {
            if (vec_distance_squared(&self->position, &camera_transform_rilgar_us[current_view_index_us]) < 2304.0f) {
                camera_transform_rilgar_us[0].timer = 40;
                camera_transform_rilgar_us[0].shake = 0.075f;
                camera_transform_rilgar_us[0].timer_2C = 0;
            }
        }
        if (homing_rocket_flash_enabled_us != 0) {
            f32 a;
            vec_sub_ab(&h, &self->position, &camera_transform_rilgar_us[current_view_index_us]);
            vec_set_length_us(&h, &h, 1.0f);
            a = fast_asin_us(vec3_dot_us(&h, &camera_transform_rilgar_us[current_view_index_us].vector));
            v->unk_30 = 0;
            if (1.5707964f - a < DEG_TO_RAD(26.0f)) {
                v->unk_30 = 1;
            }
        }
    } else {
        v->timer_34 = 0;
        v->unk_30 = 0;
    }
    homing_rocket_blast_particles_us(self, &e);
}
/* localdecomp:end func_L12_003D3DA0 */
