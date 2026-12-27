#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/system_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L19_0035C238 */
extern struct Hero hero_us;
extern u8 *thran_particle_texture_table_us[];
extern u8 zero_vector_thran_us[8];
extern u8 *touched_mobys_thran_us[];
__asm__(".extern D_L19_001DD928, 4");
extern s32 teleport_phase_us;
void teleport_dissolve_draw(u8 *obj);


/* Spawns two particle sprites on each sample point taken from the hero's moby. In phase 2
   (`teleport_phase`) it also damages and pushes what a ball of half the radius at pvar +0x2C
   touches and grows that radius toward 16; it then queues the draw callback. */
void teleport_dissolve_update_us(struct Moby *object, s32 *colors)
{
    extern s32 moby_shadow_shapes_build_to_us(void *, s32);
    extern void rand_direction_us(void *, f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern s32 ball_damage_us(void *, s32, void *, void *, f32);
    extern s32 moby_damage_record_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void damage_info_fill(TeleportImpactRecord *, s32, s32, f32, const vu0_v4 *);
    extern void damage_queue(void *, void *);
    extern void approach_float_us(f32 *, f32, f32);
    extern void draw_callback_add(void *, void *);
    vu0_v4 point, other, sample_point;
    TeleportImpactRecord hit;
    vu0_v4 *sample;
    struct Particle *effect;
    struct TeleportDissolveVars *vars;
    u8 **targets;
    s32 count, index, remaining, hit_count, spin, lifetime;

    count = moby_shadow_shapes_build_to_us(hero_us.body_moby, 0);
    /* Each scratchpad sample contains two vectors. Zero secondary weight selects one position. */
    if (count) {
        for (sample = (vu0_v4 *)0x70000000, index = 0; index < count; index++, sample += 2) {
            if (sample[1].w == 0.0f) {
                f32 scale;

                point = *sample;
                point.w = 1.0f;
                rand_direction_us(&other, 0.0f, sample->w);
                vec_add_ab(&point, &point, &other);
                spin = (s32)rand_range_signed_us(2.0f, 5.0f);
                scale = rand_range_us(0.7f, 1.0f) * sample->w;
                lifetime = rand_int_us(10, 15);
                particle_spawn_sprite_us(&point, zero_vector_thran_us, lifetime, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0008333333535f, 1);
                spin = -(spin * 2);
                lifetime = rand_int_us(10, 15);
                effect = particle_spawn_sprite_us(&point, zero_vector_thran_us, lifetime, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0008333333535f, 0);
                if (effect) {
                    effect->texture = thran_particle_texture_table_us[0xD4 / 4][0];
                }
            } else {
                f32 scale;

                point = *sample;
                other = sample[1];
                point.w = 1.0f;
                other.w = 1.0f;
                vec3_lerp_us(&sample_point, &point, &other, rand_range_us(0.0f, 1.0f));
                sample_point.x += rand_range_us(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.y += rand_range_us(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.z += rand_range_us(-sample->w * 0.4f, sample->w * 0.4f);
                spin = (s32)rand_range_signed_us(2.0f, 5.0f);
                scale = rand_range_us(0.7f, 1.0f) * sample->w;
                lifetime = rand_int_us(10, 15);
                particle_spawn_sprite_us(&sample_point, zero_vector_thran_us, lifetime, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0008333333535f, 1);
                spin = -(spin * 2);
                lifetime = rand_int_us(10, 15);
                effect = particle_spawn_sprite_us(&sample_point, zero_vector_thran_us, lifetime, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0008333333535f, 0);
                if (effect) {
                    effect->texture = thran_particle_texture_table_us[0xD4 / 4][0];
                }
            }
        }
    }
    vars = object->pvar;
    if (teleport_phase_us == 2) {
        hit_count = ball_damage_us(&object->position, 0, object, 0, vars->unk_2C * 0.5f);
        if (hit_count > 0) {
            for (targets = touched_mobys_thran_us, remaining = hit_count; remaining; remaining--, targets++) {
                if ((moby_damage_record_us(*targets) || (((struct TeleportDissolveTargets *)*targets)->unk_34 & 0x4000))
                    && *targets != (u8 *)&hero_us.body_moby->bsphere) {
                    vec_sub_ab(&point, *targets + 0x10, &hero_us.pickup_point);
                    vec_set_length_us(&point, &point, 2.0f);
                    damage_info_fill(&hit, (s32)object, 0x410000, 2.0f, &point);
                    hit.momentum = point;
                    hit.enabled = 1;
                    hit.momentum.w = 5627.9248f;
                    hit.type = 10;
                    hit.mode = 3;
                    hit.target_class = ((struct TeleportDissolveTargets *)*targets)->target_class;
                    hit.owner = object;
                    damage_queue(*targets, &hit);
                }
            }
        }
        approach_float_us(&vars->unk_2C, 16.0f, 0.2666666806f);
    }
    draw_callback_add(teleport_dissolve_draw, object);
}
/* localdecomp:end func_L19_0035C238 */
