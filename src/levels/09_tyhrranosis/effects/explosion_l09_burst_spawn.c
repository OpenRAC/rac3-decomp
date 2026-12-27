#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/effects/explosion_l09_burst_spawn.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/globals_camera.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

typedef unsigned int DebrisQuad __attribute__((mode(TI)));
typedef union {
    DebrisQuad q;
    float f[4];
} DebrisVector;

/* localdecomp:start func_L09_003CBEC0 */
#include "vu0.h"
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_texture_lists_tyhrranosis[];


__asm__(".extern D_L09_00220018, 16");

/* Spawns one explosion burst at a point: flames, sometimes a full explosion (one chance in cnt),
   and count pairs of spinning sprites, all scaled by size. */
void explosion_l09_burst_spawn(f32 size, u8 *position, s32 count, u8 *flame_size, s32 explosion_odds) {
    u8 velocity[0x10];
    struct Particle *particle;
    s32 spin;
    f32 f22, f21, f20, f23, t;
    s32 v;

    rand_direction(velocity, 0.020000001f, 0.040000003f);
    fire_burst_spawn(position, velocity, 60, 7, 5, count, flame_size, 0, -1e+05f, size * 3.5f, -5.0f);
    if (explosion_odds > 0) {
        if (rand_below(explosion_odds) == 0) {
            explosion_spawn(position, size, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (count > 0) {
        ExplosionL09BurstSpawnTable *table = particle_texture_lists_tyhrranosis;
        explosion_odds = count;
        v = 0xF2;
        do {
            rand_direction(velocity, 0.040000003f, 0.080000006f);
            spin = rand_int(-2, 2);
            f22 = size * 3.0f;
            t = rand_range(-6.0f, -10.0f);
            f23 = f22 * 2.1e+05f;
            particle = particle_spawn_spinning_sprite(position, velocity, 50, spin, 0x7F407FFF, 0x407FFF, f23, f23, t, 0);
            if (particle != 0) {
                particle->draw_range = v;
                particle->texture = ((u8 *)table->unk_184)[3];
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
                particle->texture = ((u8 *)table->unk_184)[3];
            }
            explosion_odds--;
        } while (explosion_odds != 0);
    }
}
/* localdecomp:end func_L09_003CBEC0 */

/* localdecomp:start func_L09_003CC1F0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern s32 sphere_frustum_classify(void *, f32);
extern void explosion_l09_burst_spawn(f32, u8 *, s32, u8 *, s32);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);

/* If the point is in view, spawns two explosion bursts at random offsets around a spot near the
   moby and plays a sound. */
void moby_explosions_spawn(struct Moby *moby, s32 count, f32 height, f32 spread, f32 burst_spread, f32 size, s32 flame_size, s32 explosion_odds) {
    vu0_v4 sphere;
    vu0_v4 center;
    vu0_v4 burst_point;
    s32 i;
    s32 j;
    f32 radius;
    *(u128_t *)&sphere = *(vu0_q *)&moby->position;
    sphere.w = size + size;
    i = flame_size == 0x1FF ? 0xFF : (s32)(f32)flame_size;
    radius = i < 0x81 ? 128.0f : (f32)i;
    if (sphere_frustum_classify(&sphere, radius) >= 0) {
        rand_direction(&center, spread * 0.8f, spread * 1.2f);
        center.z += height;
        vec_add_ba(&center, &center, &moby->position);
        j = 1;
        do {
            rand_direction(&burst_point, burst_spread * 0.75f, burst_spread * 1.25f);
            j--;
            vec_add_ab(&burst_point, &center, &burst_point);
            explosion_l09_burst_spawn(size * 0.75f, (u8 *)&burst_point, count, (u8 *)i, explosion_odds);
        } while (j >= 0);
        if (moby->state != 4) {
            class_sound_play(1, 0x10, moby, 0x1AEE);
        }
    }
}
/* localdecomp:end func_L09_003CC1F0 */

/* localdecomp:start func_L09_003CC3A0 */
typedef int V4_003CC3A0 __attribute__((mode(TI)));
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern void hover_vehicle_dismount_hero(void *);
extern void hero_change_state_tyhrranosis(s32, s32);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern void camera_flythrough_start(void *);
extern void moby_explosions_spawn(struct Moby *, s32, f32, f32, f32, f32, s32, s32);
extern void crate_debris_spawn(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern s32 challenge_mode_active(void);
extern void flag_vendor_item(void *);
extern void objective_report(void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_atan2(f32, f32);
extern float fast_cos(float);
extern float fast_sin(float);
extern void enemy_streak_shot_spawn(void *, void *, void *, f32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern void class_sounds_stop(s32, void *);
extern s32 level_current, level_current_sda;
extern u8 progress_flags[], zero_vector[8];
extern struct Hero hero;
extern struct CameraTransform camera_transform_tyhrranosis;
extern s16 D_001A4DBC[];
extern u8 annihilation_alt_scale_flag[];
extern f32 annihilation_alt_damage_scale, challenge_damage_scale_by_level[];
extern u8 *moby_array;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
} TurretTriggerDestructionVarsView;

__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D545C_sda, 4");
__asm__(".extern D_L09_001DA9F0, 4");
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_L09_001E2B80, 16");

/* Update of a large object that turns between random headings and fires shots until it is
   triggered, then plays a camera flythrough and blows up in stages, throwing debris. It stays
   hidden once its progress flag is set. */
void destructible_turret_update(struct Moby *moby) {
    u8 position[16] __attribute__((aligned(16)));
    u8 velocity[16] __attribute__((aligned(16)));
    struct DestructibleTurretVars *pvars;
    s32 still_firing;
    f32 t;
    if (!level_chunk_is_current_at(&moby->position)) return;
    still_firing = 1;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        if (!moby_state_entered(moby)) {
            if (progress_flags[moby->mission + (level_current << 4)] & 0x80) {
                moby->mode_flags |= 0x41;
                moby_set_state(moby, 6, -1);
            } else moby_set_state(moby, 1, -1);
        } else pvars->rotation_z = moby->rotation.z;
        return;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer_8 = 50;
            if (hero.vehicle_moby) hover_vehicle_dismount_hero(hero.vehicle_moby);
            hero.invulnerable_frames = 50;
            hero_change_state_tyhrranosis(116, 1);
        }
        if (timer_tick_short(&pvars->timer_8)) {
            camera_flythrough_start(pvars->record_index);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3: {
        f32 y;
        s32 n;
        if (moby_state_entered(moby)) {
            pvars->timer_8 = 120;
            D_001A4DBC[0] = 120;
        }
        if (pvars->timer_8 % 20 == 0) moby_explosions_spawn(moby, 10, 7.0f, 2.0f, 4.0f, 1.0f, 128, 2);
        if (timer_tick_short(&pvars->timer_8)) {
            camera_transform_tyhrranosis.timer = 37;
            camera_transform_tyhrranosis.shake = 0.8f;
            camera_transform_tyhrranosis.timer_2C = 0;
            moby->mode_flags |= 0x41;
            moby->collision = 0;
            y = rand_range(10, 20);
            n = rand_int(90, 150);
            crate_debris_spawn(moby, 0x1FFF, zero_vector, 2.0f, 3.0f, 5.0f, 7.0f, 255, 6.0f, y, n, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            moby_spawn_at_moby(moby, 0x1EF4, 0);
            moby_play_sound(0, 16, moby);
            moby_play_sound(3, 16, moby);
            pvars->timer_8 = 130;
            D_001A4DBC[0] = 180;
            moby->class_byte = 0;
            *(V4_003CC3A0 *)position = *(vu0_q *)&moby->position;
            ((struct VidcomicBodyPieceVars *)position)->pos.z += 7;
            if (challenge_mode_active()) {
                s32 index = level_current_sda;
                if (index != 7 || !annihilation_alt_scale_flag[0]) t = challenge_damage_scale_by_level[index] * 30;
                else t = annihilation_alt_damage_scale * 30;
            } else t = 30;
            explosion_spawn(position, 8, 0, 30, 20, 20, 20, 15, 4, 0, t, 15, 0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            still_firing = 0;
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 4:
        if (moby->class_byte == 0) {
            if (pvars->timer_8 % 3 == 0) moby_explosions_spawn(moby, 10, 10.0f, 4.0f, 4.0f, 1.0f, 128, 2);
            if (timer_tick_short(&pvars->timer_8)) {
                pvars->timer_8 = 50;
                moby->class_byte = 1;
            }
        } else if (moby->class_byte == 1) {
            if (timer_tick_short(&pvars->timer_8)) moby_set_state(moby, 5, -1);
        }
        still_firing = 0;
        break;
    case 5:
        D_001A4DBC[0] = 30;
        hero_change_state_tyhrranosis(0, 1);
        if (pvars->moby_index != -1) {
            flag_vendor_item(pvars->record_index);
            objective_report(moby_array + (pvars->moby_index << 8), pvars->checkpoint_cuboid, moby->mission, pvars->save_offset);
        }
        still_firing = 0;
        moby_set_state(moby, 6, -1);
        break;
    case 6:
        moby->mode_flags |= 2;
        still_firing = 0;
        break;
    }
    if (still_firing) {
        if (timer_tick_short(&pvars->timer_A)) {
            f32 x, z;
            pvars->timer_A = (rand_int(45, 80) * 5 + 2) / 6;
            moby_point_position(moby, 0, position);
            x = fast_cos(fast_atan2(*(f32 *)position - moby->position.x, ((struct VidcomicBodyPieceVars *)position)->pos.y - moby->position.y));
            x *= rand_range(62, 66) * 0.020000001f;
            *(f32 *)velocity = x;
            z = fast_sin(fast_atan2(*(f32 *)position - moby->position.x, ((struct VidcomicBodyPieceVars *)position)->pos.y - moby->position.y));
            z *= rand_range(62, 66) * 0.020000001f;
            ((vu0_v4 *)velocity)->y = z;
            *(s32 *)&((vu0_v4 *)velocity)->z = 0;
            moby_play_sound(1, 0, moby);
            enemy_streak_shot_spawn(moby, velocity, position, 0, 0);
        }
        if (timer_tick(&pvars->timer_1C)) {
            pvars->timer_1C = (s32)(rand_int(5, 10) * 50.0f);
            pvars->goal = angle_add(pvars->rotation_z, rand_range_signed(10, 40) * 0.0174532924f);
        }
        angle_approach(&moby->rotation.z, pvars->rate, pvars->goal, 0.000400000019f, 0.000400000019f, 0.100000009f, 0);
        if (angle_between(moby->rotation.z, pvars->goal) > 0.0349065848f) {
            if (moby_substate_entered(moby)) moby_play_sound(2, 4, moby);
        } else {
            moby->pending_flags &= 0xFD;
            class_sounds_stop(2, moby);
        }
    } else class_sounds_stop(2, moby);
}
/* localdecomp:end func_L09_003CC3A0 */

/* localdecomp:start func_L09_003CCB28 */
void moby_change_state(s32, s32, s32);
/* Triggers the moby: stores the given value in its pvars and switches it to state 2 if it is not
   already there. */
void turret_trigger_destruction(struct Moby *moby, s32 value) {
    ((TurretTriggerDestructionVarsView *)moby->pvar)->unk_20 = value;
    moby_change_state((s32) moby, 2, -1);
}
/* localdecomp:end func_L09_003CCB28 */

/* localdecomp:start func_L09_003CCB50 */
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_glint_burst_spawn(void *, s32, f32, f32, f32, f32);
extern void moby_remove(void *);
/* Update of a breakable object: in state 1 waits for a hit of the right kind, in state 2 bursts
   into pieces and deletes itself. */
void breakable_l09_update(struct Moby *moby) {
    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (damage_queue_get(moby, 0x8010000, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
        moby->hit = 0xFF;
        break;
    case 2:
        moby_glint_burst_spawn(moby, 0x3C, 0.4f, 10.0f, 10.0f, 0.100000009f);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L09_003CCB50 */

/* localdecomp:start func_L09_003CCC00 */
extern void vec_set_length(void *, void *, float);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);

/* Throws count glinting pieces from random points on a circle around the moby, between the two
   heights, flying outwards at about the given speed. */
void moby_glint_burst_spawn(void *moby, s32 count, f32 min_height, f32 max_height, f32 radius, f32 speed)
{
    DebrisVector position;
    DebrisVector velocity;
    float angle;
    position.q = 0;
    velocity.q = 0;
    if (count > 0) {
        int remaining = count;
        do {
            angle = rand_range(-3.1415927f, 3.1415927f);
            position.f[0] = radius * fast_cos(angle);
            position.f[1] = radius * fast_sin(angle);
            position.f[2] = rand_range(0.0f, 1.0f);
            vec_set_length(&velocity, &position, rand_range(speed * 0.75f, speed * 1.25f));
            position.f[2] = rand_range(min_height, max_height);
            vec_add_ab(&position, &((struct Moby *)moby)->position, &position);
            glint_pieces_spawn(moby, &position, 0.0f, 1, 1, &velocity, 0.0f, 1.0f, 3.5f, 0x80402000, 0, 0xB4);
        } while (--remaining);
    }
}
/* localdecomp:end func_L09_003CCC00 */
