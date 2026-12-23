#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C2618 */
extern u8 sound_slots_base[];
extern s32 zapper_init(u8 *);
extern void zapper_die(u8 *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void moby_group_alert_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common per-frame work of the zapper enemy before its state logic: setup, looped sound, hit
   reactions, infection and target search. Returns 1 when the moby should be removed (dead or out
   of the world). */
s32 zapper_common_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_handle;
    u8 *sound;

    if (moby[0x20] == 0) {
        if (zapper_init(moby) != 0) {
            return 1;
        }
    }
    if (pvars[0x3E] == 2) {
        zapper_die(moby);
        return 1;
    }
    if (*(f32 *)(pvars + 0x30) > 0.0f) {
        sound_handle = *(s32 *)(pvars + 0x320);
        if (sound_handle == -1 || *(u8 **)((sound = sound_slots_base + (sound_handle << 7)) + 0xDC) != moby || sound[0xD0] == 0) {
            *(s32 *)(pvars + 0x320) = moby_play_sound(0, 4, moby);
        }
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f) {
        return 1;
    }
    if (*(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f) {
        return 1;
    }
    if (*(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        return 1;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        moby_group_alert_class(moby);
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        zapper_die(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), *(f32 *)(pvars + 0x2C4), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), *(f32 *)(pvars + 0x2CC), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), *(f32 *)(pvars + 0x2C4), 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), *(f32 *)(pvars + 0x2CC), 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L05_003C2618 */

/* localdecomp:start func_L05_003C28C8 */
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern void moby_anim_blend(void *, s32, s32, s32);
extern vu0_v4 collision_hit_point[];

/* Sets up a new zapper enemy: snaps it to the surface under it if flying, fills in its movement,
   health and collision settings and picks its first state. Always returns 0. */
s32 zapper_init(u8 *moby) {
    u8 *pvars;
    vu0_v4 trace_end;
    vu0_v4 trace_start;
    s32 move_flags;

    *(s32 *)(moby + 0x78) = 0x7F107F10;
    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)(pvars + 0x340) = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)(pvars + 0x330) = *(vu0_q *)(moby + 0xF0);
    if (*(s32 *)(pvars + 0x2F4) != 0) {
        *(u16 *)(moby + 0x34) |= 0x100;
        vec_set_length(&trace_end, moby + 0xE0, -2.0f);
        vec_set_length(&trace_start, moby + 0xE0, 0.5f);
        vec_add_ba(&trace_start, &trace_start, moby + 0x10);
        vec_add_ba(&trace_end, &trace_end, moby + 0x10);
        if (coll_line(&trace_start, &trace_end, 0, moby, 0) != 0) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&collision_hit_point[0];
            matrix_align_to_down(moby + 0xC0, &collision_hit_point[2], 0);
        }
    }
    move_flags = *(s32 *)(pvars + 0xA8);
    *(vu0_q *)(pvars + 0x310) = *(vu0_q *)(moby + 0x10);
    *(f32 *)(pvars + 0x190) = 0.5f;
    pvars[0x170] = 0xB;
    pvars[0x1A8] = 3;
    pvars[0x1D7] = 1;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1DB] = 0xFF;
    *(s32 *)(pvars + 0xA8) = move_flags | 1;
    *(f32 *)(pvars + 0x70) = 0.45f;
    *(f32 *)(pvars + 0x74) = 0.1f;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    *(f32 *)(pvars + 0x78) = 1.0f;
    *(f32 *)(pvars + 0x7C) = 60.0f;
    *(f32 *)(pvars + 0x80) = 2.0943952f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(s32 *)(pvars + 0x9C) = 0;
    if (*(s32 *)(pvars + 0x2F4) == 0) {
        *(s32 *)(pvars + 0xA8) = move_flags | 5;
    }
    walker_set_params(moby, 0.0064000003f, 0.100000009f, 0.0100530973f, 0.251327425f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(s16 *)(pvars + 0x34) = 1;
    }
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    *(f32 *)(pvars + 0x40) = 0.75f;
    moby_set_state(moby, 3, 0);
    if (moby[0x43] != 3) {
        moby_anim_blend(moby, 3, 0, 0);
    }
    if (*(s32 *)(pvars + 0x2F0) != -1) {
        moby_set_state(moby, 1, -1);
    }
    return 0;
}
/* localdecomp:end func_L05_003C28C8 */

/* localdecomp:start func_L05_003C2B50 */
extern u8 sound_slots_base[];
extern s32 level_current;
extern s32 machine_gun_enemy_kill_count;
extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");
extern void skill_point_award(s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void moby_killed(void *, s32, s32);

/* Kills the zapper enemy: counts it toward a skill point in level 0x11, stops its sound, throws
   debris and marks it killed. */
void zapper_die(u8 *moby) {
    u8 *pvars;
    s32 sound_handle;
    u8 *sound;

    pvars = *(u8 **)(moby + 0x68);
    if (level_current == 0x11 && (pvars[0x60] != 0 || pvars[0x47] == 0x87)) {
        machine_gun_enemy_kill_count = machine_gun_enemy_kill_count + 1;
        if (machine_gun_enemy_kill_count >= 0x28) {
            skill_point_award(0x13);
        }
    }
    sound_handle = *(s32 *)(pvars + 0x320);
    if (sound_handle != -1) {
        sound = sound_slots_base + (sound_handle << 7);
        if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
            sound_stop(sound_handle);
        }
    }
    *(s32 *)(pvars + 0x320) = -1;
    moby_play_sound(5, 0, moby);
    func_L01_00451FE0(moby, 0x7FFF, triple_beam_aim_offset_from, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L05_003C2B50 */

/* localdecomp:start func_L05_003C2C90 */
typedef int u128_t __attribute__((mode(TI)));
extern void mat3_from_euler_vu0(u8 *a0, u8 *a1);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
/* Respawns the zapper enemy: restores health, saved position and rotation, and returns it to
   state 0. */
void zapper_respawn(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    *(s16 *)(pvars + 408) = 0;
    *(f32 *)(pvars + 48) = *(s16 *)(pvars + 52);
    moby[127] = 0;
    *(u128_t *)(moby + 16) = *(u128_t *)(pvars + 832);
    *(u128_t *)(moby + 240) = *(u128_t *)(pvars + 816);
    mat3_from_euler_vu0(moby + 192, pvars + 816);
    *(s32 *)(moby + 152) = *(s32 *)(*(u8 **)(moby + 36) + 16);
    moby_set_state(moby, 0, 0);
}
/* localdecomp:end func_L05_003C2C90 */

/* localdecomp:start func_L05_003C2D08 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void draw_callback2_add(void *, void *);
extern void zapper_glow_draw(void);
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 camera_position;
__asm__(".extern D_L05_001DEB08, 4");
extern s32 zapper_exhaust_particle_count;
__asm__(".extern D_L05_001DEB0C, 4");
extern f32 zapper_exhaust_position_jitter;
__asm__(".extern D_L05_001DEB18, 4");
extern f32 zapper_exhaust_speed_min;
__asm__(".extern D_L05_001DEB1C, 4");
extern f32 zapper_exhaust_speed_max;
__asm__(".extern D_L05_001DEB50, 8");
extern u8 zapper_exhaust_particle_spec[8];

/* Per-frame upkeep of the zapper enemy: ticks its timers, registers its glow, probes the ground
   when near enough, and spawns exhaust particles along its axis at +0xE0. */
void zapper_effects_update(u8 *moby) {
    u8 *pvars;
    s32 i;
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 offset;
    vu0_v4 m[4];

    pvars = *(u8 **)(moby + 0x68);
    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
    draw_callback2_add(zapper_glow_draw, moby);
    joint_layer_target_scale_by_flag(moby, pvars + 0x240, 2, 1, 2.5f);
    if (moby[0x31] != 0 && vec_distance_squared(&camera_position, moby + 0x10) < 1024.0f) {
        moby_ground_probe(moby);
        moby[0x6F] = 0x1E;
    }
    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    vec_set_length(&offset, moby + 0xE0, 0.6f);
    vec_add_ab(&pos, &pos, &offset);
    for (i = 0; i < zapper_exhaust_particle_count; i++) {
        vec_jitter(&pos, zapper_exhaust_position_jitter);
        vec_set_length(&velocity, moby + 0xE0, rand_range(zapper_exhaust_speed_min, zapper_exhaust_speed_max) * 0.020000001f);
        particle_spawn_type_56(&pos, &velocity, zapper_exhaust_particle_spec, rand_below(2), rand_below(3) - 1);
    }
}
/* localdecomp:end func_L05_003C2D08 */
