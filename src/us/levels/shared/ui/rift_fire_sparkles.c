#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
#include "structs/particle.h"
extern f32 rand_range_signed_us(f32, f32);


/* localdecomp:start func_L01_00372F48 */
extern s32 rift_fire_large_effects_us;
__asm__(".extern D_L01_001DDA84, 4");
extern RiftSprayTextureTable particle_type_textures_us;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern vu0_v4 hero_fire_dir_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} RiftFireSparklesData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 pos;
} RiftFireSparklesVarsView;


/* Rift Inducer firing spray: twelve pairs of still flames down a column from above the gun, then
   25 fire streaks in a fan. */
void rift_fire_sparkles_us(struct Moby *obj) {
    extern void vec_scale_us(void *, void *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern s32 rand_below_us(s32);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern struct Particle *particle_spawn_fire_streak(void *, void *);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 step;
    vu0_v4 work;
    vu0_v4 rotation;
    vu0_v4 velocity;
    vu0_v4 axis;
    vu0_v4 temp;
    f32 spread, size, angle;
    s32 i = 0, j = 0, seed;
    struct Particle *particle;
    u8 *first, *second;

    pos = ((RiftFireSparklesVarsView *)obj->pvar)->pos;
    vec_scale_us(&off, &obj->matrix[1], -0.15f);
    vec_add_ba(&pos, &pos, &off);
    vec_scale_us(&step, &obj->matrix[2], 0.3f);
    vec_add_ab(&pos, &pos, &step);
    vec_scale_us(&step, &obj->matrix[2], -0.033333335f);
    if (rift_fire_large_effects_us) {
        size = 0.4f;
        spread = 0.3f;
    } else {
        size = 0.175f;
        spread = 0.1f;
    }
    for (i = 0; i < 12; i++) {
        work.x = pos.x + rand_range_signed_us(0.0f, spread);
        work.y = pos.y + rand_range_signed_us(0.0f, spread);
        work.z = pos.z + rand_range_signed_us(0.0f, spread);
        seed = rand_below_us(255);
        first = particle_spawn_flame(&work, zero_vector_us_l01, (rand_int_us(7, 12)), 0x808080, seed,
                                  127, 127, size * 210000.0f, size * 210000.0f, 0.0f, 1);
        if (first) first[2] = particle_type_textures_us.b[1];
        second = particle_spawn_flame(&pos, zero_vector_us_l01, (rand_int_us(7, 12)), 0x203080, seed,
                                   16, 16, 472500.0f, 472500.0f, 0.0f, 1);
        if (second) second[2] = particle_type_textures_us.a[0];
        vec_add_ab(&pos, &pos, &step);
    }
    work = pos;
    *(vu0_q *)&axis = 0;
    axis.x = 0.3f;
    axis.y = -1.0f;
    axis.w = 1.0f;
    vec_rotate_axis_us(&axis, hero_fire_dir_us, hero_fire_dir_us + 1, DEG_TO_RAD(20.0f));
    velocity = axis;
    angle = 0.0f;
    for (j = 0; j < 25; j++) {
        angle = angle_add_us(angle, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us(&temp, &velocity, rand_range_us(0.100000009f, 0.300000012f));
        particle = particle_spawn_fire_streak(&work, &temp);
        if (particle) {
            RiftFireSparklesData *p = &particle->data.fire_streak.velocity;
            vec_scale_us(&temp, &velocity, 0.75f);
            vec_add_ab(&particle->position, &work, &temp);
            particle->data.fire_streak.tail = work;
            p->unk_0C = 2.0f;
            particle->position.w = 0.05f;
            particle->data.fire_streak.tail.w = 0.5f;
            particle->color = 0x507F7F7F;
            *(u32 *)&particle->size = 0x507F7FFF;
        }
        if (fabs_asm(angle) > 0.00001f) {
            quaternion_from_axis_angle_us(&rotation, hero_fire_dir_us, angle);
            quat_rotate_vec_us(&velocity, &axis, &rotation);
        }
    }
}
/* localdecomp:end func_L01_00372F48 */
