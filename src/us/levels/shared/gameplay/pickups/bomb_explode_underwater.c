#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/gameplay_types.h"
extern f32 rand_range_us(f32, f32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L01_002FAAC8 */
extern const BoltCoinUpdateView bomb_explosion_light_template_us;
extern struct CameraTransform camera_transform_us;
extern u8 *particle_type_textures_us[];
/* The underwater explosion of a bomb: throws debris and 150 bubbles, adds spray and splash puffs
   when the water surface is apparently close above, spawns a light and removes the bomb. Probably
   also shakes the camera. */
void bomb_explode_underwater_us(struct Moby *self, vu0_v4 *dir, vu0_v4 *axis) {
    extern f32 rand_range_us(f32, f32);
    extern void moby_remove_us(void *);
    extern f32 surface_height_at_us(u8 *position, f32 *out);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void particle_spawn_bubble_us(u8 *position, f32 *velocity, f32 size, f32 f13, s32 colour);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 rand_int_us(s32, s32);
    extern f32 vec3_dot_us(void *, void *);
    extern void class_sound_play(s32, s32, struct Moby *, s32);
    extern f32 raycast_down_height_us(void *, s32, f32, s32);
    extern f32 ground_height_under(void *);
    extern f32 rand_angle_us(void);
    extern void particle_spawn_bursting_ember(vu0_v4 *, vu0_v4 *, s32, f32, f32, s32, s32, s32, f32);
    extern s32 colour_lerp_forward(s32, s32, f32);
    extern void particle_spawn_fire_puff_us(vu0_v4 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, s32);
    extern void light_moby_spawn(void *, u8 *, s32, s32);
    extern u8 *debris_piece_spawn_us(vu0_q *, vu0_q *, s32, s32, s32, s32);
    BoltCoinUpdateView params;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    struct BombExplodeVars *vars = self->pvar;
    f32 scale;
    f32 dist;
    f32 ground;
    f32 r;
    f32 floor;
    f32 size;
    f32 mag;
    f32 ang;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 colA;
    s32 colB;
    struct CameraTransform *light;
    s32 r8;
    s32 g8;
    s32 b8;

    params = bomb_explosion_light_template_us;
    scale = 2.0f;
    vec_scale_us((f32 *)dir, (f32 *)dir, scale);
    vec_sub_ba(&v60, &camera_transform_us, &self->position);
    dist = vec_length_us(&v60);
    for (i = 0; i < 10; i++) {
        *(vu0_q *)&v90 = 0;
        v90.x = rand_range_us(-1.0f, 1.0f);
        v90.y = rand_range_us(-1.0f, 1.0f);
        v80 = v90;
        vec_set_length_us(&v70, axis, vec3_dot_us(&v80, axis));
        vec_sub_ab(&v80, &v80, &v70);
        vec_set_length_us(&v70, axis, rand_range_us(0.0f, 1.0f));
        vec_add_ab(&v80, &v80, &v70);
        vec_set_length_us(&v80, &v80, scale * rand_range_us(3.5f, 6.5f) * 0.0166666675f);
        vec_add_ab(&v80, &v80, dir);
        debris_piece_spawn_us(&self->position, (vu0_q *)&v80, rand_int_us(60, 120), 0, 1, 0);
    }
    self->position.z += 1.0f;
    ground = surface_height_at_us(&self->position, (f32 *)&v80);
    self->position.z -= 1.0f;
    for (j = 0; j < 150; j++) {
        *(vu0_q *)&vA0 = 0;
        vA0.x = rand_range_us(-1.0f, 1.0f);
        vA0.y = rand_range_us(-1.0f, 1.0f);
        vA0.z = rand_range_us(-0.5f, 2.0f);
        v90 = vA0;
        vec_set_length_us(&v90, &v90, scale * rand_range_us(0.0666666701f, 0.13333334f));
        particle_spawn_bubble_us(&self->position, (f32 *)&v90, rand_range_us(0.05f, 0.1f) * 210000.0f, ground, 0x88A0A0A0);
    }
    vars->unk_00 = 0;
    self->class_byte = 0;
    class_sound_play(0x16, 0, self, 0);
    v90 = self->position;
    v90.z += 3.5f;
    ground = raycast_down_height_us(&v90, 0, 0.5f, 0);
    floor = ground_height_under(&v90);
    r8 = 0x60;
    g8 = 0x60;
    b8 = 0x7F;
    if (ground != floor && ground - floor < 1.2f) {
        for (k = 0; k < 100; k++) {
            *(vu0_q *)&vB0 = 0;
            vB0.x = rand_range_us(-0.0125000011f, 0.0125000011f);
            vB0.y = rand_range_us(-0.0125000011f, 0.0125000011f);
            vB0.z = rand_range_us(0.0666666701f, 0.233333349f);
            vA0 = vB0;
            mag = rand_range_us(0.0f, 0.35f);
            ang = rand_angle_us();
            vB0.x = fast_cos_us(ang) * mag;
            vB0.y = fast_sin_us(ang) * mag;
            vB0.z = 0.0f;
            vec_add_ba(&vB0, &vB0, &self->position);
            vB0.z = ground + 0.5f;
            vA0.z -= mag * 0.0166666675f * 8.0f;
            particle_spawn_bursting_ember(&vB0, &vA0, 0, rand_range_us(0.25f, 1.0f), ground, (0x16 << 24) | (b8 << 16) | (g8 << 8) | r8, (b8 << 16) | (g8 << 8) | r8, 1, 0.00555555569f);
        }
        for (m = 0; m < 20; m++) {
            colA = colour_lerp_forward(0x7F000000, 0x7F000000 | (b8 << 16) | (g8 << 8) | r8, rand_range_us(0.25f, 1.0f));
            colB = colour_lerp_forward(0, ((b8 / 2) << 16) | ((g8 / 2) << 8) | (r8 / 2), rand_range_us(0.5f, 1.0f));
            vB0.x = rand_range_us(-3.0f, 3.0f);
            vB0.y = rand_range_us(-3.0f, 3.0f);
            vB0.z = rand_range_us(0.0666666701f, 0.233333349f);
            vec_set_length_us(&vB0, &vB0, rand_range_us(1.5f, 3.0f) * 0.0166666675f);
            r = rand_range_us(3.0f, 6.0f);
            vA0 = self->position;
            vB0.z = r * 0.0166666675f;
            vA0.z = ground;
            size = rand_range_us(31500.002f, 52500.0f);
            particle_spawn_fire_puff_us(&vA0, &vB0, colA, colB, size, rand_int_us(0x5a, 0x96), 1, *particle_type_textures_us[11], -1, 0);
        }
    }
    light = &camera_transform_us;
    if (dist < 20.0f) {
        light->shake = 0.4f - dist * 0.0175f;
    } else {
        light->shake = 0.050000012f;
    }
    camera_transform_us.timer = 0x19;
    camera_transform_us.timer_2C = 0;
    light_moby_spawn(&params, &self->position, 0, 0);
    moby_remove_us(self);
}
/* localdecomp:end func_L01_002FAAC8 */
