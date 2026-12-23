#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/effects/explosion_l09_burst_spawn.h"

typedef unsigned int DebrisQuad __attribute__((mode(TI)));
typedef union { DebrisQuad q; float f[4]; } DebrisVector;

/* localdecomp:start func_L09_003CBEC0 */
#include "vu0.h"
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_texture_lists_tyhrranosis[];
__asm__(".extern D_L09_00220018, 16");

/* Spawns one explosion burst at a point: flames, sometimes a full explosion (one chance in cnt),
   and count pairs of spinning sprites, all scaled by size. */
void explosion_l09_burst_spawn(f32 size, u8 *position, s32 count, u8 *flame_size, s32 explosion_odds) {
    u8 velocity[0x10];
    u8 *particle;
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
        u8 *table = particle_texture_lists_tyhrranosis;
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
                particle[9] = (u8)v;
                particle[2] = ((u8 *)*(u8 **)(table + 0x184))[3];
            }
            vec_scale(velocity, velocity, 2.0f);
            *(f32 *)(velocity + 8) = fabs_asm(*(f32 *)(velocity + 8));
            spin = rand_int(-2, 2);
            f21 = (f22 * 0.4f) * 2.1e+05f;
            f20 = (f22 * 0.04f) * 2.1e+05f;
            t = rand_range(24.0f, 4e+01f);
            particle = particle_spawn_spinning_sprite(position, velocity, 50, spin, 0x7F0048FF, 0x48FF, f21, f20, t, 0);
            if (particle != 0) {
                particle[9] = (u8)v;
                particle[2] = ((u8 *)*(u8 **)(table + 0x184))[3];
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
extern void rand_direction(void *, f32, f32);
extern void explosion_l09_burst_spawn(f32, u8 *, s32, u8 *, s32);
extern s32 class_sound_play(s32, s32, u8 *, s32);

/* If the point is in view, spawns two explosion bursts at random offsets around a spot near the
   moby and plays a sound. */
void moby_explosions_spawn(u8 *moby, s32 count, f32 height, f32 spread, f32 burst_spread, f32 size, s32 flame_size, s32 explosion_odds) {
    vu0_v4 sphere;
    vu0_v4 center;
    vu0_v4 burst_point;
    s32 i;
    s32 j;
    f32 radius;
    *(u128_t *)&sphere = *(u128_t *)(moby + 0x10);
    sphere.w = size + size;
    i = flame_size == 0x1FF ? 0xFF : (s32)(f32)flame_size;
    radius = i < 0x81 ? 128.0f : (f32)i;
    if (sphere_frustum_classify(&sphere, radius) >= 0) {
        rand_direction(&center, spread * 0.8f, spread * 1.2f);
        center.z += height;
        vec_add_ba(&center, &center, moby + 0x10);
        j = 1;
        do {
            rand_direction(&burst_point, burst_spread * 0.75f, burst_spread * 1.25f);
            j--;
            vec_add_ab(&burst_point, &center, &burst_point);
            explosion_l09_burst_spawn(size * 0.75f, (u8 *)&burst_point, count, (u8 *)i, explosion_odds);
        } while (j >= 0);
        if (moby[0x20] != 4) {
            class_sound_play(1, 0x10, moby, 0x1AEE);
        }
    }
}
/* localdecomp:end func_L09_003CC1F0 */

/* localdecomp:start func_L09_003CC3A0 */
/* from the NTSC-U draft of its twin func_L09_003CA908 */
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
extern void moby_explosions_spawn(u8 *, s32, f32, f32, f32, f32, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern s32 challenge_mode_active(void);
extern void explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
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
typedef struct { u8 a[0x1DC]; s16 timer; u8 b[0x1802]; void *obj; } DestructibleTurretHero;
extern DestructibleTurretHero hero;
typedef struct { u8 a[0x20]; f32 x; s32 b, c, d; } TurretCameraShake;
extern TurretCameraShake camera_transform_tyhrranosis;
extern s16 D_001A4DBC[];
extern u8 annihilation_alt_scale_flag[];
extern f32 annihilation_alt_damage_scale, challenge_damage_scale_by_level[];
extern u8 *moby_array;
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D545C_sda, 4");
__asm__(".extern D_L09_001DA9F0, 4");
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_L09_001E2B80, 16");

/* Update of a large object that turns between random headings and fires shots until it is
   triggered, then plays a camera flythrough and blows up in stages, throwing debris. It stays
   hidden once its progress flag is set. */
void destructible_turret_update(u8 *moby) {
    u8 position[16] __attribute__((aligned(16)));
    u8 velocity[16] __attribute__((aligned(16)));
    u8 *pvars;
    s32 still_firing;
    f32 t;
    if (!level_chunk_is_current_at(moby + 0x10)) return;
    still_firing = 1;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 255;
        if (!moby_state_entered(moby)) {
            if (progress_flags[moby[0xB0] + (level_current << 4)] & 0x80) {
                *(u16 *)(moby + 0x34) |= 0x41;
                moby_set_state(moby, 6, -1);
            } else moby_set_state(moby, 1, -1);
        } else *(f32 *)(pvars + 0x10) = *(f32 *)(moby + 0xF8);
        return;
    case 2:
        if (moby_state_entered(moby)) {
            *(s16 *)(pvars + 8) = 50;
            if (hero.obj) hover_vehicle_dismount_hero(hero.obj);
            hero.timer = 50;
            hero_change_state_tyhrranosis(116, 1);
        }
        if (timer_tick_short(pvars + 8)) {
            camera_flythrough_start(*(void **)pvars);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3: {
        f32 y;
        s32 n;
        if (moby_state_entered(moby)) {
            *(s16 *)(pvars + 8) = 120;
            D_001A4DBC[0] = 120;
        }
        if (*(s16 *)(pvars + 8) % 20 == 0) moby_explosions_spawn(moby, 10, 7.0f, 2.0f, 4.0f, 1.0f, 128, 2);
        if (timer_tick_short(pvars + 8)) {
            camera_transform_tyhrranosis.c = 37;
            camera_transform_tyhrranosis.x = 0.8f;
            camera_transform_tyhrranosis.d = 0;
            *(u16 *)(moby + 0x34) |= 0x41;
            *(s32 *)(moby + 0x98) = 0;
            y = rand_range(10, 20);
            n = rand_int(90, 150);
            func_L01_00451FE0(moby, 0x1FFF, zero_vector, 2.0f, 3.0f, 5.0f, 7.0f, 255, 6.0f, y, n, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            moby_spawn_at_moby(moby, 0x1EF4, 0);
            moby_play_sound(0, 16, moby);
            moby_play_sound(3, 16, moby);
            *(s16 *)(pvars + 8) = 130;
            D_001A4DBC[0] = 180;
            moby[0xBC] = 0;
            *(V4_003CC3A0 *)position = *(V4_003CC3A0 *)(moby + 0x10);
            *(f32 *)(position + 8) += 7;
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
        if (moby[0xBC] == 0) {
            if (*(s16 *)(pvars + 8) % 3 == 0) moby_explosions_spawn(moby, 10, 10.0f, 4.0f, 4.0f, 1.0f, 128, 2);
            if (timer_tick_short(pvars + 8)) {
                *(s16 *)(pvars + 8) = 50;
                moby[0xBC] = 1;
            }
        } else if (moby[0xBC] == 1) {
            if (timer_tick_short(pvars + 8)) moby_set_state(moby, 5, -1);
        }
        still_firing = 0;
        break;
    case 5:
        D_001A4DBC[0] = 30;
        hero_change_state_tyhrranosis(0, 1);
        if (*(s32 *)(pvars + 4) != -1) {
            flag_vendor_item(*(void **)pvars);
            objective_report(moby_array + (*(s32 *)(pvars + 4) << 8), *(s32 *)(pvars + 12), moby[0xB0], *(s32 *)(pvars + 0x20));
        }
        still_firing = 0;
        moby_set_state(moby, 6, -1);
        break;
    case 6:
        *(u16 *)(moby + 0x34) |= 2;
        still_firing = 0;
        break;
    }
    if (still_firing) {
        if (timer_tick_short(pvars + 10)) {
            f32 x, z;
            *(s16 *)(pvars + 10) = (rand_int(45, 80) * 5 + 2) / 6;
            moby_point_position(moby, 0, position);
            x = fast_cos(fast_atan2(*(f32 *)position - *(f32 *)(moby + 16), *(f32 *)(position + 4) - *(f32 *)(moby + 20)));
            x *= rand_range(62, 66) * 0.020000001f;
            *(f32 *)velocity = x;
            z = fast_sin(fast_atan2(*(f32 *)position - *(f32 *)(moby + 16), *(f32 *)(position + 4) - *(f32 *)(moby + 20)));
            z *= rand_range(62, 66) * 0.020000001f;
            *(f32 *)(velocity + 4) = z;
            *(s32 *)(velocity + 8) = 0;
            moby_play_sound(1, 0, moby);
            enemy_streak_shot_spawn(moby, velocity, position, 0, 0);
        }
        if (timer_tick(pvars + 0x1C)) {
            *(s32 *)(pvars + 0x1C) = (s32)(rand_int(5, 10) * 50.0f);
            *(f32 *)(pvars + 0x14) = angle_add(*(f32 *)(pvars + 0x10), rand_range_signed(10, 40) * 0.0174532924f);
        }
        angle_approach(moby + 0xF8, pvars + 0x18, *(f32 *)(pvars + 0x14), 0.000400000019f, 0.000400000019f, 0.100000009f, 0);
        if (angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x14)) > 0.0349065848f) {
            if (moby_substate_entered(moby)) moby_play_sound(2, 4, moby);
        } else {
            moby[0xBE] &= 0xFD;
            class_sounds_stop(2, moby);
        }
    } else class_sounds_stop(2, moby);
}
/* localdecomp:end func_L09_003CC3A0 */

/* localdecomp:start func_L09_003CCB28 */
void moby_change_state(s32, s32, s32);
/* Triggers the moby: stores the given value in its pvars and switches it to state 2 if it is not
   already there. */
void turret_trigger_destruction(void *moby, s32 value) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x20) = value;
    moby_change_state((s32) moby, 2, -1);
}
/* localdecomp:end func_L09_003CCB28 */

/* localdecomp:start func_L09_003CCB50 */
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_glint_burst_spawn(void *, s32, f32, f32, f32, f32);
extern void moby_remove(void *);
/* Update of a breakable object: in state 1 waits for a hit of the right kind, in state 2 bursts
   into pieces and deletes itself. */
void breakable_l09_update(u8 *moby) {
    switch (moby[0x20]) {
    case 0:
        break;
    case 1:
        if (damage_queue_get(moby, 0x8010000, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
        moby[0xA8] = 0xFF;
        break;
    case 2:
        moby_glint_burst_spawn(moby, 0x3C, 0.4f, 10.0f, 10.0f, 0.100000009f);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L09_003CCB50 */

/* localdecomp:start func_L09_003CCC00 */
extern float fast_cos(float);
extern float fast_sin(float);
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
            vec_add_ab(&position, (u8 *)moby + 0x10, &position);
            glint_pieces_spawn(moby, &position, 0.0f, 1, 1, &velocity, 0.0f, 1.0f, 3.5f, 0x80402000, 0, 0xB4);
        } while (--remaining);
    }
}
/* localdecomp:end func_L09_003CCC00 */
