#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/rift_flight_trail.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L01_003773C0 */
#include "vu0.h"
__asm__(".extern D_L01_001DDAA0, 4");
__asm__(".extern D_L01_001DDAA4, 4");
__asm__(".extern D_L01_001DDAB0, 4");
extern vu0_v4 hero_gravity_down;
__asm__(".extern D_L01_001DDA70, 4");
extern vu0_v4 rift_trail_spark_offsets[] __attribute__((section(".sdata")));
extern f32 rift_trail_spark_radius;
extern f32 rift_trail_spark_speed;
extern f32 rift_trail_spin_rate_x;
extern f32 rift_trail_spin_rate_y;
extern f32 rift_trail_spin_rate_z;
extern f32 rift_trail_spin_angles[] __attribute__((section(".sdata")));
extern u8 *particle_type_textures[];
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 angle_add(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern s32 random_next(void);
extern void vec_jitter(void *, f32);
extern struct RiftFlightTrailRecord *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct RiftFlightTrailRecord *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern struct RiftFlightTrailRecord *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Leaves the rift's trail while it flies: embers every 0.1 units between its old and new
   positions, an occasional fire puff in its first 50 frames, and three particles around it from
   points that rotate over time. */
void rift_flight_trail(struct Moby *rift, vu0_v4 *new_position, vu0_v4 *old_position) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 spark_velocity;
    vu0_v4 spin_matrix[3];
    vu0_v4 spark_position;
    struct RiftVars *pvars;
    f32 travelled;
    s32 steps;
    s32 i;
    s32 spark = 0;

    from = *new_position;
    pvars = rift->pvar;
    to = *old_position;
    travelled = vec_length(pvars);
    pos = to;
    vec_sub_ab(&step, &from, &to);
    steps = travelled / 0.1f;
    vec_set_length(&step, &step, travelled / (f32)steps);
    for (i = 0; i < steps; i++) {
        s32 spin = (s32)rand_range_signed(1.0f, 3.0f);
        s32 life;
        s32 alpha;
        s32 rgb;
        struct RiftFlightTrailRecord *p;
        f32 drift_speed = rand_range(0.1f, 0.2f);
        vec_scale(&vel, &hero_gravity_down, -(drift_speed * 0.020000001f));
        life = rand_int(3, 6);
        if (random_next() & 2) {
            alpha = 0x60;
            rgb = 0xFF7F40;
        } else {
            alpha = 0x7F;
            rgb = 0xFF4040;
        }
        p = particle_spawn_ember(&pos, &vel, (life * 5 + 2) / 6, alpha, rgb, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (p != 0) {
            p->unk_02 = *particle_type_textures[0x5C / 4];
            p->unk_03 = (alpha == 0x40) ? 0x48 : 0x44;
        }
    }
    if (pvars->timer < 0x32 && rand_below(2)) {
        s32 puff_colour;
        struct RiftFlightTrailRecord *p;
        vec_scale(&spark_velocity, pvars, -0.040000003f);
        puff_colour = 0x7F80DFFF;
        vec_jitter(&spark_velocity, 0.120000005f);
        spark_velocity.z += 0.060000002f;
        if (rand_below(2)) {
            puff_colour = 0x7F407FFF;
        }
        p = particle_spawn_fire_puff(&rift->position, &spark_velocity, puff_colour, 0xFF, rand_int(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            p->unk_2C = 0.0024f;
            p->unk_02 = *particle_type_textures[0xD4 / 4];
        }
    }
    rift_trail_spin_angles[0] = angle_add(rift_trail_spin_angles[0], rift_trail_spin_rate_x * 0.017453292f * 0.020000001f);
    rift_trail_spin_angles[1] = angle_add(rift_trail_spin_angles[1], rift_trail_spin_rate_y * 0.017453292f * 0.020000001f);
    rift_trail_spin_angles[2] = angle_add(rift_trail_spin_angles[2], rift_trail_spin_rate_z * 0.017453292f * 0.020000001f);
    mat3_from_euler_vu0(spin_matrix, rift_trail_spin_angles);
    for (spark = 0; spark < 3; spark++) {
        struct RiftFlightTrailRecord *p;
        vec_rotate_by_matrix(&spark_position, &rift_trail_spark_offsets[spark], spin_matrix);
        if (pvars->timer >= 6) {
            vec_set_length(&spark_position, &spark_position, rift_trail_spark_radius);
        } else {
            vec_set_length(&spark_position, &spark_position, 0.0f);
        }
        vec_add_ab(&spark_position, &spark_position, &rift->position);
        vec_sub_ab(&spark_velocity, &spark_position, &rift->position);
        vec_set_length(&spark_velocity, &spark_velocity, rift_trail_spark_speed * 0.020000001f);
        p = particle_spawn_sprite(&spark_position, &spark_velocity, 0xC, 0x801020, (s32)rand_range_signed(2.0f, 5.0f), 0x6F,
                              0, 63000.004f, rand_range(0.119999997f, 0.180000007f) * 210000.0f, 0.0f, 6);
        if (p != 0) {
            p->unk_03 = rand_below(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_003773C0 */
