#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L05_003C2618 */
extern u8 sound_slots_base[];
extern s32 zapper_init(struct Moby *);
extern void zapper_die(struct Moby *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void moby_group_alert_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common per-frame work of the zapper enemy before its state logic: setup, looped sound, hit
   reactions, infection and target search. Returns 1 when the moby should be removed (dead or out
   of the world). */
s32 zapper_common_update(struct Moby *moby) {
    struct ZapperVars *pvars = moby->pvar;
    s32 sound_handle;
    u8 *sound;

    if (moby->state == 0) {
        if (zapper_init(moby) != 0) {
            return 1;
        }
    }
    if (pvars->damage.life_state == 2) {
        zapper_die(moby);
        return 1;
    }
    if (pvars->damage.health > 0.0f) {
        sound_handle = pvars->sound_handle;
        if (sound_handle == -1 || ((struct SoundSlot *)(sound = sound_slots_base + (sound_handle << 7)))->owner != moby || sound[0xD0] == 0) {
            pvars->sound_handle = moby_play_sound(0, 4, moby);
        }
    }
    if (moby->position.x < 2.0f || moby->position.x > 1021.0f) {
        return 1;
    }
    if (moby->position.y < 2.0f || moby->position.y > 1021.0f) {
        return 1;
    }
    if (moby->position.z < 2.0f || moby->position.z > 1021.0f) {
        return 1;
    }
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
        moby_group_alert_class(moby);
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.swallowed != 0) {
        zapper_die(moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, pvars->position_2C4, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, pvars->position_2CC, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, pvars->position_2C4, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, pvars->position_2CC, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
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
extern void moby_set_state(struct Moby *a0, s32 a1, s32 a2);
extern void moby_anim_blend(void *, s32, s32, s32);
extern vu0_v4 collision_hit_point[];

/* Sets up a new zapper enemy: snaps it to the surface under it if flying, fills in its movement,
   health and collision settings and picks its first state. Always returns 0. */
s32 zapper_init(struct Moby *moby) {
    struct ZapperVars *pvars;
    vu0_v4 trace_end;
    vu0_v4 trace_start;
    s32 move_flags;

    moby->glow_color = 0x7F107F10;
    pvars = moby->pvar;
    pvars->position2 = moby->position;
    pvars->rotation = moby->rotation;
    if (pvars->unk_2F4 != 0) {
        moby->mode_flags |= 0x100;
        vec_set_length(&trace_end, &moby->matrix[2], -2.0f);
        vec_set_length(&trace_start, &moby->matrix[2], 0.5f);
        vec_add_ba(&trace_start, &trace_start, &moby->position);
        vec_add_ba(&trace_end, &trace_end, &moby->position);
        if (coll_line(&trace_start, &trace_end, 0, moby, 0) != 0) {
            moby->position = collision_hit_point[0];
            matrix_align_to_down(moby->matrix, &collision_hit_point[2], 0);
        }
    }
    move_flags = pvars->move_flags;
    pvars->position = moby->position;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.state = 0xB;
    pvars->reaction.behavior = 3;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.finish_frame = 0xFF;
    pvars->move_flags = move_flags | 1;
    pvars->walker_radius = 0.45f;
    pvars->clearance = 0.1f;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    pvars->step_up = 1.0f;
    pvars->step_down = 60.0f;
    pvars->max_slope = 2.0943952f;
    pvars->turn_limit = 0.34906584f;
    pvars->unk_9C = 0;
    if (pvars->unk_2F4 == 0) {
        pvars->move_flags = move_flags | 5;
    }
    walker_set_params(moby, 0.0064000003f, 0.100000009f, 0.0100530973f, 0.251327425f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.health = 1.0f;
        pvars->damage.max_health = 1;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->damage.aim_height = 0.75f;
    moby_set_state(moby, 3, 0);
    if (moby->cur_seq != 3) {
        moby_anim_blend(moby, 3, 0, 0);
    }
    if (pvars->map_path_index != -1) {
        moby_set_state(moby, 1, -1);
    }
    return 0;
}
/* localdecomp:end func_L05_003C28C8 */

/* localdecomp:start func_L05_003C2B50 */
extern s32 level_current;
extern s32 machine_gun_enemy_kill_count;
extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");
extern void skill_point_award(s32);
extern void sound_stop(s32);
extern void crate_debris_spawn(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void moby_killed(void *, s32, s32);

/* Kills the zapper enemy: counts it toward a skill point in level 0x11, stops its sound, throws
   debris and marks it killed. */
void zapper_die(struct Moby *moby) {
    struct ZapperVars *pvars;
    s32 sound_handle;
    struct SoundSlot *sound;

    pvars = moby->pvar;
    if (level_current == 0x11 && (pvars->damage.sucked_in != 0 || pvars->damage.weapon == 0x87)) {
        machine_gun_enemy_kill_count = machine_gun_enemy_kill_count + 1;
        if (machine_gun_enemy_kill_count >= 0x28) {
            skill_point_award(0x13);
        }
    }
    sound_handle = pvars->sound_handle;
    if (sound_handle != -1) {
        sound = sound_slots_base + (sound_handle << 7);
        if (sound->owner == moby && sound->state != 0) {
            sound_stop(sound_handle);
        }
    }
    pvars->sound_handle = -1;
    moby_play_sound(5, 0, moby);
    crate_debris_spawn(moby, 0x7FFF, triple_beam_aim_offset_from, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L05_003C2B50 */

/* localdecomp:start func_L05_003C2C90 */
extern void mat3_from_euler_vu0(u8 *a0, u8 *a1);
/* Respawns the zapper enemy: restores health, saved position and rotation, and returns it to
   state 0. */
void zapper_respawn(struct Moby *moby) {
    struct ZapperVars *pvars = moby->pvar;
    pvars->reaction.flags = 0;
    pvars->damage.health = pvars->damage.max_health;
    moby->unk_7F = 0;
    moby->position = pvars->position2;
    moby->rotation = pvars->rotation;
    mat3_from_euler_vu0(moby->matrix, &pvars->rotation);
    moby->collision = moby->pclass->collision;
    moby_set_state(moby, 0, 0);
}
/* localdecomp:end func_L05_003C2C90 */

/* localdecomp:start func_L05_003C2D08 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void draw_callback2_add(void *, void *);
extern void zapper_glow_draw(void);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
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

/*
 * Per-frame upkeep of the zapper enemy: ticks its timers, registers its glow, probes the ground
 * when near enough, and spawns exhaust particles along its axis.
 */
void zapper_effects_update(struct Moby *moby) {
    struct ZapperVars *pvars;
    s32 i;
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 offset;
    vu0_v4 m[4];

    pvars = moby->pvar;
    timer_tick(&pvars->timer_2D0);
    timer_tick_short(&pvars->timer_2D4);
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
    draw_callback2_add(zapper_glow_draw, moby);
    joint_layer_target_scale_by_flag(moby, pvars->layer, 2, 1, 2.5f);
    if (moby->in_view != 0 && vec_distance_squared(&camera_position, &moby->position) < 1024.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x1E;
    }
    pos = moby->position;
    vec_set_length(&offset, &moby->matrix[2], 0.6f);
    vec_add_ab(&pos, &pos, &offset);
    for (i = 0; i < zapper_exhaust_particle_count; i++) {
        vec_jitter(&pos, zapper_exhaust_position_jitter);
        vec_set_length(&velocity, &moby->matrix[2], rand_range(zapper_exhaust_speed_min, zapper_exhaust_speed_max) * 0.020000001f);
        particle_spawn_type_56(&pos, &velocity, zapper_exhaust_particle_spec, rand_below(2), rand_below(3) - 1);
    }
}
/* localdecomp:end func_L05_003C2D08 */
