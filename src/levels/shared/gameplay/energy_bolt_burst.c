#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L04_00354AE8 */
extern vu0_v4 camera_position;
extern u8 zero_vector;
__asm__(".extern D_L04_001D66B0, 64");
extern u8 *particle_type_textures[];
extern u8 *glow_textures_marcadia[];
extern u8 *burst_textures[];
extern u8 *sprite_textures_marcadia[];

extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_glare(void *, void *, s32, f32);
extern struct Particle *particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);

/* Spawns the burst where an energy bolt ends: sprite particles thrown towards the camera, a few
   glares and five colored particle bursts. color_a to color_e are particle colors and size is
   the burst size. */
void energy_bolt_burst(void *position, s32 color_a, s32 color_b, s32 color_c, f32 size, s32 color_d, s32 color_e) {
    u8 *pos = position;
    vu0_v4 to_camera;
    vu0_v4 velocity;
    f32 camera_yaw;
    f32 sa;
    f32 sb;
    f32 raw;
    f32 th;
    s32 life;
    s32 n;
    s32 m;
    s32 i1;
    s32 i2;
    struct Particle *p;
    struct Particle *q;

    vec_sub_ab(&to_camera, &camera_position, pos);
    camera_yaw = fast_atan2(to_camera.x, to_camera.y);
    for (n = 5; n >= 0; n--) {
        life = (s32)rand_range_signed(2.0f, 5.0f);
        sa = rand_range(0.6f, 1.0f) * 0.3f;
        raw = rand_range(9.0f, 12.0f) * 0.3f;
        th = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
        sb = raw * 0.020000001f;
        velocity.x = fast_cos(th) * sb;
        velocity.y = fast_sin(th) * sb;
        velocity.z = 0.0f;
        raw = rand_range(0.0f, 12.0f) * 0.3f;
        velocity.z = raw * 0.020000001f;
        i1 = rand_int(30, 50);
        particle_spawn_sprite(pos, &velocity, (i1 * 5 + 2) / 6, color_b, life, 0x7F, 0x7F, sa * 210000.0f, 630.0f, 0.00584f, 1);
        life = -(life << 1);
        i2 = rand_int(30, 50);
        sa = sa * 6.0f;
        q = particle_spawn_sprite(pos, &velocity, (i2 * 5 + 2) / 6, color_b, life, 0x30, 0x30, sa * 210000.0f, 1260.0f, 0.00584f, 0);
        if (q != 0) {
            q->texture = *particle_type_textures[0xD4 / 4];
        }
    }
    vec_sub_ba(&velocity, &camera_position, pos);
    vec_set_length(&velocity, &velocity, rand_range(0.05f, 0.1f));
    for (m = 0; m < 6; m++) {
        velocity.x += rand_range(-0.03f, 0.03f);
        velocity.y += rand_range(-0.03f, 0.03f);
        velocity.z += rand_range(0.0f, 0.03f);
        particle_spawn_glare(pos, &velocity, (rand_int(25, 40) * 5 + 2) / 6, 0.00584f);
    }
    particle_spawn_burst(pos, 0x21, 0.1f, 0.85f, color_c, 2, 4, &zero_vector, 0, 1, 6, 1);
    p = particle_spawn_burst(pos, 0x19, 0.4f, 1.75f, color_d, 2, 0, &zero_vector, 0, 0, 6, 1);
    if (p != 0) {
        p->texture = sprite_textures_marcadia[0][2];
    }
    particle_spawn_burst(pos, 0x21, 0.15f, 1.35f, color_e, 0, 2, &zero_vector, 0, 4, 6, 1);
    p = particle_spawn_burst(pos, 0x16, 0.5f, size, color_a, 2, 0, &zero_vector, 3, 0, 6, 1);
    if (p != 0) {
        p->texture = glow_textures_marcadia[0][2];
    }
    p = particle_spawn_burst(pos, 0x16, 0.3f, size - 0.5f, color_a, 1, -2, &zero_vector, 3, 4, 6, 1);
    if (p != 0) {
        p->texture = burst_textures[0][4];
    }
}
/* localdecomp:end func_L04_00354AE8 */
