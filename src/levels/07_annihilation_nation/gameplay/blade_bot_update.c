#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L07_003CC2B0 */
#include "vu0.h"


extern void blade_bot_init(struct Moby *);
extern void blade_bot_common_update(struct Moby *);
extern void blade_bot_set_state(void *, s32);
extern void blade_bot_circle_step(void *);
extern void blade_bot_close_in(void *, f32);
extern void moby_anim_leap(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 blade_bot_pick_attack(void *, s32);
extern void blade_bot_start_approach(void *);
extern void blade_bot_attack_update(void *);
extern void blade_bot_dodge_end(void *);
extern void blade_bot_taunt_end(void *);
extern void blade_bot_hit_joints_low(void *);
extern void blade_bot_hit_joints_high(void *);
extern void blade_bot_hit_blade(void *);
extern s32 blade_bot_can_engage(void *);
extern s32 moby_state_entered(void *);
extern void walker_step_in_place(void *);
extern void walker_turn_towards(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 walker_step_facing_point(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void ninjabot_throw(void *, void *, void *, void *, s32, s32, f32);
extern s32 timer_tick_short(void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 annihilation_moby_base;
extern s32 annihilation_cuboids;
__asm__(".extern D_L07_001DF41C, 16");
__asm__(".extern D_L07_001DF500, 16");

/* Update of a bladed fighting robot. After the common upkeep it runs the state machine: waking,
   taking its place around the target, choosing an attack by distance, lunging, dodging and
   patrolling. */
void blade_bot_update(struct Moby *moby) {
    vu0_v4 throw_dir;
    vu0_v4 throw_pos;
    struct BladeBotVars *vars;
    u8 *cuboid;
    f32 dist, heading;
    s32 spawner;
    s32 attack;

    if (moby->state == 0) blade_bot_init((struct Moby *)moby);
    blade_bot_common_update(moby);
    vars = moby->pvar;

    switch (moby->state) {
    case 1:
        if (vars->target_info.valid == 1) moby_set_state(moby, 5, -1);
        break;
    case 2:
        walker_step_in_place(moby);
        if (enemy_knockback_update(moby, &vars->reaction) & 2) {
            if (moby->prev_state >= 6) blade_bot_set_state(moby, 6);
            else blade_bot_set_state(moby, 5);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) vars->timer = (vars->unk_42C * 5 + 2) / 6;
        if (blade_bot_can_engage(moby)) {
            if (timer_tick_short(&vars->timer)) blade_bot_set_state(moby, 4);
        }
        break;
    case 4:
        spawner = annihilation_moby_base + (vars->moby_index << 8);
        teleport_fade_start(moby, (void *)(spawner + 0x10), (void *)(spawner + 0xF0), 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
        blade_bot_set_state(moby, 5);
        break;
    case 5:
        if (blade_bot_can_engage(moby)) {
            if (vars->cuboid_index != -1) blade_bot_set_state(moby, 0x18);
            else blade_bot_set_state(moby, 6);
        }
        break;
    case 6:
        if (!blade_bot_can_engage(moby)) {
            blade_bot_set_state(moby, 5);
            break;
        }
        if (vars->cuboid_index != -1) {
            blade_bot_set_state(moby, 0x18);
            break;
        }
        attack = blade_bot_pick_attack(moby, 0);
        if (attack != -1) {
            vars->unk_405 = 1;
            vars->attack = attack;
            vars->unk_406 = 0;
            blade_bot_start_approach(moby);
        }
        break;
    case 7:
        blade_bot_close_in(moby, 6.0f);
        break;
    case 8:
        blade_bot_close_in(moby, 10.0f);
        break;
    case 9:
        blade_bot_circle_step(moby);
        if (moby->anim_flags & 2) blade_bot_set_state(moby, 0xA);
        break;
    case 10:
        if (!blade_bot_can_engage(moby)) blade_bot_set_state(moby, 5);
        else blade_bot_close_in(moby, -1.0f);
        break;
    case 11:
        if (moby->anim_flags & 2) blade_bot_set_state(moby, vars->attack + 0xC);
        break;
    case 12:
        if (vars->unk_406 == 0) {
            f32 d12 = moby_anim_frame_number(moby);
            if (d12 >= 14.0f && d12 <= 24.0f) blade_bot_hit_joints_low(moby);
        }
        blade_bot_attack_update(moby);
        break;
    case 13:
        if (vars->unk_406 == 0) {
            f32 d13 = moby_anim_frame_number(moby);
            if (d13 >= 12.0f && d13 <= 20.0f) blade_bot_hit_joints_high(moby);
        }
        blade_bot_attack_update(moby);
        break;
    case 14:
        if (vars->unk_406 == 0) {
            f32 d14 = moby_anim_frame_number(moby);
            if (d14 >= 15.0f && d14 <= 21.0f) blade_bot_hit_blade(moby);
        }
        blade_bot_attack_update(moby);
        break;
    case 15:
        if (vars->unk_406 == 0) {
            f32 d15 = moby_anim_frame_number(moby);
            if (d15 >= 22.0f && d15 <= 26.0f) blade_bot_hit_blade(moby);
        }
        moby_anim_leap(moby, 0xD, 0, 1, moby_anim_frame_number(moby), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        blade_bot_attack_update(moby);
        break;
    case 16:
        vars->unk_430 = 0;
        moby_anim_leap(moby, 0xD, 0, 1, moby_anim_frame_number(moby), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        blade_bot_attack_update(moby);
        break;
    case 17:
        if (anim_frame_reached(moby, 14.0f)) {
            if (moby->prev_seq == 0xE) {
                vu0_v4 *pv = &throw_pos;
                vu0_v4 *pd;
                moby_point_position(moby, 4, pv);
                pd = &throw_dir;
                vec_sub_ab(&throw_dir, &vars->target_info.position, &throw_pos);
                vec_set_length(pd, pd, 0.50000006f);
                ninjabot_throw(moby, pd, pv, &moby->rotation, 1, 0, (f32)vars->damage.damage2);
            }
        }
        blade_bot_attack_update(moby);
        break;
    case 18:
        moby_anim_leap(moby, 8, 1, 1, moby_anim_frame_number(moby), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        blade_bot_dodge_end(moby);
        break;
    case 19:
        moby_anim_leap(moby, 7, 1, -1, moby_anim_frame_number(moby), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        blade_bot_dodge_end(moby);
        break;
    case 20:
        moby_anim_leap(moby, 9, 0, -1, moby_anim_frame_number(moby), 1.5f, 3.0f, 8.0f, 24.0f, 16.0f);
        blade_bot_dodge_end(moby);
        break;
    case 21:
    case 22:
    case 23:
        blade_bot_taunt_end(moby);
        break;
    case 24:
        cuboid = (u8 *)(annihilation_cuboids + (vars->cuboid_index << 7));
        if (vars->target_info.valid != 1) blade_bot_set_state(moby, 5);
        cuboid += 0x30;
        dist = vec_distance_xy(&moby->position, cuboid);
        if (dist <= 1.0f) {
            heading = fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y);
            if (angle_between(moby->rotation.z, heading) < 0.43633232f || moby->prev_seq == 0xE) {
                if (moby->cur_seq != 0xE) moby_anim_blend(moby, 0xE, 0, 0xC);
                if (anim_frame_reached(moby, 14.0f) && moby->prev_seq == 0xE) {
                    vu0_v4 *pv = &throw_pos;
                    vu0_v4 *pd;
                    moby_point_position(moby, 4, pv);
                    pd = &throw_dir;
                    vec_sub_ab(&throw_dir, &vars->target_info.position, &throw_pos);
                    vec_set_length(pd, pd, 0.50000006f);
                    ninjabot_throw(moby, pd, pv, &moby->rotation, 1, 0, 1.0f);
                }
                if (moby->anim_flags & 2) {
                    if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
                }
            } else {
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
                {
                    struct BladeBotTgt *tgt = vars->target_info.target;
                    heading = fast_atan2(tgt->unk_10 - moby->position.x, tgt->unk_14 - moby->position.y);
                }
                walker_turn_towards(moby, heading);
            }
        } else {
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
            walker_step_facing_point(moby, cuboid);
        }
        break;
    default:
        break;
    }
}
/* localdecomp:end func_L07_003CC2B0 */

/* localdecomp:start func_L07_003CCAF0 */
extern void moby_set_class(void *, s32);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void blade_bot_deactivate(struct Moby *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2A0];
    /* 0x2A0 */ u8 unk_2A0;
} BladeBotUpdateSlot;


/* Initializes the bladed robot: sets its class, scales health and damage by the arena mode,
   fills in the walker tuning and resets it. */
void blade_bot_init(struct Moby *moby) {
    BladeBotInitBladeBotVars *vars = (BladeBotInitBladeBotVars *)*(u8 **)&moby->pvar;
    struct BladeBotStats *stats;
    struct BladeBotMove *move;
    s32 health;
    s32 mode;
    f32 scale;

    moby_set_class(moby, 0x1769);
    mode = arena_get_mode();
    stats = &vars->unk_30;
    scale = annihilation_mode_scale(mode);
    health = (f32)vars->unk_34 * scale;
    stats->health = health;
    vars->unk_30 = (f32)(s16)health;
    stats->unk_14 = (f32)vars->unk_44 * scale;
    stats->unk_15 = (f32)vars->unk_45 * scale;
    stats->unk_16 = (f32)vars->unk_46 * scale;
    if (mode == 1) {
        moby_class_change(moby, 0x1D8B, 0x1769);
    }
    move = vars->unk_70;
    stats->unk_28 = 0x14;
    stats->unk_2A = 0xE;
    stats->unk_10 = 1.25f;
    stats->unk_09 = 0;
    stats->unk_0F = 0;
    move->unk_30 = 0.5f;
    move->unk_34 = 0.5f;
    move->unk_3C = 0.15f;
    move->unk_48 = 0xFF;
    move->unk_10 = 2;
    if (vars->unk_40C != -1) {
        move->unk_7B = 0x1A;
        move->unk_11 = 0x12;
        move->unk_78 = 0;
        move->unk_6C = 0;
        move->unk_6D = 0;
        move->unk_12 = 0x12;
        move->unk_79 = 0;
        move->unk_6E = 0;
        move->unk_6F = 0;
    }
    vars->unk_150 = 0.65f;
    vars->unk_154 = 0.15f;
    vars->unk_158 = 0.5f;
    vars->unk_15C = 1.5f;
    vars->unk_160 = 1.48352981f;
    vars->unk_180 = 0.34906584f;
    vars->unk_17C = 0.00392000005f;
    vars->unk_184 = 0.2f;
    walker_set_params(moby, 0.00320000015f, 0.0500000045f, 0.00502654864f, 0.125663713f);
    vars->unk_400 = 0;
    vars->pos = *(vu0_q *)&moby->position;
    vars->unk_290 = *(vu0_q *)&moby->rotation;
    blade_bot_deactivate(moby);
}
/* localdecomp:end func_L07_003CCAF0 */

/* localdecomp:start func_L07_003CCD40 */
/* Respawns the bladed robot at its saved start position if the slot's enable byte is set. */
void blade_bot_respawn(struct Moby *moby,s32 slot) {
    extern void arena_l07_enemy_activate(struct Moby *);
    extern void blade_bot_set_state(void *,s32);
    struct BladeBotVars *vars=moby->pvar;
    struct MobyClass *moby_class;
    if(((BladeBotUpdateSlot *)((s32)vars+slot))->unk_2A0) {
        arena_l07_enemy_activate(moby);
        moby_class=moby->pclass;
        moby->scale=moby_class->scale;
        moby->position=vars->unk_280;
        moby->rotation=vars->unk_290;
        moby->mode_flags&=0xfffd;
        if(vars->moby_index!=-1) {
            blade_bot_set_state(moby,3);
        } else {
            moby->mode_flags&=0xffbe;
            moby->mode_flags|=moby_class->mode_flags&0x1000;
            moby->collision=moby_class->collision;
            blade_bot_set_state(moby,5);
        }
    }
}
/* localdecomp:end func_L07_003CCD40 */

/* localdecomp:start func_L07_003CCDF8 */
void arena_l07_enemy_deactivate();
void blade_bot_set_state(void *, s32);

/* Resets the bladed robot's combat fields and puts it in the inactive state 25. */
void blade_bot_deactivate(struct Moby *moby) {
    struct BladeBotDeactivateVars *vars;

    vars = moby->pvar;
    arena_l07_enemy_deactivate();
    vars->unk_414 = 0;
    vars->unk_406 = 0;
    vars->unk_404 = 0;
    vars->unk_405 = 0;
    vars->unk_407 = 0;
    vars->unk_410 = 0;
    vars->unk_418 = -1;
    blade_bot_set_state(moby, 0x19);
}
/* localdecomp:end func_L07_003CCDF8 */

/* localdecomp:start func_L07_003CCE58 */
/* Returns 1 if the bladed robot is inactive (state 25). */
s32 blade_bot_is_inactive(struct Moby *moby) {
    return (moby->state) == 0x19;
}
/* localdecomp:end func_L07_003CCE58 */

/* localdecomp:start func_L07_003CCE68 */
#include "vu0.h"


extern void attack_queue_leave(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void blade_bot_blades_draw();
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 annihilation_camera[];

/* Per-frame upkeep of the bladed robot: takes hits, explodes when health runs out, updates
   targeting, scrolls the blades and queues their drawing. */
void blade_bot_common_update(struct Moby *moby) {
    struct BladeBotVars *vars;
    f32 blast_pos[4] __attribute__((aligned(16)));
    f32 scroll;

    vars = moby->pvar;
    if (moby->state == 1) {
        return;
    }
    if (moby->state >= 0xC) {
        if (vars->target_info.valid != 1) {
            attack_queue_leave(moby);
            blade_bot_set_state(moby, 5);
        }
    }
    if (enemy_take_hit(moby, &vars->reaction, 0, 0, 0) != 0) {
        vars->unk_407 = 0;
        attack_queue_leave(moby);
    }
    if (vars->damage.health <= 0.0f) {
        *(vu0_q *)blast_pos = *(vu0_q *)&moby->position;
        blast_pos[2] = blast_pos[2] + vars->damage.aim_height;
        explosion_spawn(blast_pos, 0, 0xA, 5, 4, 0xA, 0xF, 0, 0.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        crate_debris_spawn(moby, 0x3FFF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_killed(moby, 0, 3);
        blade_bot_deactivate(moby);
        moby_play_sound(9, 0, moby);
        return;
    }
    if (vars->walker.ground_material == 1 || vars->walker.ground_material == 0xB) {
        qzero(blast_pos);
        damage_queue_add(moby, moby, 0x10000, blast_pos, blast_pos, (f32)vars->damage.max_health);
    } else if (vars->damage.swallowed != 0 || vars->damage.sucked_in != 0 || vars->damage.life_state == 2) {
        moby_killed(moby, 0, 3);
        blade_bot_deactivate(moby);
        return;
    }
    enemy_infection_update(moby, &vars->damage, 0);
    if (vars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->state == 5) {
            enemy_find_target(moby, vars->zone_2B0, 0, 0, 0, 0, 3, 0, 0, 0, vars->scale_2B4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, vars->zone_2B8, 0, 0, 0, 0, 3, 0, 0, 0, vars->scale_2BC, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby->state == 5) {
            enemy_find_target(moby, vars->zone_2B0, 0, 0, 0, 0, 1, 0, 0, 0, vars->scale_2B4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, vars->zone_2B8, 0, 0, 0, 0, 1, 0, 0, 0, vars->scale_2BC, 10.0f, 1.0f);
        }
    }
    scroll = vars->scroll - -0.120000005f;
    vars->scroll = scroll;
    if (scroll < 0.0f) {
        vars->scroll = scroll + 1.0f;
    }
    draw_callback2_add(blade_bot_blades_draw, moby);
    joint_layer_scale_by_flag(moby, 0xA, vars->unk_240, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(annihilation_camera, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003CCE68 */
