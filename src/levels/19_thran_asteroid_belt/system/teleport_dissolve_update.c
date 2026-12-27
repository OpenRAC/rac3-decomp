#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/system_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L19_0035D238 */
extern struct Hero hero;

/*
 * Adds delta to the byte (probably opacity) of the hero's moby and of up to 21 other mobys
 * referenced from the hero block, in seven groups of three.
 */
void teleport_hero_fade_add(s32 delta) {
    s32 i;

    hero.body_moby->opacity += delta;
    for (i = 0; i < 0x230; i += 0x50) {
        struct Moby **slots = (struct Moby **)((u8 *)&hero + i);

        if (slots[0x480])
            slots[0x480]->opacity += delta;
        if (slots[0x481])
            slots[0x481]->opacity += delta;
        if (slots[0x482])
            slots[0x482]->opacity += delta;
    }
}
/* localdecomp:end func_L19_0035D238 */

/* localdecomp:start func_L19_0035D2B8 */
extern u8 *thran_particle_texture_table[];
extern u8 zero_vector[8];
extern u8 *touched_mobys_thran[];
__asm__(".extern D_L19_001DD8E8, 4");
extern s32 teleport_phase;
void teleport_dissolve_draw(struct Moby *obj);


/* Spawns two particle sprites on each sample point taken from the hero's moby. In phase 2
   (`teleport_phase`) it also damages and pushes what a ball of half the radius at pvar +0x2C
   touches and grows that radius toward 16; it then queues the draw callback. */
void teleport_dissolve_update(struct Moby *object, s32 *colors)
{
    extern s32 moby_shadow_shapes_build_to(void *, s32);
    extern void rand_direction(void *, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 ball_damage(void *, s32, void *, void *, f32);
    extern s32 moby_damage_record(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void damage_info_fill(TeleportImpactRecord *, s32, s32, f32, const vu0_v4 *);
    extern void damage_queue(void *, void *);
    extern void approach_float(f32 *, f32, f32);
    extern void draw_callback_add(void *, void *);
    vu0_v4 point, other, sample_point;
    TeleportImpactRecord hit;
    vu0_v4 *sample;
    struct Particle *effect;
    struct TeleportDissolveVars *vars;
    u8 **targets;
    s32 count, index, remaining, hit_count, spin, lifetime;

    count = moby_shadow_shapes_build_to(hero.body_moby, 0);
    /* Each scratchpad sample contains two vectors. Zero secondary weight selects one position. */
    if (count) {
        for (sample = (vu0_v4 *)0x70000000, index = 0; index < count; index++, sample += 2) {
            if (sample[1].w == 0.0f) {
                f32 scale;

                point = *sample;
                point.w = 1.0f;
                rand_direction(&other, 0.0f, sample->w);
                vec_add_ab(&point, &point, &other);
                spin = (s32)rand_range_signed(2.0f, 5.0f);
                scale = rand_range(0.7f, 1.0f) * sample->w;
                lifetime = rand_int(10, 15);
                particle_spawn_sprite(&point, zero_vector, (lifetime * 5 + 2) / 6, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0012f, 1);
                spin = -(spin * 2);
                lifetime = rand_int(10, 15);
                effect = particle_spawn_sprite(&point, zero_vector, (lifetime * 5 + 2) / 6, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0012f, 0);
                if (effect) {
                    effect->texture = thran_particle_texture_table[0xD4 / 4][0];
                }
            } else {
                f32 scale;

                point = *sample;
                other = sample[1];
                point.w = 1.0f;
                other.w = 1.0f;
                vec3_lerp(&sample_point, &point, &other, rand_range(0.0f, 1.0f));
                sample_point.x += rand_range(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.y += rand_range(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.z += rand_range(-sample->w * 0.4f, sample->w * 0.4f);
                spin = (s32)rand_range_signed(2.0f, 5.0f);
                scale = rand_range(0.7f, 1.0f) * sample->w;
                lifetime = rand_int(10, 15);
                particle_spawn_sprite(&sample_point, zero_vector, (lifetime * 5 + 2) / 6, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0012f, 1);
                spin = -(spin * 2);
                lifetime = rand_int(10, 15);
                effect = particle_spawn_sprite(&sample_point, zero_vector, (lifetime * 5 + 2) / 6, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0012f, 0);
                if (effect) {
                    effect->texture = thran_particle_texture_table[0xD4 / 4][0];
                }
            }
        }
    }
    vars = object->pvar;
    if (teleport_phase == 2) {
        hit_count = ball_damage(&object->position, 0, object, 0, vars->unk_2C * 0.5f);
        if (hit_count > 0) {
            for (targets = touched_mobys_thran, remaining = hit_count; remaining; remaining--, targets++) {
                if ((moby_damage_record(*targets) || (((struct TeleportDissolveTargets *)*targets)->unk_34 & 0x4000))
                    && *targets != (u8 *)&hero.body_moby->bsphere) {
                    vec_sub_ab(&point, *targets + 0x10, &hero.pickup_point);
                    vec_set_length(&point, &point, 2.0f);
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
        approach_float(&vars->unk_2C, 16.0f, 0.32000002f);
    }
    draw_callback_add(teleport_dissolve_draw, object);
}
/* localdecomp:end func_L19_0035D2B8 */

/* localdecomp:start func_L19_0035D7D0 */
typedef struct {
    vu0_v4 m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 uv[8];
    long unk_70, tex0, unk_80, unk_88;
} TeleportQuad;
__asm__(".extern D_L19_001DD8E8, 4");
__asm__(".extern D_L19_001DD8EC, 4");
extern s32 teleport_phase_timer;
extern s32 frame_counter;
extern void gravity_up(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern long fx_tex0(s32);
extern void matrix_from_angles(void *, void *);
extern void fx_quad_draw(TeleportQuad *, vu0_v4 *, s32);
extern void mat4_identity(void *);

/* Draw callback: a scrolling beam from the hero's position 2 units upward and, in phase 2, three
   quads of the pvar half-size around the hero, two of them turning in opposite directions. */
void teleport_dissolve_draw(struct Moby *obj) {
    vu0_v4 beam_end;
    vu0_v4 u;
    TeleportQuad quad;
    vu0_v4 matrix[4];
    struct TeleportDissolveVars *pvars = obj->pvar;
    u8 *hero_pos;
    s32 color;

    if (pvars == 0)
        return;
    pvars->scroll = pvars->scroll - 0.025f;
    if (pvars->scroll <= -8.0f)
        pvars->scroll = pvars->scroll + 8.0f;
    hero_pos = (u8 *)&(*(struct Hero *)&hero) + 0x80;
    gravity_up(hero_pos, &beam_end);
    vec_scale(&beam_end, &beam_end, 2.0f);
    vec_add_ba(&beam_end, hero_pos, &beam_end);
    u = *(vu0_v4 *)hero_pos;
    fx_beam(&u, &beam_end, 0x1A, 1, 0.4f, 1.0f, pvars->scroll, 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40);
    if (teleport_phase != 2)
        return;
    quad.tex0 = fx_tex0(0x55);
    color = (teleport_phase_timer << 26) | 0xFF4010;
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 4;
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.unk_40 = color;
    quad.unk_88 = 0x8000000048L;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    qzero(&quad.m[0]);
    quad.m[0].x = -pvars->unk_2C;
    quad.m[0].y = -pvars->unk_2C;
    quad.m[0].w = 1.0f;
    qzero(&quad.m[1]);
    quad.m[1].x = pvars->unk_2C;
    quad.m[1].y = -pvars->unk_2C;
    quad.m[1].w = 1.0f;
    qzero(&quad.m[2]);
    quad.m[2].x = -pvars->unk_2C;
    quad.m[2].y = pvars->unk_2C;
    quad.m[2].w = 1.0f;
    qzero(&quad.m[3]);
    quad.m[3].x = pvars->unk_2C;
    quad.m[3].y = pvars->unk_2C;
    quad.m[3].w = 1.0f;
    qzero(&u);
    u.z = (f32)(frame_counter % 240) / 120.0f * 3.14159274f - 3.14159274f;
    matrix_from_angles(matrix, &u);
    matrix[3] = *(vu0_v4 *)&(&(*(struct Hero *)&hero))->pickup_point;
    fx_quad_draw(&quad, matrix, 1);
    qzero(&u);
    u.z = -((f32)(frame_counter % 240) / 120.0f * 3.14159274f - 3.14159274f);
    matrix_from_angles(matrix, &u);
    matrix[3] = (&(*(struct Hero *)&hero))->pickup_point;
    fx_quad_draw(&quad, matrix, 1);
    mat4_identity(matrix);
    matrix[3] = *(vu0_v4 *)&(&(*(struct Hero *)&hero))->pickup_point;
    fx_quad_draw(&quad, matrix, 1);
}
/* localdecomp:end func_L19_0035D7D0 */
