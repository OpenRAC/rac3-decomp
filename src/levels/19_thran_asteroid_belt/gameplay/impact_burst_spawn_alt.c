#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L19_003C41F0 */
__asm__(".extern D_L19_001DE908, 4");
__asm__(".extern D_L19_001DE910, 4");
__asm__(".extern D_L19_001DE914, 4");
__asm__(".extern D_L19_001DE918, 4");
__asm__(".extern D_L19_001DE91C, 4");
__asm__(".extern D_L19_001DE920, 4");
__asm__(".extern D_L19_001DE924, 4");
__asm__(".extern D_L19_001DE928, 4");
extern s32 thran_impact_alt_colour;
extern s32 thran_impact_alt_glow_end_colour;
extern f32 thran_impact_alt_spark_speed_min;
extern f32 thran_impact_alt_spark_speed_max;
extern f32 thran_impact_alt_spark_rise_min;
extern f32 thran_impact_alt_spark_rise_max;
extern f32 thran_impact_alt_spark_gravity;
extern f32 thran_impact_alt_spark_size_min;
extern f32 thran_impact_alt_spark_size_max;
extern vu0_v4 camera_position;
extern vu0_v4 hero_gravity_down;
extern u8 *thran_particle_texture_table[];
extern f32 rand_range_signed(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void vec_rotate_axis(void *, f32, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern struct Particle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern struct Particle *particle_spawn_glow(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Impact effect at a point: sparks thrown within 60 degrees of the direction to the camera,
   puffs of dark smoke and two glows. The glows move the caller's point towards the camera as
   they are placed. A non-zero flag picks the lower of two ranges for one glow argument (probably
   its life). The last argument is unused. */
void impact_burst_spawn_alt(void *position, s32 smoke_count, s32 spark_count, s32 flag, struct Moby *moby) {
    vu0_v4 *point = position;
    vu0_v4 axis;
    vu0_v4 velocity;
    vu0_v4 to_camera;
    vu0_v4 spawn;
    vu0_v4 offset;
    vu0_v4 glow_pos;
    s32 spin;
    s32 k;
    s32 i, j;
    s32 one;
    s32 life;
    f32 size;
    f32 yaw;
    f32 pitch;
    struct Particle *smoke;
    SmokeData *smoke_data;
    struct Particle *glow;

    *(vu0_q *)&axis = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    vec_sub_ab(&to_camera, &camera_position, point);
    for (i = 0; i < spark_count; i++) {
        {
            spawn = *point;
            spawn.x += rand_range_signed(0.0f, 0.05f);
            spawn.y += rand_range_signed(0.0f, 0.05f);
            spawn.z += rand_range_signed(0.0f, 0.05f);
            spin = rand_below(2);
            if (spin == 0)
                spin--;
            vec_rotate_axis(&velocity, rand_range(-1.0471976f, 1.0471976f), &to_camera, &axis);
            vec_set_length(&velocity, &velocity, rand_range(thran_impact_alt_spark_speed_min, thran_impact_alt_spark_speed_max) * 0.020000001f);
            velocity.z = rand_range(thran_impact_alt_spark_rise_min, thran_impact_alt_spark_rise_max) * 0.020000001f;
            particle_spawn_sparkle((u8 *)&spawn, 0x32, rand_range(thran_impact_alt_spark_size_min, thran_impact_alt_spark_size_max), thran_impact_alt_spark_size_max,
                              thran_impact_alt_colour, 0, spin, &velocity, thran_impact_alt_spark_gravity * 1.44f, 0);
        }
    }
    for (j = 0; j < smoke_count; j++) {
        {
            vec_scale(&spawn, &hero_gravity_down, -(rand_range(0.1f, 1.5f) * 0.020000001f));
            k = (s32)rand_range_signed(1.0f, 2.0f);
            size = rand_range(0.15f, 0.35f) * 210000.0f;
            offset.x = point->x + rand_range_signed(0.0f, 0.1f);
            offset.y = point->y + rand_range_signed(0.0f, 0.1f);
            offset.z = point->z + rand_range_signed(0.0f, 0.1f);
            smoke = particle_spawn_smoke(&offset, 0.0f, 1.0f, 1.01f, size, k, &spawn, 0x7F202020, 0);
            if (smoke != 0) {
                smoke->timer = 0x4B;
                smoke_data = &smoke->data.smoke;
                smoke->blend = 0x44;
                smoke->draw_range = 0x44;
                smoke_data->drift.w = 4.0f;
                smoke_data->state = 3;
                smoke_data->alpha = 0x30;
                smoke_data->fade_frames = smoke->timer;
            }
        }
    }
    one = 1;
    for (j = 0; j < 2; j++) {
        pitch = rand_range(-0.9599311f, -1.3962634f);
        yaw = rand_angle();
        dir_from_angles(&spawn, rand_range(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
        vec_sub_ab(&offset, &camera_position, point);
        vec_set_length(&offset, &offset, 0.3f);
        vec_add_ba(point, point, &offset);
        size = rand_range(20000.0f, 75000.0f);
        glow_pos.x = point->x + rand_range_signed(0.0f, 0.02f);
        glow_pos.y = point->y + rand_range_signed(0.0f, 0.02f);
        glow_pos.z = point->z + rand_range_signed(0.01f, 0.05f);
        if (flag)
            glow = particle_spawn_glow(&glow_pos, &spawn, thran_impact_alt_colour, thran_impact_alt_glow_end_colour, size, 0.1f, rand_int(8, 0x11), 1, 1, -1, one);
        else
            glow = particle_spawn_glow(&glow_pos, &spawn, thran_impact_alt_colour, thran_impact_alt_glow_end_colour, size, 0.1f, rand_int(0x15, 0x32), 1, 1, -1, one);
        if (glow != 0)
            glow->texture = thran_particle_texture_table[0x16C / 4][1];
    }
}
/* localdecomp:end func_L19_003C41F0 */
