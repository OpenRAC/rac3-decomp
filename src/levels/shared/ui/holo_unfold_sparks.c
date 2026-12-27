#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_00221098.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "vu0.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L01_0037C3C8 */
extern u8 particle_type_textures[];
extern vu0_v4 hero_gravity_down;
extern u8 *sparkle_textures __attribute__((section(".data")));
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern s32 random_next(void);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct HoloUnfoldSparksParticle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct HoloUnfoldSparksParticle *particle_spawn_fire_puff(void *, void *, u32, s32, s32, s32, s32, s32, s32, f32);


/* Emits the Holo Shield's particles: embers every 0.1 units between its old and new positions
   and, in its first 50 frames, an occasional fire puff. */
void holo_unfold_sparks(struct Moby *shield, vu0_v4 *new_position, vu0_v4 *old_position) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 drift;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 puff_velocity;
    struct HoloVars *pvars;
    f32 travelled;
    f32 drift_speed;
    s32 steps;
    s32 i;
    s32 spin;
    s32 life_roll;
    s32 alpha;
    s32 colour;
    u32 puff_colour;
    struct HoloUnfoldSparksParticle *particle;
    vu0_q qa, qb;
    vu0_v4 *po;

    from = *new_position;
    pvars = shield->pvar;
    to = *old_position;
    travelled = vec_length(pvars);
    steps = travelled / 0.1f;
    pos = to;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(from));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qa));
    vec_set_length(&step, &step, travelled / (f32)steps);
    for (i = 0; i < steps; i++) {
        HoloUnfoldSparksTextures *textures = particle_type_textures;


        spin = rand_range_signed(1.0f, 3.0f);
        drift_speed = rand_range(0.1f, 0.2f);
        vec_scale(&drift, &hero_gravity_down, -(drift_speed * 0.020000001f));
        life_roll = rand_int(3, 6);
        if (random_next() & 2) {
            alpha = 0x40;
            colour = 0xFF7F40;
        } else {
            alpha = 0x60;
            colour = 0xFF4040;
        }
        particle = particle_spawn_ember(&pos, &drift, (life_roll * 5 + 2) / 6, alpha, colour, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        if (particle != 0) {
            particle->texture = *textures->unk_5C;
            particle->blend = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
    if (pvars->n_c >= 0x32) {
        return;
    }
    if (rand_below(2) != 0) {
        vec_scale(&puff_velocity, pvars, -0.040000003f);
        vec_jitter(&puff_velocity, 0.120000005f);
        puff_velocity.z += 0.060000002f;
        puff_colour = 0x7F80DFFF;
        if (rand_below(2) != 0) {
            puff_colour = 0x7F407FFF;
        }
        particle = particle_spawn_fire_puff(&shield->position, &puff_velocity, puff_colour, 0xFF, rand_int(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            *(f32 *)&particle->unk_2C = 0.0024f;
            particle->texture = *sparkle_textures;
        }
    }
}
/* localdecomp:end func_L01_0037C3C8 */
