#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern s32 level_custom_gravity_us;
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(Particle *);
extern void vec_copy_unless_flag(void *, void *);
extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);

/* localdecomp:start func_L01_00463AB0 */
extern u8 *hero_moby[];
extern u8 coll_hit_point_us_l01[];
__asm__(".extern D_L01_001D673C, 16");
/* Updates a type-0x19 drop or spark: moves it under gravity, shrinks it and fades its color
   toward red, or toward green when the color rates are negative. Where it meets the world it
   stops and doubles in size. */
void particle_update_drop_us(Particle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void gravity_direction_us(void *, void *, s32);
    extern void vec_scale_us(void *, void *, f32);
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern u32 colour_from_floats(f32, f32, f32, f32);
    vu0_v4 next, normal;
    CoolingDropData *data;
    f32 r, g, b;
    s32 negative;
    if (particle == 0) return;
    data = &particle->data.cooling_drop;
    r = data->red; g = data->green; b = data->blue;
    negative = 0;
    if (r < 0.0f || g < 0.0f || b < 0.0f) {
        r = -r; negative = 1; g = -g; b = -b;
    }
    vec_copy_unless_flag(&particle->position, &particle->position);
    particle->position.z -= data->velocity.w;
    data->alpha += 0.0f;
    particle->size += -100.0f;
    vec_add_ab(&next, &particle->position, &data->velocity);
    if (data->velocity.x != 0.0f || data->velocity.y != 0.0f || data->velocity.z != 0.0f) {
        if (coll_line_us(&particle->position, &next, 6, hero_moby[0], 0)) {
            *(vu0_q *)&particle->position = *(vu0_q *)coll_hit_point_us_l01;
            qzero(&data->velocity);
            particle->size = particle->size + particle->size;
        } else {
            particle->position = *(vu0_v4 *)&next;
            if (level_custom_gravity_us) {
                gravity_direction_us(&particle->position, &normal, 0);
                if (data->velocity.w != 0.0f) {
                    vec_scale_us(&normal, &normal, -data->velocity.w);
                    vec_add_ab(&data->velocity, &data->velocity, &normal);
                } else {
                    vec_scale_us(&normal, &normal, 0.00630000001f);
                    vec_add_ab(&data->velocity, &data->velocity, &normal);
                }
            } else {
                if (data->velocity.w != 0.0f) data->velocity.z = data->velocity.z + data->velocity.w;
                else data->velocity.z = data->velocity.z + -0.00630000001f;
            }
        }
    }
    if (data->alpha <= 0.0f || timer_tick_short_us(&particle->timer) || particle->size < 0.0f || next.x < 0.01f || next.y < 0.01f || next.z < 0.01f) {
        particle_free_us(particle);
        return;
    }
    if (!negative) {
        r += -0.00999999978f;
        if (r < 0.0f) r = 0.0f;
        g += -0.0300099999f;
        if (g < 0.0f) g = 0.0f;
    } else {
        g += -0.00999999978f;
        if (g < 0.0f) g = 0.0f;
        r += -0.0300099999f;
        if (r < 0.0f) r = 0.0f;
    }
    b += -0.0500000007f;
    if (b < 0.0f) b = 0.0f;
    data->alpha += 0.0f;
    if (data->alpha < 0.0f) data->alpha = 0.0f;
    particle->color = colour_from_floats(r, g, b, data->alpha);
    if (negative > 0) {
        data->red = -r; data->green = -g; data->blue = -b;
    } else {
        data->red = r; data->green = g; data->blue = b;
    }
    particle->spin--;
}
/* localdecomp:end func_L01_00463AB0 */
