#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/weapons/spawn_fire_burst.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L09_003DDEE0 */
#include "vu0.h"
extern void rand_direction(f32 *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_texture_lists_tyhrranosis[];


__asm__(".extern D_L09_00220018, 16");

/* Fire burst at a point: throws debris, half the time adds an explosion of the given size, then
   spawns count pairs of spinning fire sprites in orange and red. */
void spawn_fire_burst(f32 *position, s32 count, f32 size) {
    u8 velocity[0x10];
    struct Particle *particle;
    s32 spin;
    f32 f22, f21, f20, f23, t;
    s32 v;
    s32 remaining;

    rand_direction(velocity, 0.020000001f, 0.040000003f);
    fire_burst_spawn(position, velocity, 60, 7, 5, count, 0x1FF, 0, -1e+05f, size * 3.5f, -5.0f);
    if (rand_below(2) != 0) {
        explosion_spawn(position, size, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f,
            0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
            0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    if (count > 0) {
        SpawnFireBurstTextureTable *texture_table = particle_texture_lists_tyhrranosis;
        remaining = count;
        v = 0xF2;
        do {
            rand_direction(velocity, 0.070000008f, 0.14000002f);
            spin = rand_int(-2, 2);
            f22 = size * 3.0f;
            t = rand_range(-6.0f, -10.0f);
            f23 = f22 * 2.1e+05f;
            particle = particle_spawn_spinning_sprite(position, velocity, 50, spin, 0x7F407FFF, 0x407FFF, f23, f23, t, 0);
            if (particle != 0) {
                particle->draw_range = v;
                particle->texture = ((u8 *)texture_table->unk_184)[3];
            }
            vec_scale(velocity, velocity, 2.0f);
            ((vu0_v4 *)velocity)->z = fabs_asm(((vu0_v4 *)velocity)->z);
            spin = rand_int(-2, 2);
            f21 = (f22 * 0.4f) * 2.1e+05f;
            f20 = (f22 * 0.04f) * 2.1e+05f;
            t = rand_range(24.0f, 4e+01f);
            particle = particle_spawn_spinning_sprite(position, velocity, 50, spin, 0x7F0048FF, 0x48FF, f21, f20, t, 0);
            if (particle != 0) {
                particle->draw_range = v;
                particle->texture = ((u8 *)texture_table->unk_184)[3];
            }
            remaining--;
        } while (remaining != 0);
    }
}
/* localdecomp:end func_L09_003DDEE0 */

/* localdecomp:start func_L09_003DE200 */
extern void spawn_fire_burst(f32 *p, s32 n, f32 x);
extern void moby_play_sound(s32, s32, s32);

/* Spawns two fire bursts around a random center that lies height above the moby, with the given
   spreads and particle size; plays the moby's sound 1 unless it is in state 4. */
void moby_spawn_fire_bursts(struct Moby *moby, f32 height, f32 centre_spread, f32 point_spread, f32 size, s32 count) {
    f32 centre[4];
    f32 point[4];
    s32 i;
    i = 1;
    rand_direction(centre, centre_spread * 0.8f, centre_spread * 1.2f);
    centre[2] = centre[2] + height;
    vec_add_ab(centre, centre, &moby->position);
    do {
        rand_direction(point, point_spread * 0.75f, point_spread * 1.25f);
        i = i - 1;
        vec_add_ab(point, centre, point);
        spawn_fire_burst(point, count, size * 0.75f);
    } while (i >= 0);
    if (moby->state != 4) {
        moby_play_sound(1, 0x10, (s32)moby);
    }
}
/* localdecomp:end func_L09_003DE200 */

/* localdecomp:start func_L09_003DE328 */
extern u8 zero_vector_phoenix_attack;
extern u8 tyhrranosis_game_camera[];
extern s16 D_001A4DBC[];
extern u8 *moby_array;
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void hero_change_state_tyhrranosis(s32, s32);
extern void moby_spawn_fire_bursts(struct Moby *a0, f32 a2, f32 a3, f32 a4, f32 a5, s32 a1);
extern s32 timer_tick(void *);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);

/* Update for a large object that blows up in stages. Triggered from state 2 (which also holds
   the hero in state 0x74) or by its linked moby, it throws fire bursts, explodes and hides,
   keeps burning for a while and is then removed. */
void exploding_structure_update(struct Moby *moby) {
    struct ExplodingStructureVars *pvars = moby->pvar;
    vu0_v4 blast_position;
    s32 k;
    s32 trigger_index;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        trigger_index = pvars->trigger_index;
        if (trigger_index != -1 && moby_is_triggered(moby_array + trigger_index * 0x100) != 0) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 2:
        D_001A4DBC[0] = 0x1E;
        hero_change_state_tyhrranosis(0x74, 1);
        moby_set_state(moby, 3, -1);
        break;
    case 3: {
        f32 size_ratio;
        if (moby_state_entered(moby) != 0) {
            moby->class_byte = 0;
            pvars->timer = 200;
            D_001A4DBC[0] = 200;
            moby_set_triggered(moby, 1);
        }
        size_ratio = moby->scale / moby->pclass->scale;
        if (pvars->timer % 30 == 0) {
            moby_spawn_fire_bursts(moby, size_ratio * 28.0f, size_ratio * 6.0f, size_ratio * 10.0f, size_ratio * 3.0f, 5);
        }
        if (timer_tick(&pvars->timer) != 0) {
            struct CameraTransformTyhrranosi *shake = tyhrranosis_game_camera;
            f32 t;
            shake->unk_28 = 0x25;
            shake->unk_20 = 0.8f;
            shake->unk_2C = 0;
            moby->mode_flags |= 0x41;
            moby->collision = 0;
            t = rand_range(10.0f, 20.0f);
            k = rand_int(0x5A, 0x96);
            crate_debris_spawn(moby, 0x1FFF, &zero_vector_phoenix_attack, 2.0f, 3.0f, 5.0f, 7.0f, 0xFF, 6.0f, t, k, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            ((s32 (*)(s32, s32, void *))moby_play_sound)(0, 0x10, moby);
            pvars->timer = 150;
            D_001A4DBC[0] = 0xB4;
            blast_position = *(vu0_v4 *)&moby->position;
            moby->class_byte = 0;
            blast_position.z += 7.0f;
            explosion_spawn(&blast_position, 3.0f, 0, 0x1E, 0x14, 0x14, 0x14, 0xF, 4, 0.0f, 30.0f, 15.0f,
                0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ((s32 (*)(s32, s32, void *))moby_play_sound)(0, 0, moby);
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 4: {
        f32 size_ratio;
        if (moby->class_byte == 0) {
            size_ratio = moby->scale / moby->pclass->scale;
            if (pvars->timer % 15 == 0) {
                moby_spawn_fire_bursts(moby, size_ratio * 28.0f * 1.5f, size_ratio * 6.0f, size_ratio * 10.0f, size_ratio * 3.0f, 10);
            }
            if (timer_tick(&pvars->timer) != 0) {
                pvars->timer = 30;
                moby->class_byte = 1;
            }
        } else if (moby->class_byte == 1) {
            if (timer_tick(&pvars->timer) != 0) {
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    }
    case 5:
        D_001A4DBC[0] = 0x1E;
        hero_change_state_tyhrranosis(0, 1);
        moby_set_state(moby, 7, -1);
        break;
    case 6: {
        f32 size_ratio;
        if (moby_state_entered(moby) != 0) {
            moby->class_byte = 0;
            pvars->timer = rand_int(0xA0, 0xF0);
        }
        size_ratio = moby->scale / moby->pclass->scale;
        if (pvars->timer % 30 == 0) {
            moby_spawn_fire_bursts(moby, size_ratio * 28.0f, size_ratio * 6.0f, size_ratio * 10.0f, size_ratio * 3.0f, 5);
        }
        if (timer_tick(&pvars->timer) != 0) {
            struct CameraTransformTyhrranosi *shake = tyhrranosis_game_camera;
            f32 t;
            shake->unk_28 = 0x25;
            shake->unk_20 = 0.8f;
            shake->unk_2C = 0;
            moby->mode_flags |= 0x41;
            moby->collision = 0;
            t = rand_range(10.0f, 20.0f);
            k = rand_int(0x50, 0x6E);
            crate_debris_spawn(moby, 0x1FFF, &zero_vector_phoenix_attack, 2.0f, 3.0f, 5.0f, 7.0f, 0xFF, 6.0f, t, k, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            ((s32 (*)(s32, s32, void *))moby_play_sound)(0, 0x10, moby);
            pvars->timer = 150;
            blast_position = *(vu0_v4 *)&moby->position;
            moby->class_byte = 0;
            blast_position.z += size_ratio * 28.0f;
            explosion_spawn(&blast_position, 10.0f, 0, 0xF, 0xA, 0, 0xA, 0, 4, 0.0f, 30.0f, 15.0f,
                0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 7:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L09_003DE328 */
