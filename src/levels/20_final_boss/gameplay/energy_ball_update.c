#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/final_boss_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/render_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L20_003F9568 */
#include "vu0.h"
extern u8 final_boss_shake_camera[];
extern u8 final_boss_energy_ball_hit_point[];
extern u8 zero_vector_phoenix_attack;
extern u8 particle_texture_lists[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void shockwave_ring_spawn(void *, void *, void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(struct Moby *, s32);


/* Update for a lobbed energy ball. In state 0 it grows while flying under gravity, throwing
   glows and sparks; when it hits something, state 1 shakes the camera, bursts into particles,
   spawns a shockwave ring and removes the moby. */
void energy_ball_update(struct Moby *moby) {
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 spark_velocity;
    struct EnergyBallVars *pvars;
    struct Particle *particle;
    struct Particle *sprite;
    s32 n;
    s32 i;
    f32 size;
    struct EnergyBallCamera *camera;

    pvars = moby->pvar;
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    moby->state_time += 1;
    switch (moby->state) {
    case 0:
        pos = moby->position;
        vec_add_ab(&moby->position, &moby->position, &pvars->unk_10);
        pvars->unk_10.z -= pvars->gravity;
        if (coll_line(&pos, &moby->position, 2, moby->parent, 0) != 0) {
            moby->position = *(vu0_v4 *)final_boss_energy_ball_hit_point;
            moby->position.z += 0.5f;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        camera = final_boss_shake_camera;
        camera->unk_40 = 0.1f;
        camera->unk_48 = 0x4B;
        camera->unk_20 = 0.2f;
        camera->unk_28 = 0x32;
        camera->unk_2C = 0;
        for (i = 0; i < 300; i++) {
            u8 *effects = particle_texture_lists;
            pos = moby->position;
            rand_direction(&velocity, 0.6f, 0.70000005f);
            sprite = particle_spawn_sprite(&pos, &velocity, 0x32, 0, rand_range_signed(2.0f, 3.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f * pvars->unk_00,
                                  pvars->unk_00 * 2100.0f, 0.0f, 6);
            if (sprite != 0) {
                sprite->blend = 0x44;
                sprite->texture = (((EnergyBallUpdateEffects *)effects)->unk_D4)[0];
            }
            sprite = particle_spawn_sprite(&pos, &velocity, 0x32, 0x7C0030, rand_range_signed(2.0f, 3.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 1.25f * pvars->unk_00,
                                  pvars->unk_00 * 4200.0f, 0.0f, 0);
            if (sprite != 0) {
                sprite->blend = 0x44;
                sprite->texture = (((EnergyBallUpdateEffects *)effects)->unk_D4)[0];
            }
        }
        shockwave_ring_spawn(moby->parent, &zero_vector_phoenix_attack, &moby->position);
        moby_remove(moby);
        return;
    }
    pvars->unk_00 += 0.017f;
    if (pvars->unk_00 > 1.0f) {
        pvars->unk_00 = 1.0f;
    }
    size = pvars->unk_00 * 262500.0f;
    pos = moby->position;
    if (rand_below(2)) {
        n = rand_range_signed(1.0f, -1.0f);
        particle = particle_spawn_ember(&pos, &zero_vector_phoenix_attack, 0xC, 6, 0x7C0030, n, size * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->texture = (((ParticleTextureListsData *)particle_texture_lists)->unk_170)[1];
        }
    }
    velocity.x = pos.x + rand_range_signed(0.0f, 0.04f);
    velocity.y = pos.y + rand_range_signed(0.0f, 0.04f);
    velocity.z = pos.z + rand_range_signed(0.0f, 0.04f);
    if (rand_below(2)) {
        vu0_v4 *pos_ptr = &velocity;
        n = rand_range_signed(1.0f, -1.0f);
        particle = particle_spawn_ember(pos_ptr, &zero_vector_phoenix_attack, 0xC, 0x7F, 0x7C0030, n, size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->blend = rand_below(2) ? 0x48 : 0x44;
            particle->texture = (*(u8 **)&((ParticleTextureListsData *)particle_texture_lists)->unk_170)[0];
        }
    }
    for (i = 0; i < 6; i++) {
        u8 *effects = particle_texture_lists;
        rand_direction(&spark_velocity, pvars->unk_00 * 0.10000001f, pvars->unk_00 * 0.14000001f);
        sprite = particle_spawn_sprite(&pos, &spark_velocity, 0xC, 0, rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f * pvars->unk_00,
                              pvars->unk_00 * 2100.0f, 0.00584f, 6);
        if (sprite != 0) {
            sprite->blend = 0x44;
            sprite->texture = (((EnergyBallUpdateEffects *)effects)->unk_D4)[0];
        }
        sprite = particle_spawn_sprite(&pos, &spark_velocity, 0xC, 0, rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->unk_00,
                              pvars->unk_00 * 4200.0f, 0.00584f, 0);
        if (sprite != 0) {
            sprite->blend = 0x44;
            sprite->texture = (((EnergyBallUpdateEffects *)effects)->unk_D4)[0];
        }
    }
}
/* localdecomp:end func_L20_003F9568 */
