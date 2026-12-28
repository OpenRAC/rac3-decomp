#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/weapons/laser_bot_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L07_003C7468 */

/* Update of a walking laser robot. After the common upkeep it runs the state machine: idling or
   following a path, approaching the hero, firing one of its two side beams and patrolling. */
void laser_bot_update(struct Moby *moby) {
    extern u8 *annihilation_moby_base_003C7468;
    extern u8 *annihilation_cuboids;
    extern s32 *map_path_table_annihilation[];
    extern u8 laser_bot_beam_draw_entry[];
    extern u8 laser_bot_both_beams_draw_entry[];
    extern void laser_bot_init(void *);
    extern void laser_bot_common_update(void *);
    extern s32 moby_state_entered(void *);
    extern s32 laser_bot_can_engage(struct Moby *);
    extern s32 timer_tick_short(void *);
    extern void laser_bot_set_state(void *, s32);
    extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, u32, u32);
    extern void laser_bot_choose_start(void *);
    extern void laser_bot_go_idle(struct Moby *);
    extern void laser_bot_engage(struct Moby *);
    extern void laser_bot_start_patrol(void *);
    extern void laser_bot_go_return(void *);
    extern void laser_bot_approach(struct Moby *);
    extern void laser_bot_start_shot(void *);
    extern void laser_bot_end_shot(void *);
    extern void walker_l07_set_path(void *, s32, s32);
    extern s32 walker_follow_path_by_index(void *, s32);
    extern s32 walker_step_in_place(void *);
    extern s32 enemy_knockback_update(void *, void *);
    extern void walker_keep_distance(void *, f32);
    extern void walker_face_movement(void *, struct HeroPositionRecord *, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 dist2_xy(void *, void *);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 angle_between(f32, f32);
    extern void laser_bot_look_at(void *, struct LaserBotLookAtPoint *);
    extern void walker_step_in_place_yaw(void *, f32);
    extern s32 walker_step_facing_point(void *, void *);
    extern s32 arena_enemy_queue_slot(void *);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void laser_bot_aim_beam(void *);
    extern void laser_bot_aim_joint(void *, void *);
    extern void laser_bot_charge_effect(void *);
    extern void laser_beam_advance(void *, void *, f32, f32);
    extern void laser_bot_beam_trace(void *);
    extern void laser_bot_beam_sparks(void *);
    extern void draw_callback2_add(void *, void *);
    extern void laser_bot_spin(void *);
    extern f32 walker_path_fraction(void *);
    extern void path_point_at(void *, void *, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void laser_bot_animate_motion(void *, void *);

    LaserBotOverlayRec *vars;
    vu0_v4 old_pos, path_point;
    f32 range, angle, dist, value;

    if (moby->state == 1)
        return;
    if (!moby->state)
        laser_bot_init(moby);
    laser_bot_common_update(moby);
    vars = moby->pvar;
    old_pos = moby->position;

    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby))
            vars->timer = (vars->unk_4C4 * 5 + 2) / 6;
        if (laser_bot_can_engage(moby) && timer_tick_short(&vars->timer))
            laser_bot_set_state(moby, 3);
        break;
    case 3:
        {
            u8 *spawner = annihilation_moby_base_003C7468 + (vars->moby_index << 8);
            teleport_fade_start(moby, spawner + 0x10, spawner + 0xF0, 0, 2, 3, 37, 37, 0x00FF8040, 0x008F1010);
        }
        vars->unk_440 = moby->position;
        laser_bot_choose_start(moby);
        break;
    case 4:
        if (moby_state_entered(moby))
            walker_l07_set_path(moby, vars->path_index, 2);
        if (laser_bot_can_engage(moby))
            laser_bot_engage(moby);
        else if (walker_follow_path_by_index(moby, vars->path_index))
            laser_bot_set_state(moby, 4);
        break;
    case 5:
        walker_step_in_place(moby);
        if (laser_bot_can_engage(moby))
            laser_bot_engage(moby);
        break;
    case 6:
        if (moby_state_entered(moby))
            walker_l07_set_path(moby, vars->path_index2, 1);
        if (laser_bot_can_engage(moby))
            laser_bot_set_state(moby, 10);
        else if (walker_follow_path_by_index(moby, vars->path_index2))
            laser_bot_go_idle(moby);
        break;
    case 7:
        if (laser_bot_can_engage(moby))
            laser_bot_start_patrol(moby);
        break;
    case 8:
        walker_step_in_place(moby);
        if (enemy_knockback_update(moby, &vars->reaction.pulse.timer) & 2) {
            if (vars->cuboid_index == -1 && vars->path_index3 == -1)
                laser_bot_set_state(moby, 9);
            else
                laser_bot_start_patrol(moby);
        }
        break;
    case 9:
        if (moby_state_entered(moby))
            vars->timer = 250;
        if (laser_bot_can_engage(moby))
            laser_bot_engage(moby);
        else if (timer_tick_short(&vars->timer))
            laser_bot_go_return(moby);
        break;
    case 10:
        if (moby_state_entered(moby))
            walker_l07_set_path(moby, vars->path_index2, 0);
        if (!laser_bot_can_engage(moby))
            laser_bot_set_state(moby, 9);
        else if (walker_follow_path_by_index(moby, vars->path_index2))
            laser_bot_approach(moby);
        break;
    case 11:
        if (moby_state_entered(moby)) {
            LaserBotOverlayRec *walker_params = (LaserBotOverlayRec *)(&vars->walker.radius);
            walker_params->unk_38 |= 0x10;
        }
        range = vars->unk_4CC + (vars->unk_4D0 - vars->unk_4CC) * 0.6000000238418579f;
        walker_keep_distance(moby, vars->unk_4CC + (vars->unk_4D0 - vars->unk_4CC) * 0.5f);
        angle = fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y);
        walker_face_movement(moby, &old_pos, angle);
        laser_bot_look_at(moby, &vars->target_info.position.x);
        if (!laser_bot_can_engage(moby))
            laser_bot_set_state(moby, 9);
        else if (timer_tick_short(vars->pad_4D4)) {
            if (!(dist2_xy(&moby->position, &vars->target_info.position.x) < range * range))
                break;
            goto select;
        }
        break;
    case 12:
        if (!laser_bot_can_engage(moby))
            laser_bot_set_state(moby, 9);
        else {
            if (vars->walker.blocked_frames >= 9)
                vars->unk_4DD = 1;
            if (vars->unk_4DD || (walker_step_facing_point(moby, &vars->unk_440) & 0x80))
                laser_bot_set_state(moby, 13);
        }
        break;
    case 13:
        if (!laser_bot_can_engage(moby)) {
            laser_bot_set_state(moby, 9);
            break;
        }
        angle = fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y);
        walker_step_in_place_yaw(moby, angle);
        dist = vec_distance_xy(&moby->position, &vars->target_info.position.x);
        if (timer_tick_short(vars->pad_4D4) && vars->unk_4CC < dist && dist < vars->unk_4D0) {
            if (angle_between(angle, moby->rotation.z) < 0.4363323152065277f) {
            select:
                vars->unk_460 = arena_enemy_queue_slot(moby);
                if (vars->unk_460 <= 0)
                    laser_bot_start_shot(moby);
            }
        }
        break;
    case 14:
    case 18:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2)
            laser_bot_set_state(moby, moby->state + 1);
        break;
    case 15:
    case 19:
        if (moby_state_entered(moby)) {
            moby_play_sound(2, 0, moby);
            vars->timer = 25;
        }
        walker_step_in_place(moby);
        laser_bot_aim_beam(moby);
        laser_bot_aim_joint(moby, vars->unk_470);
        laser_bot_charge_effect(moby);
        if (timer_tick_short(&vars->timer))
            laser_bot_set_state(moby, moby->state + 1);
        break;
    case 16:
    case 20:
        if (moby_state_entered(moby)) {
            vars->unk_488 = 0;
            vars->timer = 25;
            moby_play_sound(1, 0, moby);
        }
        walker_step_in_place(moby);
        laser_bot_aim_joint(moby, vars->unk_470);
        laser_beam_advance(&vars->unk_488, vars->pad_48C, 0.120000005f, 0.192000002f);
        laser_bot_beam_trace(moby);
        laser_bot_beam_sparks(moby);
        draw_callback2_add(laser_bot_beam_draw_entry, moby);
        if (timer_tick_short(&vars->timer))
            laser_bot_set_state(moby, moby->state + 1);
        break;
    case 17:
    case 21:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2)
            laser_bot_end_shot(moby);
        break;
    case 22:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2)
            laser_bot_approach(moby);
        break;
    case 23:
        if (!laser_bot_can_engage(moby))
            goto fail7;
        else if (walker_step_facing_point(moby, annihilation_cuboids + (vars->cuboid_index << 7) + 0x30) & 0x80)
            laser_bot_set_state(moby, 24);
        break;
    case 24:
        if (moby_state_entered(moby)) {
            vars->unk_488 = 0;
            vars->yaw2 = moby->rotation.z;
        }
        if (!laser_bot_can_engage(moby))
            goto fail7;
        laser_beam_advance(&vars->unk_488, vars->pad_48C, 0.0120000001f, 0.192000002f);
        draw_callback2_add(laser_bot_both_beams_draw_entry, moby);
        walker_step_in_place(moby);
        goto velocity;
    case 25:
        if (moby_state_entered(moby)) {
            {
                LaserBotOverlayRec *walker_params = (LaserBotOverlayRec *)(&vars->walker.radius);
                walker_params->unk_38 |= 0x10;
            }
            walker_l07_set_path(moby, vars->path_index3, 2);
            if (moby->prev_state != moby->state) {
                vars->unk_488 = 0;
                vars->yaw2 = moby->rotation.z;
                if (moby->prev_state != moby->state)
                    moby_play_sound(1, 0, moby);
            }
        }
        if (!laser_bot_can_engage(moby))
            goto fail7;
        laser_beam_advance(&vars->unk_488, vars->pad_48C, 0.0120000001f, 0.192000002f);
        draw_callback2_add(laser_bot_both_beams_draw_entry, moby);
        if (walker_follow_path_by_index(moby, vars->path_index3))
            laser_bot_set_state(moby, 25);
        walker_face_movement(moby, &old_pos, moby->rotation.z);
    velocity:
        laser_bot_spin(moby);
        value = vars->unk_4BC * 0.01745329238474369f;
        vars->unk_3A0 = value;
        vars->unk_320 = -value;
        break;
    fail7:
        laser_bot_set_state(moby, 7);
        break;
    case 26:
        if (moby_state_entered(moby)) {
            {
                LaserBotOverlayRec *walker_params = (LaserBotOverlayRec *)(&vars->walker.radius);
                walker_params->unk_38 |= 0x10;
            }
            walker_l07_set_path(moby, vars->path_index3, 2);
            if (moby->prev_state != moby->state) {
                vars->unk_488 = 0;
                value = walker_path_fraction(moby);
                path_point_at(map_path_table_annihilation[vars->path_index4], vars->unk_470,
                                 value * (f32)*map_path_table_annihilation[vars->path_index4]);
                if (moby->prev_state != moby->state)
                    moby_play_sound(1, 0, moby);
            }
        }
        if (laser_bot_can_engage(moby)) {
            value = walker_path_fraction(moby);
            path_point_at(map_path_table_annihilation[vars->path_index4], &path_point,
                             value * (f32)*map_path_table_annihilation[vars->path_index4]);
            vec3_lerp(vars->unk_470, vars->unk_470, &path_point, 0.1f);
            laser_beam_advance(&vars->unk_488, vars->pad_48C, 0.0120000001f, 0.192000002f);
            laser_bot_beam_trace(moby);
            laser_bot_beam_sparks(moby);
            draw_callback2_add(laser_bot_beam_draw_entry, moby);
            if (walker_follow_path_by_index(moby, vars->path_index3))
                laser_bot_set_state(moby, 26);
            walker_face_movement(moby, &old_pos, moby->rotation.z);
            laser_bot_look_at(moby, vars->unk_470);
            laser_bot_aim_joint(moby, vars->unk_470);
        } else
            laser_bot_set_state(moby, 7);
        break;
    }
    laser_bot_animate_motion(moby, &old_pos);
}
/* localdecomp:end func_L07_003C7468 */

/* localdecomp:start func_L07_003C7E70 */


/* Initializes the laser robot: sets its class, scales health and damage by the arena mode, fills
   in the movement and walker tuning and resets it. */
void laser_bot_init(void *moby_ptr) {
    extern void moby_set_class(void *, s32);
    extern s32 arena_get_mode(void);
    extern f32 annihilation_mode_scale(s32);
    extern void moby_class_change(void *, s32, s32);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern void laser_bot_deactivate(struct Moby *);
    struct Moby *moby = moby_ptr;
    struct LaserBotL07Vars *vars = moby->pvar;
    struct LaserBotStats *stats;
    LaserBotMoveTuning *move;
    LaserBotWalkerTuning *tune;
    s32 mode;
    f32 scale;
    f32 half;
    moby_set_class(moby, 0x19BD);
    stats = &vars->damage;
    mode = arena_get_mode();
    scale = annihilation_mode_scale(mode);
    stats->health = (s32)(vars->damage.max_health * scale);
    vars->damage.health = stats->health;
    stats->unk_14 = (s32)(vars->damage.damage * scale);
    stats->unk_15 = (s32)(vars->damage.damage2 * scale);
    stats->unk_16 = (s32)(vars->damage.damage3 * scale);
    if (mode == 1 || mode == 3) {
        moby_class_change(moby, 0x1D8A, 0x19BD);
    }
    stats->unk_28 = 20;
    stats->unk_2A = 14;
    stats->unk_10 = 1.0f;
    stats->unk_0F = 0;
    stats->unk_09 = 0;
    move = (LaserBotMoveTuning *)&vars->reaction;
    move->unk_3C = 0.15f;
    move->unk_30 = 1.0f;
    move->unk_B0 = 1.0f;
    half = 0.5f;
    move->unk_58 = 0.35f;
    move->unk_48 = 255;
    move->unk_10 = 8;
    move->unk_34 = half;
    move->unk_5C = half;
    move->unk_77 = 1;
    tune = &vars->unk_130[32];
    tune->unk_00 = 0.6f;
    tune->unk_04 = 0.3f;
    tune->unk_EC = 0;
    tune->unk_0C = tune->unk_08 = half;
    tune->unk_10 = 1.5707963705062866f;
    tune->unk_30 = 0.24434609711170197f;
    tune->unk_2C = 0.19600002467632294f;
    tune->unk_34 = 0.2f;
    vars->start_position = moby->position;
    vars->unk_450 = moby->rotation;
    walker_set_params(moby, 0.002400000113993883f, 0.12000000476837158f, 0.005026548635214567f, 0.12566371262073517f);
    laser_bot_deactivate(moby);
}
/* localdecomp:end func_L07_003C7E70 */

/* localdecomp:start func_L07_003C80C0 */

#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 f[4];
} __attribute__((aligned(16))) V_003C80C0;
extern s32 annihilation_frame_counter;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 annihilation_camera[];
/* Per-frame upkeep of the laser robot: takes hits, explodes when health runs out, updates
   targeting and keeps its looping sound playing during states 24 and up. */
void laser_bot_common_update(struct Moby *moby) {
    extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
    extern s32 explosion_spawn(void *, f32,f32,f32,f32,
        s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void crate_debris_spawn(void *,s32,void *,s32,
        f32,f32,f32,f32,f32,f32,f32,f32,s32,s32,s32,s32,s32,s32);
    extern void moby_killed(void *,s32,s32);
    extern void laser_bot_deactivate(struct Moby *);
    extern s32 moby_play_sound(s32,s32,void *);
    extern void damage_queue_add(void *,void *,s32,void *,void *,f32);
    extern s32 enemy_infection_update(void *,void *,s32);
    extern void enemy_roster_add(void *,s32);
    extern void enemy_find_target(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,s32,s32);
    extern void joint_layer_scale_by_flag(void *,s32,void *,f32);
    extern f32 vec_distance_squared(void *,void *);
    extern void moby_ground_probe(void *);
    extern void sound_stop(s32);
    V_003C80C0 blast_pos;
    s32 sound;
    f32 volume;
    struct LaserBotL07Vars *vars = moby->pvar;
    if (enemy_take_hit(moby,&vars->reaction,0,0,0)) vars->walker_flags &= ~0x10;
    if (vars->damage.health <= 0.0f) {
        *(vu0_q *)&blast_pos = *(vu0_q *)&moby->position;
        blast_pos.f[2] += vars->damage.aim_height;
        explosion_spawn(&blast_pos,0.5f,0.0f,0.0f,2.0f,0,10,5,4,10,15,0,
            0,0,0,0,0,1,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0);
        crate_debris_spawn(moby,0x7FFF,zero_vector,0xFF,
            3.0f,6.0f,3.0f,6.0f,-1.0f,-1.0f,1.0f,1.0f,180,0,0,35,0,3);
        moby_killed(moby,0,3);
        laser_bot_deactivate(moby);
        moby_play_sound(8,0,moby);
        return;
    }
    if (vars->ground_material==1 || vars->ground_material==11) {
        qzero(&blast_pos);
        damage_queue_add(moby,moby,0x10000,&blast_pos,&blast_pos,(f32)vars->damage.max_health);
    } else if (vars->damage.swallowed || vars->damage.sucked_in || vars->damage.life_state==2) {
        moby_killed(moby,0,3);
        laser_bot_deactivate(moby);
        return;
    }
    enemy_infection_update(moby,&vars->damage,0);
    if (vars->damage.infected) {
        enemy_roster_add(moby,5);
        if ((annihilation_frame_counter&15)==(((s32)moby>>8)&15)) {
            enemy_find_target(moby,(moby->state>=8 ? vars->unk_498 : vars->unk_490),0,0,0,0,3,0,
                ((u8)moby->state>=8 ? vars->unk_49C : vars->unk_494),10.0f,1.0f,0,0);
        }
    } else {
        enemy_roster_add(moby,3);
        if ((annihilation_frame_counter&15)==(((s32)moby>>8)&15)) {
            enemy_find_target(moby,(moby->state>=8 ? vars->unk_498 : vars->unk_490),0,0,0,0,1,0,
                (moby->state>=8 ? vars->unk_49C : vars->unk_494),10.0f,1.0f,0,0);
        }
    }
    joint_layer_scale_by_flag(moby,8,vars->node,2.5f);
    if (moby->in_view && vec_distance_squared(annihilation_camera,&moby->position)<576.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 22;
    }
    if (moby->state >= 24) {
        if (vars->unk_4D8==-1) vars->unk_4D8 = moby_play_sound(11,4,moby);
    } else {
        if (vars->unk_4D8!=-1) {
            sound_stop(vars->unk_4D8);
            vars->unk_4D8=-1;
        }
    }
}
/* localdecomp:end func_L07_003C80C0 */

/* localdecomp:start func_L07_003C84F8 */
#include "vu0.h"
/* Turns the frame's movement from point into a rotation that is accumulated in the private data,
   probably to roll its wheels or legs, then drives three joint layers. */
void laser_bot_animate_motion(struct Moby *moby, void *old_pos) {
    extern f32 vec3_dot(f32 *, f32 *);
    extern f32 angle_wrap_front(f32);
    extern void quat_from_axis_rotation(void *, s32, f32);
    extern void quat_multiply(void *, void *, void *);
    extern void joint_layer_drive(void *, void *, s32, f32, f32);
    vu0_v4 movement;
    vu0_v4 rotation;
    struct LaserBotL07Vars *vars = moby->pvar;
    vec_sub_ba(&movement, &moby->position, old_pos);
    {
        f32 angle = vec3_dot((f32 *)&movement, &moby->matrix[0].x);
        angle = angle_wrap_front(angle / 0.3f);
        quat_from_axis_rotation(&rotation, 1, angle);
    }
    quat_multiply(vars->unk_3D0, vars->unk_3D0, &rotation);
    joint_layer_drive(moby, &vars->layer_240, 6, 0.014400000683963299f, 0.4320000410079956f);
    joint_layer_drive(moby, &vars->layer_2C0, 3, 0.0432f, 0.4320000410079956f);
    joint_layer_drive(moby, &vars->layer_340, 4, 0.0432f, 0.4320000410079956f);
}
/* localdecomp:end func_L07_003C84F8 */

/* localdecomp:start func_L07_003C8608 */
typedef struct {
    /* 0x000 */ u8 pad[0x480];
    /* 0x480 */ u8 enabled[0x40];
} LaserBotRespawnVars;
/* Respawns the laser robot at its saved start position if the slot's enable byte is set, and
   puts it back into its starting state. */
void laser_bot_respawn(struct Moby *moby, s32 slot) {
    extern void arena_l07_enemy_activate(void *);
    extern void fill_words(void *, s32, s32);
    extern void joint_layer_hook(void *, s32, void *);
    extern void laser_bot_set_state(void *, s32);
    extern void laser_bot_choose_start(void *arg0);
    struct ArenaL07Vars *vars = moby->pvar;
    if (((LaserBotRespawnVars *)vars)->enabled[slot]) {
        u8 *effect_block = &vars->unk_3B0[16];
        arena_l07_enemy_activate(moby);
        moby->position = vars->unk_440;
        moby->rotation = vars->unk_450;
        fill_words(effect_block, 0, 0x40);
        joint_layer_hook(moby, 5, effect_block);
        vars->unk_4D4 = 0;
        vars->unk_4DD = 0;
        if (vars->unk_4C0 != -1) {
            laser_bot_set_state(moby, 2);
        } else {
            moby->mode_flags = (moby->mode_flags & 0xFFBE) | 0x1000;
            moby->collision = moby->pclass->collision;
            laser_bot_choose_start(moby);
        }
    }
}
/* localdecomp:end func_L07_003C8608 */

/* localdecomp:start func_L07_003C86D0 */
extern void moby_remove_joint_layer(void *, void *);
extern void arena_enemy_queue_leave(void *);
extern void arena_l07_enemy_deactivate(void *);
extern void laser_bot_set_state(void *, s32);

/* Deactivates the laser robot, leaving it in state 1. */
void laser_bot_deactivate(struct Moby *moby) {
    moby_remove_joint_layer(moby, (s8 *)moby->pvar + 0x3C0);
    arena_enemy_queue_leave(moby);
    arena_l07_enemy_deactivate(moby);
    laser_bot_set_state(moby, 1);
}
/* localdecomp:end func_L07_003C86D0 */

/* localdecomp:start func_L07_003C8718 */
/* Changes the laser robot's state, blending to the animation that goes with the new state. */
void laser_bot_set_state(void *moby_ptr, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    struct Moby *moby = moby_ptr;
    switch (state) {
    case 1: case 2: case 3:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 0);
        break;
    case 4:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 5:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 6:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 9:
        if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 7);
        break;
    case 13:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 14:
        if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 7);
        break;
    case 15:
        if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 7);
        break;
    case 16:
        if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 7);
        break;
    case 17:
        if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 7);
        break;
    case 18:
        if (moby->cur_seq != 9) moby_anim_blend(moby, 9, 0, 7);
        break;
    case 19:
        if (moby->cur_seq != 10) moby_anim_blend(moby, 10, 0, 7);
        break;
    case 20:
        if (moby->cur_seq != 11) moby_anim_blend(moby, 11, 0, 7);
        break;
    case 21:
        if (moby->cur_seq != 12) moby_anim_blend(moby, 12, 0, 7);
        break;
    case 22:
        if (moby->cur_seq != 14) moby_anim_blend(moby, 14, 0, 7);
        break;
    case 7: case 10: case 11: case 12: case 23:
        if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    case 24: case 25:
        if (moby->cur_seq != 13) moby_anim_blend(moby, 13, 0, 7);
        moby->anim_speed = 0.15f;
        break;
    case 26:
        if (moby->cur_seq != 11) moby_anim_blend(moby, 11, 0, 25);
        break;
    case 8: break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003C8718 */

/* localdecomp:start func_L07_003C8960 */
extern s32 annihilation_moby_base;
s32 arena_enemy_is_done();
s32 arena_group_is_done();

/* Returns 1 if the robot may engage: its walker flag at 0x144 is 1, the optional mobys or groups
   it waits for allow it, and (when it has both patrol paths) byte 0x31 of the moby is set. */
s32 laser_bot_can_engage(struct Moby *moby) {
    struct ArenaL07Vars *vars;
    s32 link;

    vars = moby->pvar;
    if (vars->target_info.valid != 1) {
        return 0;
    }
    link = vars->link_4A0;
    if (link != -1) {
        if (arena_enemy_is_done(annihilation_moby_base + (link << 8)) == 0) {
            return 0;
        }
    }
    link = vars->link_4A4;
    if (link != -1) {
        if (arena_group_is_done() == 0) {
            return 0;
        }
    }
    if (vars->unk_4B8 != -1 && vars->unk_4B0 != -1) {
        if (*(&moby->in_view) == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003C8960 */

/* localdecomp:start func_L07_003C8A10 */
s32 laser_bot_can_engage(struct Moby *);
void laser_bot_set_state(void *, s32);
void laser_bot_go_idle(struct Moby *);
void laser_bot_engage(struct Moby *);

/* Picks the state to start from: state 7 if it has either route at 0x4B0 or 0x4B8, otherwise
   chase or idle depending on whether it can engage. */
void laser_bot_choose_start(struct Moby *moby) {
    struct ArenaL07Vars *vars = moby->pvar;

    if (vars->unk_4B8 == -1 && vars->unk_4B0 == -1) {
        if (laser_bot_can_engage(moby)) {
            laser_bot_engage(moby);
        } else {
            laser_bot_go_idle(moby);
        }
    } else {
        laser_bot_set_state(moby, 7);
    }
}
/* localdecomp:end func_L07_003C8A10 */

/* localdecomp:start func_L07_003C8A88 */
void laser_bot_set_state(void *, s32);

/* Goes idle: state 4 if it has an idle path, state 5 otherwise. */
void laser_bot_go_idle(struct Moby *moby) {
    if ((((struct LaserBotEngageVars *)moby->pvar)->unk_4A8) != -1) {
        laser_bot_set_state(moby, 4);
        return;
    }
    laser_bot_set_state(moby, 0x5);
}
/* localdecomp:end func_L07_003C8A88 */

/* localdecomp:start func_L07_003C8AD0 */
void laser_bot_set_state(void *, s32);
void laser_bot_go_idle_003C8AD0(void *, void *);

/* Goes to state 6 if it has a combat path, otherwise goes idle. */
void laser_bot_go_return(struct Moby *moby) {
    if ((((struct LaserBotEngageVars *)moby->pvar)->unk_4AC) != -1) {
        laser_bot_set_state(moby, 0x6);
        return;
    }
    laser_bot_go_idle_003C8AD0(moby, moby);
}
/* localdecomp:end func_L07_003C8AD0 */

/* localdecomp:start func_L07_003C8B18 */
void laser_bot_set_state(void *, s32);
void laser_bot_approach(struct Moby *, void *);

/* Starts engaging: state 10 if it has a combat path, otherwise straight to the attack choice. */
void laser_bot_engage(struct Moby *moby) {
    if ((((struct LaserBotEngageVars *)moby->pvar)->unk_4AC) != -1) {
        laser_bot_set_state(moby, 0xA);
        return;
    }
    laser_bot_approach(moby, moby);
}
/* localdecomp:end func_L07_003C8B18 */

/* localdecomp:start func_L07_003C8B60 */
/* Enters the attack approach: state 12 if byte 0x4D6 is set, otherwise state 11. The second
   argument is not used. */
void laser_bot_approach(struct Moby *moby, void *unused) {
    struct LaserBotApproachVars *vars = moby->pvar;

    if (vars->unk_4D6 != 0) {
        laser_bot_set_state(moby, 0xC);
        return;
    }
    laser_bot_set_state(moby, 0xB);
}
/* localdecomp:end func_L07_003C8B60 */

/* localdecomp:start func_L07_003C8BA0 */
/* Picks the side to fire from by which side of the robot the target is on, then starts that
   side's attack (state 14 or 18). */
void laser_bot_start_shot(struct Moby *moby)
{
    extern f32 vec3_dot(f32 *, f32 *);
    vu0_v4 to_robot;
    struct LaserBotVars *vars = moby->pvar;
    vars->active = 0;
    __asm__ (
        "lqc2 $vf1, 0x130(%1)\n"
        "lqc2 $vf2, 0x10(%2)\n"
        "vsub.xyz $vf2, $vf2, $vf1\n"
        "sqc2 $vf2, %0\n"
        : "=m" (to_robot) : "r" (vars), "r" (moby) : "vf1", "vf2", "memory");
    if (vec3_dot(&to_robot.x, &moby->matrix[1].x) >= 0.0f) {
        vars->joint = 1;
        laser_bot_set_state(moby, 0x12);
    } else {
        vars->joint = 0;
        laser_bot_set_state(moby, 0xE);
    }
}
/* localdecomp:end func_L07_003C8BA0 */

/* localdecomp:start func_L07_003C8C30 */
void arena_enemy_queue_leave(void *);
void laser_bot_set_state(void *, s32);
void laser_bot_approach_003C8C30(void *) __asm__("func_L07_003C8B60");

/* Finishes a shot: sets the cooldown and, if the beam hit the hero, goes to state 22, otherwise
   back to approaching. */
void laser_bot_end_shot(struct Moby *moby) {
    struct LaserBotVars *vars = moby->pvar;

    arena_enemy_queue_leave(moby);
    vars->state = 0x25;
    if (vars->active != 0) {
        laser_bot_set_state(moby, 0x16);
    } else {
        laser_bot_approach_003C8C30(moby);
    }
}
/* localdecomp:end func_L07_003C8C30 */

/* localdecomp:start func_L07_003C8C90 */
void laser_bot_set_state(void *, s32);

/* Chooses the patrol state from the robot's routes: state 23 for the route at 0x4B8, state 26 or
   25 for the path at 0x4B0 (26 when there is also a path at 0x4B4). */
void laser_bot_start_patrol(struct Moby *moby)
{
    struct LaserBotVars *vars = moby->pvar;

    if (vars->unk_4B8 != -1) {
        laser_bot_set_state(moby, 0x17);
        return;
    }
    if (vars->unk_4B0 == vars->unk_4B8) {
        return;
    }
    if (vars->unk_4B4 != vars->unk_4B8) {
        vars->joint = 1;
        laser_bot_set_state(moby, 0x1A);
    } else {
        laser_bot_set_state(moby, 0x19);
    }
}
/* localdecomp:end func_L07_003C8C90 */

/* localdecomp:start func_L07_003C8CF8 */
extern void vec_set_length(void *, void *, f32);
extern void walker_step_facing_point(f32 *, f32 *);

/* Walks the moby toward the point at the given distance from its target, along the line from the
   target to the moby. */
void walker_keep_distance(struct Moby *moby, f32 distance) {
    Vec4f goal __attribute__((aligned(16)));
    struct WalkerKeepDistanceVars *vars = moby->pvar;
    vec_sub_ab(&goal, &moby->position, &vars->target_info.position);
    vec_set_length(&goal, &goal, distance);
    vec_add_ab(&goal, &vars->target_info.position, &goal);
    walker_step_facing_point((f32 *)moby, (f32 *)&goal);
}
/* localdecomp:end func_L07_003C8CF8 */

/* localdecomp:start func_L07_003C8D60 */
extern vu0_v4 annihilation_collision_hit_position;
/* Picks the aim point of the current side's beam: toward the target, limited to the robot's
   range and to 15 degrees of turn from the joint's facing, and stores it at 0x470 of the private
   data. */
void laser_bot_aim_beam(struct Moby *moby) {
    extern void moby_pose_chain(void *, s32, s32 *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    vu0_v4 joint_matrix[4] __attribute__((aligned(16)));
    vu0_v4 muzzle __attribute__((aligned(16)));
    vu0_v4 forward __attribute__((aligned(16)));
    vu0_v4 destination __attribute__((aligned(16)));
    vu0_v4 delta __attribute__((aligned(16)));
    vu0_v4 endpoint __attribute__((aligned(16)));
    s32 joint;
    struct LaserBotVars *vars=moby->pvar;
    f32 scale=moby->scale*0.0009765625f;
    f32 distance, target_angle, facing, turn_step;
    joint=vars->joint+3;
    moby_pose_chain(moby,1,&joint,joint_matrix);
    vec_scale(&muzzle,&joint_matrix[3],scale);
    vec_rotate_by_matrix(&muzzle,&muzzle,moby->matrix);
    vec_add_ab(&muzzle,&muzzle,&moby->position);
    distance=vec_distance_xy(&muzzle,&vars->target_info.position);
    if(distance>vars->distance_4D0) distance=vars->distance_4D0;
    else if(distance<vars->distance_4CC) distance=vars->distance_4CC;
    target_angle=fast_atan2(vars->target_info.position.x-muzzle.x,vars->target_info.position.y-muzzle.y);
    vec_rotate_by_matrix(&forward,&joint_matrix[1],moby->matrix);
    facing=fast_atan2(forward.x,forward.y);
    if(vars->joint==1) facing=angle_add(facing,3.1415927f);
    turn_step=angle_sub(target_angle,facing);
    if(turn_step>(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) turn_step=DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
    else if(turn_step<-(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) turn_step=-(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
    target_angle=angle_add(facing,turn_step);
    destination.x=fast_cos(target_angle)*(distance+1.0f);
    destination.y=fast_sin(target_angle)*(distance+1.0f);
    destination.z=0;
    vec_add_ab(&destination,&muzzle,&destination);
    {
        f32 z=vars->target_info.position.z-0.3f;
#ifdef VERSION_KR
        z = muzzle.z < z ? muzzle.z : z;
#else
        if(muzzle.z<z) z=muzzle.z;
#endif
        destination.z=z;
    }
    vec_sub_ab(&delta,&destination,&muzzle);
    vec_set_length(&delta,&delta,20.0f);
    vec_add_ab(&endpoint,&muzzle,&delta);
    if(coll_line(&muzzle,&endpoint,2,0,0)) {
        *(vu0_v4 *)&vars->unk_470=annihilation_collision_hit_position;
    }else {
        *(vu0_v4 *)&vars->unk_470=endpoint;
    }
}
/* localdecomp:end func_L07_003C8D60 */

/* localdecomp:start func_L07_003C8FF8 */
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

/* If the moby moved since old_pos, turns the angle at 0xF8 toward the direction of travel,
   facing backwards rather than turning more than 90 degrees. */
void walker_face_movement(struct Moby *moby, struct HeroPositionRecord *old_pos, f32 yaw) {
    struct WalkerFaceMovementVars *vars = moby->pvar;

    if (dist2_xy(old_pos, &moby->position) > 0.0001f) {
        f32 heading = fast_atan2(moby->position.x - *(f32 *)old_pos,
                              moby->position.y - old_pos->unk_00.y);

        if (angle_between(yaw, heading) > DEG_TO_RAD(90.0f)) {
            heading = angle_add(heading, 3.1415927f);
        }
        angle_approach(&moby->rotation.z, vars->rate, 0, heading, vars->accel,
                      vars->top, vars->mode);
    }
}
/* localdecomp:end func_L07_003C8FF8 */

/* localdecomp:start func_L07_003C90F8 */
extern f32 angle_sub(f32, f32);

/* Advances the spin angle at 0x4C8 by 0.063 radians per frame and writes its offset from the yaw
   into two joint angles. */
void laser_bot_spin(struct Moby *moby) {
    struct LaserBot2Vars *vars = moby->pvar;
    f32 angle = angle_add(vars->unk_4C8, 0.06283186f);

    vars->unk_4C8 = angle;
    angle = angle_sub(angle, moby->rotation.z);
    vars->unk_288 = angle;
    vars->unk_2A8 = angle;
}
/* localdecomp:end func_L07_003C90F8 */

/* localdecomp:start func_L07_003C9150 */

/* Turns a joint (angle at 0x2A8) toward the point, relative to the moby's yaw. */
void laser_bot_look_at(struct Moby *moby, struct LaserBotLookAtPoint *point) {
    struct LaserBot2Vars *vars = moby->pvar;
    f32 heading = fast_atan2(point->unk_00 - moby->position.x,
                          point->unk_04 - moby->position.y);
    vars->unk_2A8 = angle_sub(heading, moby->rotation.z);
}
/* localdecomp:end func_L07_003C9150 */

/* localdecomp:start func_L07_003C91A8 */
extern void moby_point_position(struct Moby *a, s32 b, f32 *out);
extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_wrap_front(f32 a);

typedef struct {
    /* 0x000 */ u8 pad_00[0x328];
    /* 0x328 */ f32 angle;
} LaserBotUpdateData;

typedef struct {
    /* 0x000 */ u8 pad_00[0x328];
    /* 0x328 */ f32 angle;
} LaserBotUpdateDataView;


/* Turns the current side's gun joint toward the point, limited to 50 degrees either way. */
void laser_bot_aim_joint(struct Moby *moby, f32 *point) {
    struct LaserBotVars *vars;
    LaserBotUpdateData *q1;
    LaserBotUpdateDataView *q2;
    f32 joint_pos[4];
    f32 angle;

    vars = moby->pvar;
    moby_point_position(moby, vars->joint + 3, joint_pos);
    angle = fast_atan2(point[0] - joint_pos[0], point[1] - joint_pos[1]);
    angle = angle_wrap_front((angle - vars->unk_288) - moby->rotation.z);
    q1 = (u8 *)vars + vars->joint * 128;
    q1->angle = angle;
    q2 = (u8 *)vars + vars->joint * 128;
    angle = q2->angle;
    if (angle > DEG_TO_RAD(50.0f)) {
        q2->angle = DEG_TO_RAD(50.0f);
    } else if (angle < -DEG_TO_RAD(50.0f)) {
        q2->angle = -DEG_TO_RAD(50.0f);
    }
}
/* localdecomp:end func_L07_003C91A8 */
