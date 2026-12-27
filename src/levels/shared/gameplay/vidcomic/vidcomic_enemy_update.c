#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_enemy_update.h"
#include "structs/enemy.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


typedef struct {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ struct DamageRecord damage_record;
    /* 0x070 */ u8 unk_70[0x20];
    /* 0x090 */ vu0_v4  move;
    /* 0x0A0 */ u8  padA0[0x10];
    /* 0x0B0 */ f32  unk_B0;
    /* 0x0B4 */ f32  gravity;
    /* 0x0B8 */ s32  unk_B8;
    /* 0x0BC */ s32  zone;
    /* 0x0C0 */ s32  cuboid_index;
    /* 0x0C4 */ f32  radius;
    /* 0x0C8 */ u8  light_handle[4];
} VidcomicEnemyVars;

/* localdecomp:start func_L31_003480E0 */
#include "vu0.h"
/* Vidcomic 1 actor state machine (levels 31 and 36). States 6 and 8 read the hero's x as a float (`hero_position_x`, another
 * spelling of `hero_position`) while `vidcomic_target_on_level` gets the position vector: two symbols, so gcse does not share one
 * %hi register across those states (retail rebuilds it there; s0 holds it in states 4, 7 and 9). */


extern f32 hero_position[];
extern f32 hero_position_x[];
extern s32 vidcomic_enemy_anim_blend_frames;
__asm__(".extern D_L31_001DCFFC, 4");
extern f32 vidcomic_enemy_walk_anim_speed;
__asm__(".extern D_L31_001DD000, 4");
extern f32 vidcomic_enemy_standoff_x;
__asm__(".extern D_L31_001DD004, 4");
extern f32 vidcomic_enemy_attack_hit_frame;
__asm__(".extern D_L31_001DD00C, 4");
extern f32 vidcomic_enemy_attack_range_x;
__asm__(".extern D_L31_001DD014, 4");
extern f32 vidcomic_target_height_margin;
__asm__(".extern D_L31_001DD018, 4");
extern f32 vidcomic_enemy_hurt_braking;
__asm__(".extern D_L31_001DD024, 4");
extern f32 vidcomic_enemy_death_braking;
__asm__(".extern D_L31_001DD030, 4");
extern f32 vidcomic_enemy_facing_tolerance;
__asm__(".extern D_L31_001DD03C, 4");
extern f32 vidcomic_enemy_decide_frame;
__asm__(".extern D_L31_001DD040, 4");
extern f32 vidcomic_enemy_gravity;
__asm__(".extern D_L31_001DD044, 4");
extern f32 vidcomic_enemy_walk_braking;
__asm__(".extern D_L31_001DD068, 4");
extern f32 vidcomic_enemy_walk_accel;
__asm__(".extern D_L31_001DD078, 4");
extern f32 vidcomic_enemy_walk_decel;
__asm__(".extern D_L31_001DD07C, 4");
extern f32 vidcomic_enemy_walk_speed_max;
__asm__(".extern D_L31_001DD080, 4");
extern f32 vidcomic_enemy_air_speed_max;
__asm__(".extern D_L31_001DD084, 4");
extern f32 vidcomic_enemy_fall_speed_max;
__asm__(".extern D_L31_001DD088, 4");
extern f32 vidcomic_enemy_walk_anim_min_speed;
__asm__(".extern D_L31_001DD08C, 4");

extern void vidcomic_enemy_init();
extern void vidcomic_l31_enemy_set_state(void *, s32);
extern void vidcomic_enemy_upkeep();
extern s32 moby_state_entered(void *);
extern void moby_play_sound(s32, s32, void *);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern void moby_spawn_death_copy(void *, s32);
extern void light_release(void *);
extern void moby_remove(void *);
extern s32 vidcomic_snap_to_ground(void *, void *, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern s32 vidcomic_target_on_level(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vidcomic_enemy_patrol_x(void *);
extern f32 vidcomic_enemy_goal_x(void *);
extern void vidcomic_steer_towards_x(void *, f32, f32, f32, f32, f32, void *);
extern s32 hero_in_front_within(void *, f32, f32);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);

/* State machine of a vid-comic enemy: it sleeps until triggered, falls and lands, waits, turns,
   patrols within its cuboid, chases the hero along x, attacks, reacts to hits and dies. */
void vidcomic_enemy_update(struct Moby *moby) {
    VidcomicEnemyVars *vars = moby->pvar;

    if (moby->state == 0) {
        vidcomic_enemy_init(moby);
        vidcomic_l31_enemy_set_state(moby, vars->unk_B8 ? 0xA : 3);
    }
    vidcomic_enemy_upkeep(moby);
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) {
            moby_play_sound(0, 0, moby);
        }
        if (moby->anim_flags & 2) {
            vidcomic_l31_enemy_set_state(moby, 8);
        }
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 1.0f, 0.0f, 1);
        if (anim_frame_reached(moby, vidcomic_enemy_attack_hit_frame)) {
            vu0_v4 d;
            vec_sub_ba(&d, hero_position, &moby->position);
            vec_set_length(&d, &d, 1.0f);
            vidcomic_ball_damage(moby, &d, 1, 2, 0, 0, (f32)vars->damage_record.damage, vars->radius);
        }
        break;
    case 0x42:
        if (moby_state_entered(moby)) {
            moby_spawn_death_copy(moby, -1);
            light_release(vars->light_handle);
            moby_remove(moby);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            moby->collision = 0;
            vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_death_braking, 1);
        }
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_death_braking, 1);
        if (moby->anim_flags & 2) {
            vidcomic_l31_enemy_set_state(moby, 0x42);
        }
        break;
    case 3:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, vidcomic_enemy_walk_speed_max, vidcomic_enemy_air_speed_max, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_walk_braking, 1);
        if (vidcomic_snap_to_ground(moby, &moby->position, 1, vars->gravity)) {
            vidcomic_l31_enemy_set_state(moby, 7);
        }
        break;
    case 4:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 1.0f, 0.0f, 1);
        if ((moby->anim_flags & 2) && moby->cur_seq == 7) {
            moby_anim_blend(moby, 1, 0, 1);
            moby->state_time = 0;
        }
        if (moby->cur_seq == 1 && moby->state_time == 1) {
            moby->rotation.z = angle_add(moby->rotation.z, 3.1415927f);
            mat3_from_euler_vu0(moby->matrix, (u8 *)&moby->rotation);
        }
        if (anim_frame_reached(moby, vidcomic_enemy_decide_frame) && moby->cur_seq == 1) {
            if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance) && vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 8);
            } else if (vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 4);
            } else if (point_in_cuboid(&moby->position, vars->cuboid_index, 0)) {
                vidcomic_l31_enemy_set_state(moby, 6);
            } else {
                vidcomic_l31_enemy_set_state(moby, 5);
            }
        }
        break;
    case 5:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 1.0f, 0.0f, 1);
        if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance) && vidcomic_target_on_level(moby, hero_position)) {
            vidcomic_l31_enemy_set_state(moby, 8);
        }
        if (moby->anim_flags & 2) {
            vidcomic_l31_enemy_set_state(moby, 4);
        }
        break;
    /* Patrol: walk towards a target x, picking a new one on each entry. */
    case 6: {
        f32 a;
        if (moby_state_entered(moby)) {
            f32 b;
            if (moby->prev_state == 8) {
                b = hero_position_x[0];
            } else {
                b = vidcomic_enemy_patrol_x(moby);
            }
            vars->unk_B0 = b;
        }
        moby->anim_speed = vidcomic_enemy_walk_anim_speed * fabs_asm(vars->move.x) / vidcomic_enemy_walk_speed_max;
        if (!point_in_cuboid(&moby->position, vars->cuboid_index, 0)) {
            vidcomic_l31_enemy_set_state(moby, 5);
        }
        if (!vidcomic_snap_to_ground(moby, &moby->position, 1, vars->gravity)) {
            vidcomic_l31_enemy_set_state(moby, 3);
        }
        a = vidcomic_enemy_goal_x(moby);
        vidcomic_steer_towards_x(moby, a, vidcomic_enemy_standoff_x, vidcomic_enemy_walk_speed_max, vidcomic_enemy_walk_accel, vidcomic_enemy_walk_decel, &vars->move);
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, vidcomic_enemy_walk_speed_max, vidcomic_enemy_air_speed_max, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_walk_braking, 1);
        if (fabs_asm(vars->move.x) < vidcomic_enemy_walk_anim_min_speed && moby->cur_seq == 6 && a != vars->unk_B0) {
            moby_anim_blend(moby, 1, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        if (vidcomic_enemy_walk_anim_min_speed <= fabs_asm(vars->move.x) && moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        if (moby->cur_seq != 6) {
            moby->anim_speed = 1.0f;
        }
        if (vidcomic_target_on_level(moby, hero_position)) {
            if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance)) {
                vidcomic_l31_enemy_set_state(moby, 8);
            } else {
                vidcomic_l31_enemy_set_state(moby, 4);
            }
        }
        if (fabs_asm(vars->unk_B0 - moby->position.x) < vidcomic_enemy_standoff_x) {
            vidcomic_l31_enemy_set_state(moby, 4);
        }
        break;
    }
    case 7:
        moby_state_entered(moby);
        if (!vidcomic_snap_to_ground(moby, &moby->position, 1, vars->gravity)) {
            vidcomic_l31_enemy_set_state(moby, 3);
        }
        if (moby->anim_flags & 2) {
            if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance) && vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 8);
            } else if (!vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 6);
            } else {
                vidcomic_l31_enemy_set_state(moby, 4);
            }
        }
        break;
    case 8: {
        f32 a;
        moby_state_entered(moby);
        a = vidcomic_enemy_goal_x(moby);
        vidcomic_steer_towards_x(moby, a, vidcomic_enemy_standoff_x, vidcomic_enemy_walk_speed_max, vidcomic_enemy_walk_accel, vidcomic_enemy_walk_decel, &vars->move);
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, vidcomic_enemy_walk_speed_max, vidcomic_enemy_air_speed_max, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_walk_braking, 1);
        moby->anim_speed = vidcomic_enemy_walk_anim_speed * fabs_asm(vars->move.x) / vidcomic_enemy_walk_speed_max;
        if (fabs_asm(vars->move.x) < vidcomic_enemy_walk_anim_min_speed && moby->cur_seq == 6 && a != hero_position_x[0]) {
            moby_anim_blend(moby, 1, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        if (vidcomic_enemy_walk_anim_min_speed <= fabs_asm(vars->move.x) && moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        if (moby->cur_seq != 6) {
            moby->anim_speed = 1.0f;
        }
        if (!vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance)) {
            vidcomic_l31_enemy_set_state(moby, 4);
        }
        if (!vidcomic_target_on_level(moby, hero_position)) {
            vidcomic_l31_enemy_set_state(moby, 6);
        }
        if (hero_in_front_within(moby, vidcomic_enemy_attack_range_x, vidcomic_target_height_margin)) {
            vidcomic_l31_enemy_set_state(moby, 1);
        }
        if (!vidcomic_snap_to_ground(moby, &moby->position, 1, vars->gravity)) {
            vidcomic_l31_enemy_set_state(moby, 3);
        }
        break;
    }
    case 9:
        if (moby_state_entered(moby)) {
            vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_hurt_braking, 1);
        }
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_hurt_braking, 1);
        if (moby->anim_flags & 2) {
            if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance) && vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 8);
            } else if (!vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 6);
            } else {
                vidcomic_l31_enemy_set_state(moby, 4);
            }
        }
        break;
    case 10:
        moby_state_entered(moby);
        if (moby_is_triggered(moby) || point_in_shape_group(hero_position, vars->zone)) {
            vidcomic_l31_enemy_set_state(moby, 8);
        }
        vidcomic_move_with_gravity(moby, &moby->position, &vars->move, vidcomic_enemy_gravity, vars->gravity, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 1.0f, 0.0f, 1);
        break;
    }
}
/* localdecomp:end func_L31_003480E0 */

/* localdecomp:start func_L31_00348BD8 */

typedef struct {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8  pulse[7];
    /* 0x077 */ u8  unk_77;
    /* 0x078 */ u8  pad78[0x90 - 0x78];
    /* 0x090 */ vu0_v4  unk_90;
    /* 0x0A0 */ u8  padA0[4];
    /* 0x0A4 */ s32  timer;
    /* 0x0A8 */ u8  padA8[0xC8 - 0xA8];
    /* 0x0C8 */ u8  light_handle[4];
    /* 0x0CC */ s32  color;
} VidcomicEnemyUpkeepVars;

typedef struct {
    u8 pad0[0xAA];
    s16 unk_AA;
} C_00348BD8;



extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_cos(f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern struct MobyHit *damage_queue_get(void *, u32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vidcomic_push_hero_out(void *, f32, f32);

extern s32 vidcomic_spawner_frame_counter;
extern s32 vidcomic_enemy_glow_color_period;
extern s32 vidcomic_enemy_glow_color_a;
extern s32 vidcomic_enemy_glow_color_b;
extern s32 vidcomic_enemy_glow_size_period;
extern f32 vidcomic_enemy_glow_size_from;
extern f32 vidcomic_enemy_glow_size_to;
extern s32 vidcomic_enemy_glow_off_last_frame;
extern s32 vidcomic_enemy_glow_off_first_frame;
extern f32 vidcomic_enemy_death_knockback;
extern f32 vidcomic_enemy_hurt_knockback;
extern f32 vidcomic_enemy_push_height;
extern f32 vidcomic_enemy_push_width;
extern struct Hero hero;
__asm__(".extern D_L31_001DD050, 4");
__asm__(".extern D_L31_001DD048, 4");
__asm__(".extern D_L31_001DD04C, 4");
__asm__(".extern D_L31_001DD064, 4");
__asm__(".extern D_L31_001DD05C, 4");
__asm__(".extern D_L31_001DD060, 4");
__asm__(".extern D_L31_001DD054, 4");
__asm__(".extern D_L31_001DD058, 4");
__asm__(".extern D_L31_001DD02C, 4");
__asm__(".extern D_L31_001DD020, 4");
__asm__(".extern D_L31_001DD074, 4");
__asm__(".extern D_L31_001DD070, 4");

/* Per-frame upkeep of a vid-comic enemy: hit flash and glow light, damage handling with
   knockback (state 2 when health runs out, else 9), keeping it on the hero's plane and pushing
   the hero out of its body. */
void vidcomic_enemy_upkeep(struct Moby *moby) {
    VidcomicEnemyUpkeepVars *vars = moby->pvar;
    struct MobyHit *hit;
    vu0_v4 knockback;
    vu0_v4 light_pos;
    vu0_v4 body_pos;
    f32 light_size;

    timer_tick(&vars->timer);
    moby_colour_pulse_update(moby, vars->pulse);
    moby_point_position(moby, 1, &light_pos);
    vars->color = colour_lerp(vidcomic_enemy_glow_color_a, vidcomic_enemy_glow_color_b,
        fast_cos((f32)(vidcomic_spawner_frame_counter % vidcomic_enemy_glow_color_period) / (f32)vidcomic_enemy_glow_color_period * 6.2831855f) * 0.5f + 0.5f);
    light_size = lerp(vidcomic_enemy_glow_size_from, vidcomic_enemy_glow_size_to,
        fast_cos((f32)(vidcomic_spawner_frame_counter % vidcomic_enemy_glow_size_period) / (f32)vidcomic_enemy_glow_size_period * 6.2831855f) * 0.5f + 0.5f);
    if (moby->state != 0x42) {
        if (moby->prev_state != 4 || vidcomic_enemy_glow_off_last_frame < moby->state_time || moby->state_time < vidcomic_enemy_glow_off_first_frame) {
            vidcomic_light_update(&light_pos, vars->light_handle, vars->color, light_size, 0.0f);
        }
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->hit = 0xFF;
        if (0.0f < hit->damage && ((C_00348BD8 *)hit->attacker)->unk_AA != 0x1644 && moby->state != 0x42 && moby->state != 2 && vars->timer <= 0) {
            vars->unk_77 = 0xFF;
            vars->damage.health = 0.0f;
            vars->timer = 0xC;
            moby_hit_flash_start_front(moby, vars->pulse);
            moby_play_sound(5, 0, moby);
            if (vars->damage.health <= 0.0f) {
                if (hit->attacker == (C_00348BD8 *)hero.body_moby) {
                    vec_set_length(&knockback, &hit->momentum, vidcomic_enemy_death_knockback);
                    __asm__ __volatile__(
                        "lqc2 $vf1, 0x90(%0)\n"
                        "lqc2 $vf2, 0(%1)\n"
                        "vadd.xyz $vf1, $vf1, $vf2\n"
                        "sqc2 $vf1, 0x90(%0)\n"
                        : : "r"(vars), "r"(&knockback) : "memory");
                }
                vidcomic_l31_enemy_set_state(moby, 2);
            } else {
                if (hit->attacker == (C_00348BD8 *)hero.body_moby) {
                    vec_set_length(&knockback, &hit->momentum, vidcomic_enemy_hurt_knockback);
                    __asm__ __volatile__(
                        "lqc2 $vf1, 0x90(%0)\n"
                        "lqc2 $vf2, 0(%1)\n"
                        "vadd.xyz $vf1, $vf1, $vf2\n"
                        "sqc2 $vf1, 0x90(%0)\n"
                        : : "r"(vars), "r"(&knockback) : "memory");
                }
                vidcomic_l31_enemy_set_state(moby, 9);
            }
        }
    }
    moby->position.y = hero.pos.y;
    if (moby->state_time <= 0xFFFE) {
        moby->state_time++;
    }
    moby_point_position(moby, 4, &body_pos);
    body_pos.z = moby->position.z;
    if (moby->state != 0x42 && moby->state != 2) {
        vidcomic_push_hero_out(&body_pos, vidcomic_enemy_push_height, vidcomic_enemy_push_width);
    }
}
/* localdecomp:end func_L31_00348BD8 */

/* localdecomp:start func_L31_00348EE8 */

typedef struct {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xC];
    /* 0x07C */ s16  unk_7C;
    /* 0x07E */ s16  unk_7E;
    /* 0x080 */ u8  motion[0xB4 - 0x80];
    /* 0x0B4 */ f32  unk_B4;
    /* 0x0B8 */ u8  padB8[0xC4 - 0xB8];
    /* 0x0C4 */ f32  unk_C4;
    /* 0x0C8 */ s32  unk_C8;
    /* 0x0CC */ s32  unk_CC;
} VidcomicEnemyInitVars;


__asm__(".extern D_L31_001DD06C, 4");
__asm__(".extern D_L31_001DD010, 4");
__asm__(".extern D_L31_001DD048, 4");
extern f32 vidcomic_enemy_body_radius_base;
extern f32 vidcomic_enemy_attack_radius_base;
extern void vidcomic_motion_reset(void *, void *);

/* Initialises a vid-comic enemy's variables: default health 2 and damage 1, the motion record,
   and reach values scaled by the moby's size. */
void vidcomic_enemy_init(struct Moby *moby) {
    VidcomicEnemyInitVars *vars = moby->pvar;

    if (vars->damage.max_health <= 0.0f) {
        vars->damage.max_health = 2;
    }
    vars->damage.health = vars->damage.max_health;
    if (vars->damage.damage <= 0.0f) {
        vars->damage.damage = 1;
    }
    vars->unk_7C = 4;
    vars->unk_7E = 15;
    vidcomic_motion_reset(moby, vars->motion);
    vars->unk_B4 = vidcomic_enemy_body_radius_base * moby->scale / ((VidcomicEnemyClass *)moby->pclass)->unk_24;
    vars->unk_C4 = vidcomic_enemy_attack_radius_base * moby->scale / ((VidcomicEnemyClass *)moby->pclass)->unk_24;
    vars->unk_C8 = -1;
    vars->unk_CC = vidcomic_enemy_glow_color_a;
}
/* localdecomp:end func_L31_00348EE8 */
