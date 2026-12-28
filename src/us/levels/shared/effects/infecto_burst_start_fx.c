#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/particle.h"
extern s32 level_custom_gravity_us;
extern u8 *particle_type_textures_us[];
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/effects_types.h"
extern f32 rand_range_us(f32 low, f32 high);


/* localdecomp:start func_L01_0038F6F0 */
extern struct CameraTransform camera_transform_us;
__asm__(".extern D_L01_001D673C, 16");
/* Starts the Infecto burst's effects: five projectiles thrown out around the up axis, a larger
   one toward the camera, a camera shake that weakens with distance, two sprays of particles and
   some gas clouds. */
void infecto_burst_start_fx_us(struct Moby *obj, f32 *dir1, f32 *dir2) {
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern f32 vec_length_us(void *);
    extern f32 vec3_dot_us(void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_angle_us(void);
    extern s32 rand_below_us(s32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void *clamp_vector_length(void *, void *, f32);
    extern void *moby_1e05_piece_spawn_us(void *, void *, s32);
    extern u8 *infecto_small_blob_spawn_us(void *, void *, void *);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern s32 hero_ground_carry_check(void);
    InfectoBurstStartFxView d, e, c, b, ppos, pvel;
    struct InfectoBurstVars *vars = obj->pvar;
    f32 two = 2.0f;
    f32 dist, yaw;
    s32 m, i, j, k;
    vec_scale_us(dir1, dir1, two);
    vec_sub_ab(&d, &camera_transform_us, &obj->position);
    dist = vec_length_us(&d);
    obj->state = 0;
    /* five random shots, each flattened against dir2 (remove its component, add a random
     * multiple of it) and sent out from the object */
    for (k = 0; k < 5; k++) {
        f32 dot, k, sc;
        *(vu0_q *)&b = 0;
        b.f[0] = rand_range_us(-1.0f, 1.0f);
        b.f[1] = rand_range_us(-1.0f, 1.0f);
        c = b;
        dot = vec3_dot_us(&c, dir2);
        vec_set_length_us(&e, dir2, dot);
        vec_sub_ab(&c, &c, &e);
        k = rand_range_us(1.0f, 2.0f);
        vec_set_length_us(&e, dir2, k);
        vec_add_ab(&c, &c, &e);
        sc = two * rand_range_us(3.5f, 5.0f);
        vec_set_length_us(&c, &c, sc * NTSC_FRAME_TIME);
        vec_add_ab(&c, &c, dir1);
        b = *(InfectoBurstStartFxView *)&obj->position;
        b.f[2] = b.f[2] + 0.5f;
        moby_1e05_piece_spawn_us(&b, &c, 0);
    }
    /* one big shot toward `camera_transform_us` */
    *(vu0_q *)&b = 0;
    b.f[0] = rand_range_us(-1.0f, 1.0f);
    b.f[1] = rand_range_us(-1.0f, 1.0f);
    b.f[2] = rand_range_us(-1.0f, 1.0f);
    d.f[2] = d.f[2] + dist * 0.5f;
    c = b;
    vec_set_length_us(&c, &c, (dist / 5.0f) * NTSC_FRAME_TIME);
    vec_set_length_us(&d, &d, (dist + dist) * NTSC_FRAME_TIME);
    vec_add_ab(&c, &c, &d);
    clamp_vector_length(&c, &c, 0.166666672f);
    b = *(InfectoBurstStartFxView *)&obj->position;
    b.f[2] = b.f[2] + 0.5f;
    infecto_small_blob_spawn_us(obj, &b, &c);
    vars->unk_00 = 0;
    obj->class_byte = 0;
    camera_transform_us.shake = dist < 20.0f ? 0.4f - dist * 0.017500000074505806f : 0.050000011920928955f;
    camera_transform_us.timer_2C = 0;
    camera_transform_us.timer = 25;
    yaw = fast_atan2_us(camera_transform_us.pos - obj->position.x, camera_transform_us.y - obj->position.y);
    /* two sprays of 20 particles around the yaw (second with the third asset byte) */
    for (m = 0; m < 20; m++) {
        struct Particle *p;
        s32 kind = (s32)rand_range_signed_us(2.0f, 5.0f);
        f32 size, speed, ang, h, vz;
#ifdef VERSION_KR
        f32 way_x, way_y;
#endif
        ppos.f[0] = obj->position.x + rand_range_signed_us(0.0f, 0.1f);
        ppos.f[1] = obj->position.y + rand_range_signed_us(0.0f, 0.1f);
        ppos.f[2] = obj->position.z + rand_range_signed_us(0.0f, 0.1f);
        size = rand_range_us(0.7f, 1.4f);
        speed = rand_range_us(7.0f, 10.0f);
        ang = angle_add_us(yaw, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
#ifdef VERSION_KR
        way_x = fast_cos_us(ang) * NTSC_FRAME_TIME;
        pvel.f[0] = way_x * speed;
        way_y = fast_sin_us(ang) * NTSC_FRAME_TIME;
        pvel.f[1] = way_y * speed;
#else
        speed = speed * NTSC_FRAME_TIME;
        pvel.f[0] = fast_cos_us(ang) * speed;
        pvel.f[1] = fast_sin_us(ang) * speed;
#endif
        pvel.f[2] = 0.0f;
        h = rand_range_us(0.0f, 12.0f);
        vz = h * NTSC_FRAME_TIME;
        pvel.f[2] = vz;
        p = particle_spawn_sprite_us(&ppos, &pvel, (rand_int_us(30, 50)), 0x6C182, kind, 0x30, 0x30, size * 210000.0f,
                (size * 0.1f) * 210000.0f, 0.00444444455f, 0);
        if (p != 0) p->texture = *particle_type_textures_us[0x1A4 / 4];
    }
    for (j = 0; j < 20; j++) {
        struct Particle *p;
        s32 kind = (s32)rand_range_signed_us(2.0f, 5.0f);
        f32 size, speed, ang, h, vz;
#ifdef VERSION_KR
        f32 way_x, way_y;
#endif
        ppos.f[0] = obj->position.x + rand_range_signed_us(0.0f, 0.1f);
        ppos.f[1] = obj->position.y + rand_range_signed_us(0.0f, 0.1f);
        ppos.f[2] = obj->position.z + rand_range_signed_us(0.0f, 0.1f);
        size = rand_range_us(0.7f, 1.4f);
        speed = rand_range_us(7.0f, 10.0f);
        ang = angle_add_us(yaw, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
#ifdef VERSION_KR
        way_x = fast_cos_us(ang) * NTSC_FRAME_TIME;
        pvel.f[0] = way_x * speed;
        way_y = fast_sin_us(ang) * NTSC_FRAME_TIME;
        pvel.f[1] = way_y * speed;
#else
        speed = speed * NTSC_FRAME_TIME;
        pvel.f[0] = fast_cos_us(ang) * speed;
        pvel.f[1] = fast_sin_us(ang) * speed;
#endif
        pvel.f[2] = 0.0f;
        h = rand_range_us(0.0f, 12.0f);
        vz = h * NTSC_FRAME_TIME;
        pvel.f[2] = vz;
        p = particle_spawn_sprite_us(&ppos, &pvel, (rand_int_us(30, 50)), 0x6C182, kind, 0x30, 0x30, size * 210000.0f,
                (size * 0.05f) * 210000.0f, 0.00444444455f, 0);
        if (p != 0) p->texture = *particle_type_textures_us[0x88 / 4];
    }
    if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0) {
        for (i = 0; i < 5; i++) {
            struct Particle *p;
            f32 angle = rand_angle_us();
            f32 radius = rand_range_us(0.5f, 2.75f);
            f32 size = rand_range_us(0.0f, 1.5f);
            f32 life = rand_range_us(3.0f, 5.0f);
            s32 alpha = rand_int_us(100, 160);
            ppos.f[0] = fast_cos_us(angle) * radius;
            ppos.f[1] = fast_sin_us(angle) * radius;
            ppos.f[2] = 0.0f;
            vec_add_ab(&ppos, &ppos, &obj->position);
            p = particle_spawn_gas_cloud(&ppos, 0x5005D152, 0x5D152, size, life, alpha);
            if (p != 0) p->blend = rand_below_us(3) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_0038F6F0 */
