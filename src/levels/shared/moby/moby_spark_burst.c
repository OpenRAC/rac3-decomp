#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_003FF028 */
#include "vu0.h"

extern f32 rand_range(f32, f32);
extern void vec_rotate_by_matrix(f32 *, f32 *, void *);
extern void moby_scaled_point_world(void *, f32 *, f32, f32, f32);
extern u32 colour_lerp(u32, u32, f32);
extern s32 level_custom_gravity;
extern void particle_spawn_three_phase(void *, void *, void *, u32, u32, s32, s32, s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns count sparks from a moby: each starts at a random point in a box in its local space
   with a random velocity from another box, then falls. The last argument picks one of four color
   sets. */
void moby_spark_burst(void *moby_ptr, void *pos_min_ptr, void *pos_max_ptr, void *vel_min_ptr, void *vel_max_ptr, s32 count, s32 colour_set_arg) {
    struct Moby *moby = moby_ptr;
    f32 *pos_min = pos_min_ptr;
    f32 *pos_max = pos_max_ptr;
    f32 *vel_min = vel_min_ptr;
    f32 *vel_max = vel_max_ptr;
    u8 colour_set = colour_set_arg;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 end_velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    s32 i;
    s32 fade_in;
    s32 hold;
    s32 fade_out;
    u32 start_colour;
    u32 end_colour;
    f32 r;
    f32 gravity = 0.002f;
    s32 texture = 0x1003C;

    for (i = 0; i < count; i++) {
        velocity[0] = rand_range(vel_min[0], vel_max[0]) * 0.020000001f;
        velocity[1] = rand_range(vel_min[1], vel_max[1]) * 0.020000001f;
        velocity[2] = rand_range(vel_min[2], vel_max[2]) * 0.020000001f;
        position[0] = rand_range(pos_min[0], pos_max[0]);
        position[1] = rand_range(pos_min[1], pos_max[1]);
        position[2] = rand_range(pos_min[2], pos_max[2]);
        vec_rotate_by_matrix(velocity, velocity, moby->matrix);
        moby_scaled_point_world(moby, position, position[0], position[1], position[2]);
        r = rand_range(0.5f, 1.5f);
        fade_in = (s32)((r * 10.0f * 5.0f + 2.0f) / 6.0f);
        hold = (s32)((r * 35.0f * 5.0f + 2.0f) / 6.0f);
        fade_out = (s32)((r * 7.0f * 5.0f + 2.0f) / 6.0f);
        velocity[3] = rand_range(0.1f, 0.4f);
        qzero(end_velocity);
        end_velocity[2] = -gravity * (f32)(fade_in + hold + fade_out);
        vec_add_ab(end_velocity, end_velocity, velocity);
        end_velocity[3] = 0.01f;
        switch (colour_set) {
        case 1:
            start_colour = colour_lerp(0x80102040, 0x801010A0, rand_range(0.0f, 1.0f));
            end_colour = colour_lerp(0x00102040, 0x001010A0, rand_range(0.0f, 1.0f));
            break;
        case 3:
            start_colour = colour_lerp(0x80201608, 0x80402510, rand_range(0.0f, 1.0f));
            end_colour = colour_lerp(0x00201608, 0x00402510, rand_range(0.0f, 1.0f));
            break;
        case 2:
            start_colour = colour_lerp(0x80104010, 0x8020A020, rand_range(0.0f, 1.0f));
            end_colour = colour_lerp(0x00104010, 0x0020A020, rand_range(0.0f, 1.0f));
            break;
        case 0:
        default:
            start_colour = colour_lerp(0x80004080, 0x80408080, rand_range(0.0f, 1.0f));
            end_colour = colour_lerp(0x00004080, 0x00408080, rand_range(0.0f, 1.0f));
            break;
        }
        if (level_custom_gravity == 0) {
            particle_spawn_three_phase(position, velocity, end_velocity, start_colour, end_colour, fade_in, hold, fade_out, texture);
        } else {
            s32 alpha1 = start_colour >> 24;
            s32 alpha2 = end_colour >> 24;
            start_colour &= 0xFFFFFF;
            particle_spawn_sprite(position, velocity, fade_in, start_colour, 0, alpha1, alpha2, 210000.0f, 0.0f, 0.002f, 0x1003C);
        }
    }
}
/* localdecomp:end func_L19_003FF028 */
