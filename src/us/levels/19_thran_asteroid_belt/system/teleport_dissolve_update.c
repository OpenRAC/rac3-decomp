#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef struct { u8 pad[0x23]; u8 x23; } TeleportFadedMoby;
typedef struct { u8 pad[0x25C0]; TeleportFadedMoby *x25C0; } TeleportHeroBlock;

/* localdecomp:start func_L19_0035C238 */
extern TeleportHeroBlock hero_us;
extern u8 *thran_particle_texture_table_us[];
extern u8 zero_vector_thran_us[8];
extern u8 *touched_mobys_thran_us[];
__asm__(".extern D_L19_001DD928, 4");
extern s32 teleport_phase_us;
void teleport_dissolve_draw(u8 *obj);

typedef struct {
    vu0_v4 momentum;
    u8 *owner;
    s32 flags;
    u8 type;
    u8 mode;
    u16 target_class;
    f32 damage;
    s32 enabled;
    u8 pad24[0x30 - 0x24];
} TeleportImpactRecord;

void teleport_dissolve_update_us(u8 *object, s32 *colors)
{
    extern s32 func_003BD668(void *, s32);
    extern void func_0037E2F0(void *, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern s32 func_003CF790(void *, s32, void *, void *, f32);
    extern s32 func_0037E0B8(void *);
    extern void func_00388830(void *, void *, f32);
    extern void damage_info_fill(TeleportImpactRecord *, s32, s32, f32, const vu0_v4 *);
    extern void damage_queue(void *, void *);
    extern void func_003BEBF8(f32 *, f32, f32);
    extern void draw_callback_add(void *, void *);
    vu0_v4 point, other, sample_point;
    TeleportImpactRecord hit;
    vu0_v4 *sample;
    u8 *effect, *vars, **targets;
    s32 count, index, remaining, hit_count, spin, lifetime;

    count = func_003BD668(hero_us.x25C0, 0);
    /* Each scratchpad sample contains two vectors. Zero secondary weight selects one position. */
    if (count) {
        for (sample = (vu0_v4 *)0x70000000, index = 0; index < count; index++, sample += 2) {
            if (sample[1].w == 0.0f) {
                f32 scale;

                point = *sample;
                point.w = 1.0f;
                func_0037E2F0(&other, 0.0f, sample->w);
                vec_add_ab(&point, &point, &other);
                spin = (s32)rand_range_signed(2.0f, 5.0f);
                scale = func_0037E250(0.7f, 1.0f) * sample->w;
                lifetime = func_0037E208(10, 15);
                particle_spawn_sprite(&point, zero_vector_thran_us, lifetime, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0008333333535f, 1);
                spin = -(spin * 2);
                lifetime = func_0037E208(10, 15);
                effect = particle_spawn_sprite(&point, zero_vector_thran_us, lifetime, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0008333333535f, 0);
                if (effect) {
                    effect[2] = thran_particle_texture_table_us[0xD4 / 4][0];
                }
            } else {
                f32 scale;

                point = *sample;
                other = sample[1];
                point.w = 1.0f;
                other.w = 1.0f;
                func_003886C0(&sample_point, &point, &other, func_0037E250(0.0f, 1.0f));
                sample_point.x += func_0037E250(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.y += func_0037E250(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.z += func_0037E250(-sample->w * 0.4f, sample->w * 0.4f);
                spin = (s32)rand_range_signed(2.0f, 5.0f);
                scale = func_0037E250(0.7f, 1.0f) * sample->w;
                lifetime = func_0037E208(10, 15);
                particle_spawn_sprite(&sample_point, zero_vector_thran_us, lifetime, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0008333333535f, 1);
                spin = -(spin * 2);
                lifetime = func_0037E208(10, 15);
                effect = particle_spawn_sprite(&sample_point, zero_vector_thran_us, lifetime, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0008333333535f, 0);
                if (effect) {
                    effect[2] = thran_particle_texture_table_us[0xD4 / 4][0];
                }
            }
        }
    }
    vars = *(u8 **)(object + 0x68);
    if (teleport_phase_us == 2) {
        hit_count = func_003CF790(object + 0x10, 0, object, 0, *(f32 *)(vars + 0x2C) * 0.5f);
        if (hit_count > 0) {
            for (targets = touched_mobys_thran_us, remaining = hit_count; remaining; remaining--, targets++) {
                if ((func_0037E0B8(*targets) || (*(u16 *)(*targets + 0x34) & 0x4000))
                    && *targets != (u8 *)hero_us.x25C0) {
                    vec_sub_ab(&point, *targets + 0x10, (u8 *)&hero_us + 0xE0);
                    func_00388830(&point, &point, 2.0f);
                    damage_info_fill(&hit, (s32)object, 0x410000, 2.0f, &point);
                    hit.momentum = point;
                    hit.enabled = 1;
                    hit.momentum.w = 5627.9248f;
                    hit.type = 10;
                    hit.mode = 3;
                    hit.target_class = *(u16 *)(*targets + 0xAA);
                    hit.owner = object;
                    damage_queue(*targets, &hit);
                }
            }
        }
        func_003BEBF8((f32 *)(vars + 0x2C), 16.0f, 0.2666666806f);
    }
    draw_callback_add(teleport_dissolve_draw, object);
}
/* localdecomp:end func_L19_0035C238 */
