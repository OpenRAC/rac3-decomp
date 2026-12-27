#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/enemies/arena_boss_joint_jets_angled.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_enemies.h"
#include "structs/enemies_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L07_003B7408 */
#include "vu0.h"
__asm__(".extern D_L07_001DE480,4");
extern struct ArenaBossJetParams jumping_boss_jet_params __attribute__((section(".sdata")));
/* Sprays three jet particles from a joint of the moby: the direction is the reverse of the
   joint's third axis, turned by angle about its second axis, and the particles start offset
   units along it. */
void arena_boss_joint_jets_angled(struct Moby *moby, s32 joint, f32 offset, f32 angle) {
    extern void moby_joint_matrix(void *,s32,void *);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_jitter(void *,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern void particle_spawn_jet(s32,void *,void *,void *,s32);
    struct ArenaBossJetParams matrix[4],direction,offset_vector,origin,position,velocity;
    struct ArenaBossJetParams *config=&jumping_boss_jet_params;
    s32 i;
    moby_joint_matrix(moby,joint,matrix);
    vec_neg(&direction,&matrix[2]);
    vec_rotate_axis(&direction,&direction,&matrix[1],angle);
    vec_set_length(&direction,&direction,1.0f);
    vec_scale(&offset_vector,&direction,offset);
    vec_add_ab(&origin,&matrix[3],&offset_vector);
    for(i=0;i<3;i++) {
        position.unk_00=origin.unk_00;
        vec_jitter(&position,0.1f);
        vec_scale(&velocity,&direction,rand_range(0.20000001788139343f,0.24000000953674316f));
        particle_spawn_jet(0,&position,&velocity,config,i<2);
        config++;
    }
}
/* localdecomp:end func_L07_003B7408 */

/* localdecomp:start func_L07_003B7548 */
#include "vu0.h"
extern u8 annihilation_camera[];
extern u8 *annihilation_moby_base;
extern s32 zero_vector;
__asm__(".extern D_L07_001D66B0, 16");
extern void arena_boss_init(struct Moby *);
extern void arena_boss_take_damage(struct Moby *);
extern s32 walker_step_in_place(void *);
extern s32 timer_tick_short(void *);
extern void arena_boss_set_state(void *, s32);
extern void arena_boss_leap_to_cuboid(struct Moby *);
extern s32 moby_state_entered(void *);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern void arena_boss_flame_burst(struct Moby *);
extern void cone_wave_spawn(void *, void *, s32, f32);
extern void arena_boss_return_and_attack(struct Moby *);
extern f32 moby_anim_frame_number(void *);
extern void whip_request_hit(s32);
extern void whip_set_state(s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void arena_boss_leap_around_target(struct Moby *);
extern void arena_boss_jets(void *);
extern void arena_boss_face_target(struct Moby *);
extern s32 walker_step_facing_point(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 rand_below(s32);
extern void arena_boss_leap_near_target(struct Moby *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void enemy_group_kill(void *);
extern void arena_boss_run_travel_callback(int, void (*)(void));

/* Per-frame update of a large arena enemy with a three-phase health bar, probably a boss: runs
   setup and damage handling, then its state machine of attacks, leaps and death. */
void arena_boss_update(struct Moby *moby) {
    struct ArenaBossVars *vars;

    if (moby->state == 0) arena_boss_init(moby);
    arena_boss_take_damage(moby);
    vars = moby->pvar;
    switch (moby->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(moby);
        if (timer_tick_short(vars->unk_19E)) arena_boss_set_state(moby, 3);
        break;
    case 3:
        vars->unk_1AE = 1;
        arena_boss_leap_to_cuboid(moby);
        break;
    case 5:
        if (moby_state_entered(moby)) {
            moby->mode_flags |= 0x5000;
            if (vars->timer_29C == 0) {
                ((s32 (*)(s32, void *, s32, s32))sound_stream_queue_add)(16, moby, 0, 100);
                vars->timer_29C = 333;
            }
        }
        if (moby->anim_flags & 2) arena_boss_set_state(moby, 6);
        break;
    case 6:
        if (moby_state_entered(moby)) vars->counter = 0;
        walker_step_in_place(moby);
        vars->layer.target.z = angle_sub(fast_atan2(vars->target_info.position.x - moby->position.x,
                                                          vars->target_info.position.y - moby->position.y),
                                            moby->rotation.z);
        if (moby->prev_seq == 6 && anim_frame_reached(moby, 20.5f)) {
            vu0_v4 pos;
            {
                struct AnnihilationCameraRecord *g = annihilation_camera;
                f32 a;
                vars->counter++;
                g->unk_20 = 0.1f;
                g->unk_28 = 25;
                g->unk_2C = 0;
                g->unk_40 = 0.1f;
                g->unk_48 = 25;
                arena_boss_flame_burst(moby);
                pos = moby->position;
                a = angle_add(moby->rotation.z, vars->layer.rotation.z);
                cone_wave_spawn(moby, &pos, vars->damage.damage, a);
            }
        }
        if (moby->anim_flags & 2) {
            if (vars->unk_296 == 0) {
                if (vars->counter >= 4) arena_boss_set_state(moby, 7);
            } else if (vars->counter >= 5) {
                arena_boss_return_and_attack(moby);
            }
        }
        break;
    case 7:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) arena_boss_return_and_attack(moby);
        break;
    case 8:
        if (moby->prev_seq == 4) {
            f32 d = moby_anim_frame_number(moby);
            if (d >= 30.0f && d <= 50.0f) whip_request_hit(vars->effect_moby);
            if (anim_frame_reached(moby, 20.0f)) whip_set_state(vars->effect_moby, 1, 8);
            if (anim_frame_reached(moby, 45.0f)) {
                class_sound_play(10, 0, moby, 0x1A1F);
                whip_set_state(vars->effect_moby, 2, 8);
            }
        }
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            whip_set_state(vars->effect_moby, 0, 8);
            arena_boss_leap_around_target(moby);
        }
        break;
    case 9:
        if (moby->prev_seq == 5) {
            f32 d = moby_anim_frame_number(moby);
            if (d >= 30.0f && d <= 90.0f) whip_request_hit(vars->effect_moby);
            if (anim_frame_reached(moby, 15.0f) || anim_frame_reached(moby, 55.0f))
                whip_set_state(vars->effect_moby, 1, 8);
            if (anim_frame_reached(moby, 45.0f) || anim_frame_reached(moby, 80.0f)) {
                class_sound_play(10, 0, moby, 0x1A1F);
                whip_set_state(vars->effect_moby, 2, 8);
            }
        }
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            whip_set_state(vars->effect_moby, 0, 8);
            arena_boss_leap_around_target(moby);
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            struct ArenaBossRecord *q = &vars->walker.radius;
            q->unk_38 |= 0x415;
            q->unk_20 = 0.072000004f;
            q->unk_28 = 0.40000004f;
            q->unk_24 = 0.072000004f;
        }
        if (moby->prev_seq == 1 && moby_anim_frame_number(moby) > 5.0f) {
            arena_boss_jets(moby);
            arena_boss_face_target(moby);
            walker_step_facing_point(moby, &vars->point);
        } else {
            walker_step_in_place(moby);
        }
        if (moby->anim_flags & 2) arena_boss_set_state(moby, 11);
        break;
    case 11: {
        vu0_v4 v;
        vu0_v4 *pv;
        f32 t;
        if (moby_state_entered(moby)) vars->distance = vec_distance_xy(&moby->position, &vars->point);
        arena_boss_jets(moby);
        arena_boss_run_travel_callback((s32)moby, vars->unk_290);
        arena_boss_face_target(moby);
        pv = &v;
        *pv = vars->point;
        t = vec_distance_xy(&moby->position, pv);
        v.z += t * 20.0f / vars->distance + 2.0f;
        if (walker_step_facing_point(moby, pv) & 0x80) arena_boss_set_state(moby, 12);
        break;
    }
    case 12:
        arena_boss_run_travel_callback((s32)moby, vars->unk_290);
        if (moby->prev_seq != 3 || moby_anim_frame_number(moby) <= 3.0f) {
            arena_boss_jets(moby);
            arena_boss_face_target(moby);
            walker_step_facing_point(moby, &vars->point);
        } else {
            if (moby_state_entered(moby)) {
                if (vars->next_state != 14) {
                    struct AnnihilationCameraRecord *g = annihilation_camera;
                    g->unk_2C = 0;
                    g->unk_20 = 0.05f;
                    g->unk_28 = 12;
                    g->unk_48 = 12;
                    g->unk_40 = 0.05f;
                }
                arena_boss_flame_burst(moby);
            }
            vars->walker.flags &= ~0x415;
            walker_step_in_place(moby);
        }
        if (moby->anim_flags & 2) {
            if (vars->unk_296 == 0 && (vars->unk_29B & 1)) {
                ((s32 (*)(s32, void *, s32, s32))sound_stream_queue_add)(9, moby, 0, 100);
                vars->unk_29B |= 1;
            }
            arena_boss_set_state(moby, vars->next_state);
        }
        break;
    case 13:
        if (moby_state_entered(moby)) {
            vars->walker.flags &= ~0x415;
            moby->mode_flags &= ~0x5000;
            if (vars->walker.velocity.z > 0.0f) vars->walker.velocity.z = 0.0f;
            if (vars->unk_296 == 1) sound_stream_queue_add(3, annihilation_moby_base + (vars->moby_index << 8), 0, 100);
        }
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) arena_boss_leap_to_cuboid(moby);
        break;
    case 14:
        if (moby_state_entered(moby)) vars->timer_294 = rand_below(100) + 200;
        walker_step_in_place(moby);
        timer_tick_short(&vars->timer_294);
        if (moby->class_byte == 3) {
            arena_boss_leap_near_target(moby);
        } else if (vars->timer_294 == 0) {
            if (moby->class_byte == 2) {
                arena_boss_set_state(moby, 15);
                moby->class_byte = 0;
            } else if (moby->class_byte == 1) {
                arena_boss_set_state(moby, 16);
                moby->class_byte = 0;
            }
        }
        break;
    case 15:
    case 16:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) arena_boss_set_state(moby, 14);
        break;
    /* State 17 is death: recolor, announcer line, burst of debris, then remove the group. */
    case 17:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            ArenaBossDamageBlock saved = *(ArenaBossDamageBlock *)&vars->pulse;
            moby_set_colour(moby, saved.b[4], saved.b[5], saved.b[6]);
            sound_stream_queue_add(7, annihilation_moby_base + (vars->moby_index << 8), 0, 100);
            crate_debris_spawn(moby, 0x3FFF, &zero_vector, 3.0f, 6.0f, 10.0f, 16.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                              255, 180, 0, 0, 35, 0, 3);
            enemy_group_kill(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003B7548 */

/* localdecomp:start func_L07_003B7E40 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);
extern void arena_boss_reset(struct Moby *);
extern void arena_boss_start(void *);

/* One-time setup of the boss: fills in the tuning values and walker speeds in its pvars, stores
   the reset and start callbacks and resets it. */
void arena_boss_init(struct Moby *moby) {
    struct ArenaBossVars *vars = moby->pvar;
    u16 max_health;

    vars->damage.look_distance = 0x14;
    vars->damage.look_height = 0xE;
    vars->damage.aim_height = 1.0f;
    vars->damage.life_state = 3;
    vars->max_health2 = vars->damage.max_health;
    vars->damage.suckable = 0;
    vars->damage.riftable = 0;
    max_health = moby->xp;
    vars->damage.hit_sound = 0;
    vars->walker.radius = 2.5f;
    vars->walker.clearance = 1.2f;
    vars->walker.step_up = 1.2f;
    vars->walker.step_down = 1.2f;
    vars->walker.max_slope = 3.1415927f;
    vars->walker.turn_limit = 0.78539819f;
    vars->walker.gravity = 0.00392f;
    vars->walker.stop_distance = 0.5f;
    vars->max_health = max_health;
    walker_set_params(moby, 0.0028000002f, 0.14000002f, 0.0050265486f, 0.12566371f);
    vars->unk_194 = arena_boss_start;
    vars->unk_198 = arena_boss_reset;
    vars->unk_1AD = 0xFF;
    vars->unk_19C = -1;
    vars->colour = moby_get_colour_packed(moby);
    arena_boss_reset(moby);
}
/* localdecomp:end func_L07_003B7E40 */

/* localdecomp:start func_L07_003B7F80 */
/* Handles the boss's damage each frame: applies hits, moves to the next phase when health falls
   below 65% and then 30%, enters the death state at zero, updates the health display and
   probably the camera focus. */
void arena_boss_take_damage(struct Moby *moby) {
    extern struct MobyHit *damage_queue_get(void *, s32, s32);
    extern f32 moby_hit_damage(void *, void *);
    extern void item_damage_tally_add(void *, s32, f32);
    extern void moby_hit_flash_start_front(void *, void *);
    extern void moby_colour_pulse_update(void *, void *);
    extern void moby_set_colour_packed(void *, s32);
    extern void whip_set_state(s32, s32, s32);
    extern void arena_boss_set_state(void *, s32);
    extern void sound_stream_queue_add(s32, void *, s32, s32);
    extern void enemy_group_kill(void *);
    extern void hud_l01_gauge_show(s32, s32, s32, f32);
    extern void enemy_roster_add(void *, s32);
    extern s32 arena_controller_target_zone(void *);
    extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void arena_boss_drive_joints(struct Moby *);
    extern s32 moby_is_triggered(void *);
    extern s32 rand_below(s32);
    extern void moby_set_triggered(void *, s32);
    extern s32 timer_tick_short(void *);
    extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(void *);
    struct ArenaBossVars *vars;
    struct MobyHit *hit;
    s32 animation;
    f32 damage;
    vars = moby->pvar;
    if (moby->state == 1) return;
    hit = damage_queue_get(moby, -1, 0);
    damage = moby_hit_damage(moby, hit);
    moby->hit = 255;
    if ((moby->mode_flags & 0x4000) && damage > 0.0f) {
        if (hit && hit->attacker && ((struct ArenaBossTakeDamageRecord *)hit->attacker)->oclass == 0x1A1C) damage = 1.0f;
        vars->damage.health -= damage;
        item_damage_tally_add(moby, vars->damage.weapon, damage);
        vars->pulse.to[0] = 255;
        moby_hit_flash_start_front(moby, &vars->pulse);
        if (vars->damage.max_health * 0.1f <= damage) {
            struct Moby *row = (struct Moby *)(annihilation_moby_base + (vars->moby_index << 8));
            if (!row->class_byte) row->class_byte = 2;
        }
    }
    moby_colour_pulse_update(moby, &vars->pulse);
    if (vars->pulse.timer == 0) moby_set_colour_packed(moby, vars->colour);
    if (vars->unk_296 == 0) {
        if (vars->damage.health < vars->damage.max_health * 0.65f) {
            whip_set_state(vars->effect_moby, 0, 8);
            arena_boss_set_state(moby, 13);
            vars->unk_296 = 1;
            {
                struct Moby *row = (struct Moby *)((vars->moby_index << 8) + (s32)annihilation_moby_base);
                vars->damage.health = vars->damage.max_health * 0.65f;
                row->class_byte = 3;
            }
        }
    } else if (vars->unk_296 == 1) {
        if (vars->damage.health < vars->damage.max_health * 0.3f) {
            whip_set_state(vars->effect_moby, 0, 8);
            vars->unk_296 = 2;
            {
                struct Moby *row = (struct Moby *)((vars->moby_index << 8) + (s32)annihilation_moby_base);
                vars->damage.health = vars->damage.max_health * 0.3f;
                row->class_byte = 4;
            }
            sound_stream_queue_add(10, moby, 0, 100);
        }
    }
    if (vars->damage.health <= 0.0f) {
        vars->unk_299 = 0;
        whip_set_state(vars->effect_moby, 0, 8);
        arena_boss_set_state(moby, 17);
        return;
    }
    if (vars->damage.swallowed) {
        enemy_group_kill(moby);
        vars->damage.swallowed = 0;
        return;
    }
    if (vars->damage.sucked_in) {
        enemy_group_kill(moby);
        vars->damage.sucked_in = 0;
        return;
    }
    if (vars->unk_299) {
        if (((struct AnnihilationCamera *)annihilation_camera)->moby != moby && ((struct AnnihilationCamera *)annihilation_camera)->moby == 0) {
            ((struct AnnihilationCamera *)annihilation_camera)->moby = moby;
            ((struct AnnihilationCamera *)annihilation_camera)->count = 0;
        }
    } else if (((struct AnnihilationCamera *)annihilation_camera)->moby == moby) ((struct AnnihilationCamera *)annihilation_camera)->moby = 0;
    hud_l01_gauge_show(3, 2, ((struct AnnihilationCamera *)annihilation_camera)->moby != moby, vars->damage.health / vars->damage.max_health);
    enemy_roster_add(moby, 3);
    animation = arena_controller_target_zone(vars->target);
    enemy_find_target(moby, 0.0f, 0.0f, 1.0f, animation, 0, 0, 0, 0, 1, 0, 0, 0);
    arena_boss_drive_joints(moby);
    if (moby_is_triggered(moby)) {
        if (vars->unk_29E == 0) {
            struct Moby *row = (struct Moby *)(annihilation_moby_base + (vars->moby_index << 8));
            if (!row->class_byte) row->class_byte = 1;
            if (rand_below(2)) sound_stream_queue_add(0, moby, 0, 100);
            else sound_stream_queue_add(1, moby, 0, 100);
            vars->unk_29E = 1000;
        }
        moby_set_triggered(moby, 0);
    }
    timer_tick_short(&vars->timer_29C);
    joint_layer_scale_by_flag(moby, 4, vars->node, 2.5f);
    if (vec_distance_squared(annihilation_camera, &moby->position) < 5625.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 70;
    }
}
/* localdecomp:end func_L07_003B7F80 */

/* localdecomp:start func_L07_003B8448 */
extern void moby_remove(s32 p);
extern void arena_enemy_deactivate(void *);

/* Resets the boss: removes its attached effect moby, clears the camera's pointer to it and puts
   it back in state 1. */
void arena_boss_reset(struct Moby *moby) {
    struct ArenaBossVars *vars;
    s32 effect_moby;
    struct AnnihilationCameraRecord *camera;

    vars = moby->pvar;
    effect_moby = vars->effect_moby;
    if (effect_moby != 0) {
        moby_remove(effect_moby);
        vars->effect_moby = 0;
    }
    vars->pulse.to[0] = 0;
    vars->pulse.to[1] = 0;
    vars->pulse.to[2] = 0;
    camera = annihilation_camera;
    if (camera->unk_144 == moby) {
        camera->unk_144 = 0;
    }
    arena_enemy_deactivate(moby);
    arena_boss_set_state(moby, 1);
}
/* localdecomp:end func_L07_003B8448 */

/* localdecomp:start func_L07_003B84C0 */
extern u8 story_flags[];
extern u8 player_bolts[];
extern s32 whip_spawn(f32, struct Moby *, s32, void *, s32);
/* Starts the boss: scales its health by the hero's maximum health (fixed at 1000 in challenge
   mode), picks its tint, spawns the attached effect moby and enters state 2. */
void arena_boss_start(void *moby_arg) {
    struct Moby *moby = moby_arg;
    extern s32 challenge_mode_active(void);
    extern f32 annihilation_scale_curve(s32);
    extern f32 hero_armor_damage_factor(s32);
    extern void arena_enemy_activate(struct Moby *);
    struct StoryFlag *cached_hero_stats = story_flags;
    struct ArenaBossVars *vars = moby->pvar;
    f32 ratio, health;
    u8 tint;
    vu0_v4 effect_offset;
    if (!cached_hero_stats->unk_83) {
        cached_hero_stats->unk_83 = player_bolts[8];
        cached_hero_stats->unk_D7 = player_bolts[0x40];
    }
    if (challenge_mode_active()) {
        vars->damage.max_health = 1000;
        vars->damage.health = 1000.0f;
        ratio = 1000.0f / (f32)vars->max_health2;
    } else {
        ratio = annihilation_scale_curve(cached_hero_stats->unk_83);
        vars->damage.max_health = (f32)vars->max_health2 * ratio;
        vars->damage.health = (f32)vars->damage.max_health;
    }
    health = ratio * (f32)(s16)vars->max_health;
    if (health > 65535.0f) health = 65535.0f;
    moby->xp = health;
    tint = (u8)(((f32)story_flags[0x83] / hero_armor_damage_factor(story_flags[0xD7])) * 0.125f);
    vars->unk_296 = 0;
    vars->damage.damage = tint;
    vars->damage.damage2 = tint;
    vars->damage.damage3 = tint;
    *(vu0_q *)&effect_offset = 0;
    effect_offset.z = 3.0f;
    vars->effect_moby = whip_spawn(((struct Moby *)vars->target)->position.z, moby, 0, &effect_offset, vars->damage.damage2);
    vars->unk_299 = 0;
    vars->unk_29B = 0;
    vars->timer_29C = 0;
    vars->unk_29E = 0;
    arena_enemy_activate(moby);
    arena_boss_set_state(moby, 2);
}
/* localdecomp:end func_L07_003B84C0 */

/* localdecomp:start func_L07_003B8690 */
/* Starts the animation that goes with the new state, if it is not already playing, and sets the
   boss's state. */
void arena_boss_set_state(void *moby_arg, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    struct Moby *moby=moby_arg;
    switch(state) {
    case 1: break;
    case 2:
        if(moby->cur_seq != 12) moby_anim_blend(moby,12,0,0);
        break;
    case 5:
        if(moby->cur_seq != 9) moby_anim_blend(moby,9,0,3);
        break;
    case 6:
        if(moby->cur_seq != 6) moby_anim_blend(moby,6,0,3);
        break;
    case 7:
        if(moby->cur_seq != 10) moby_anim_blend(moby,10,0,3);
        break;
    case 8:
        if(moby->cur_seq != 4) moby_anim_blend(moby,4,0,3);
        break;
    case 9:
        if(moby->cur_seq != 5) moby_anim_blend(moby,5,0,3);
        break;
    case 10:
        if(moby->cur_seq != 1) moby_anim_blend(moby,1,0,3);
        break;
    case 11:
        if(moby->cur_seq != 2) moby_anim_blend(moby,2,0,3);
        break;
    case 12:
        if(moby->cur_seq != 3) moby_anim_blend(moby,3,0,3);
        break;
    case 13:
        if(moby->cur_seq != 15) moby_anim_blend(moby,15,0,3);
        break;
    case 14:
        if(moby->cur_seq != 12) moby_anim_blend(moby,12,0,3);
        break;
    case 15:
        if(moby->cur_seq != 14) moby_anim_blend(moby,14,0,3);
        break;
    case 16:
        if(moby->cur_seq != 13) moby_anim_blend(moby,13,0,3);
        break;
    case 17:
        if(moby->cur_seq != 16) moby_anim_blend(moby,16,0,3);
        break;
    }
    moby_set_state(moby,state,-1);
}
/* localdecomp:end func_L07_003B8690 */

/* localdecomp:start func_L07_003B8870 */
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Clamps the angle at pvars +0x218 to 80 degrees either way, then drives the joint layer that
   follows it. */
void arena_boss_drive_joints(struct Moby *moby) {
    struct ArenaBossVars *vars = moby->pvar;

    if (vars->layer.target.z > 1.3962634f) {
        vars->layer.target.z = 1.3962634f;
    } else if (vars->layer.target.z < -1.3962634f) {
        vars->layer.target.z = -1.3962634f;
    }
    joint_layer_drive(moby, &vars->layer, 1, 0.0432f, 0.43200005f);
}
/* localdecomp:end func_L07_003B8870 */

/* localdecomp:start func_L07_003B88F0 */
extern u8 *D_L07_001DF41C_sda;
__asm__(".extern D_L07_001DF41C_sda, 4");

extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
} ArenaBossJointJetsAngledLookPoint;


/* Turns the boss's yaw toward a point: the position in its controller row, the target or its
   home point, chosen by the flags at pvars +0x298 and whether it is moving. */
void arena_boss_face_target(struct Moby *moby) {
    struct ArenaBossVars *vars;
    ArenaBossJointJetsAngledLookPoint *look_point;
    u8 *yaw;
    f32 goal_yaw;

    vars = moby->pvar;
    if (vars->flag & 4) {
        look_point = D_L07_001DF41C_sda + (vars->moby_index << 8) + 0x10;
    } else {
        u8 flag = vars->flag;
        if (0.0f < vars->walker.velocity.z) {
            if (flag & 1) {
                look_point = (u8 *)vars->target + 0x10;
            } else {
                look_point = &vars->target_info.position;
            }
        } else {
            if (flag & 2) {
                look_point = (u8 *)vars->target + 0x10;
            } else {
                look_point = &vars->target_info.position;
            }
        }
    }
    yaw = &moby->rotation.z;
    goal_yaw = fast_atan2(*(f32 *)look_point - moby->position.x,
                      look_point->unk_04 - moby->position.y);
    angle_approach(yaw, &vars->walker.turn_speed, 0, goal_yaw, vars->walker.turn_accel,
                  vars->walker.turn_brake, vars->walker.max_turn_speed);
}
/* localdecomp:end func_L07_003B88F0 */

/* localdecomp:start func_L07_003B89C0 */
/* Calls fn if it is set; the first argument is not used. */
void arena_boss_run_travel_callback(int unused, void (*callback)(void)) {
    if (callback)
        callback();
}
/* localdecomp:end func_L07_003B89C0 */

/* localdecomp:start func_L07_003B89E0 */

extern f32 lensq_cc2e8(void *);
extern void vec_set_length(void *, void *, f32);
extern void arena_boss_update_leap_destination(struct Moby *);

/* Sends the boss into its next attack (state 8, or 9 after the first phase). If it is 12 or more
   units from its home point it first leaps to a spot 7 units from home toward its current
   position. */
void arena_boss_return_and_attack(struct Moby *moby) {
    struct ArenaBossVars *vars = moby->pvar;
    vu0_v4 from_home;
    s32 next_state;

    if (vars->unk_29E == 0) {
        ((s32 (*)(s32, void *, s32, s32))sound_stream_queue_add)(8, moby, 0, 100);
        vars->unk_29E = 0x3E8;
    }
    vec_sub_ba(&from_home, &moby->position, &vars->target_info.position);
    from_home.z = 0.0f;
    next_state = 8;
    if (vars->unk_296 != 0) {
        next_state = 9;
    }
    if (lensq_cc2e8(&from_home) < 144.0f) {
        arena_boss_set_state(moby, next_state);
        return;
    }
    vec_set_length(&from_home, &from_home, 7.0f);
    vec_add_ab(&vars->point, &vars->target_info.position, &from_home);
    vars->point.z = ((struct Moby *)vars->target)->position.z;
    vars->next_state = next_state;
    vars->flag = 0;
    vars->unk_290 = arena_boss_update_leap_destination;
    arena_boss_set_state(moby, 10);
}
/* localdecomp:end func_L07_003B89E0 */

/* localdecomp:start func_L07_003B8AE0 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} ArenaBossUpdateLeapDestinationVarsUnk190;


/* Travel callback: recomputes the leap destination 7 units from home toward the boss and adds
   the change in distance to the stored total. */
void arena_boss_update_leap_destination(struct Moby *moby) {
    struct ArenaBossUpdateLeapDestinationVars *vars = moby->pvar;
    vu0_v4 from_home;
    f32 old_distance;
    f32 new_distance;

    old_distance = vec_distance_xy(&moby->position, &vars->unk_270);
    vec_sub_ba(&from_home, &moby->position, &vars->unk_70);
    from_home.z = 0.0f;
    vec_set_length(&from_home, &from_home, 7.0f);
    vec_add_ab(&vars->unk_270, &vars->unk_70, &from_home);
    vars->unk_270.z = ((ArenaBossUpdateLeapDestinationVarsUnk190 *)vars->unk_190)->unk_18;
    new_distance = vec_distance_xy(&moby->position, &vars->unk_270);
    vars->unk_28C += new_distance - old_distance;
}
/* localdecomp:end func_L07_003B8AE0 */

/* localdecomp:start func_L07_003B8BA0 */
extern void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);

/* Leaps to a point 20 units from the target, on the side given by the angle from home to the
   target snapped to 45 degrees; state 6 follows. */
void arena_boss_leap_around_target(struct Moby *moby) {
    struct ArenaBossVars *vars = moby->pvar;
    struct Moby *target = vars->target;
    f32 angle;

    angle = fast_atan2(target->position.x - vars->target_info.position.x,
                      target->position.y - vars->target_info.position.y);
    vec_offset_by_angle_xy(&vars->point.x, (f32 *)((u8 *)vars->target + 0x10),
                      (f32)(s32)(angle / 0.785398f) * 0.785398f, 20.0f);
    vars->unk_290 = 0;
    vars->flag = 0;
    vars->next_state = 6;
    arena_boss_set_state(moby, 10);
}
/* localdecomp:end func_L07_003B8BA0 */

/* localdecomp:start func_L07_003B8C50 */
extern u8 *annihilation_cuboids;

/* Leaps to the position of the cuboid whose index is at pvars +0x284; state 14 follows. After
   the first phase it also queues announcer line 15. */
void arena_boss_leap_to_cuboid(struct Moby *moby) {
    struct ArenaBossVars *vars = moby->pvar;

    if (vars->unk_296 == 1) {
        sound_stream_queue_add(0xF, moby, 0, 0x64);
    }
    vars->unk_299 = 0;
    *(vu0_q *)&vars->point = *(vu0_q *)(&annihilation_cuboids[(vars->unk_284 << 7) + 0x30]);
    vars->flag = 2;
    vars->next_state = 0xE;
    vars->unk_290 = 0;
    arena_boss_set_state(moby, 10);
}
/* localdecomp:end func_L07_003B8C50 */

/* localdecomp:start func_L07_003B8CE0 */

/* Leaps to a point 20 units from the target on the boss's side of it, at the target's height;
   state 5 follows. */
void arena_boss_leap_near_target(struct Moby *moby) {
    struct ArenaBossLeapNearTargetVars *vars = moby->pvar;

    vars->unk_299 = 1;
    vec_sub_ab(&vars->unk_270, &moby->position, vars->unk_190 + 0x10);
    *(s32 *)&vars->unk_270.z = 0;
    vec_set_length(&vars->unk_270, &vars->unk_270, 20.0f);
    vec_add_ba(&vars->unk_270, vars->unk_190 + 0x10, &vars->unk_270);
    vars->unk_298 = 1;
    vars->unk_290 = 0;
    vars->unk_297 = 5;
    arena_boss_set_state(moby, 10);
    moby->class_byte = 0;
}
/* localdecomp:end func_L07_003B8CE0 */

/* localdecomp:start func_L07_003B8D80 */
/* localdecomp:start func_L07_003B8D80 */
extern u8 *particle_texture_lists_l07[];
/* Throws a burst of 120 flame particles in random directions from above the moby. */
void arena_boss_flame_burst(struct Moby *moby) {
    extern void vec_jitter(void *, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern s32 colour_lerp(s32, s32, f32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    vu0_q position, velocity;
    f32 speed, angle, pitch, x, y, z;
    s32 life, color;
    s32 i;
    u8 *particle;
    i = 119;
    do {
        position=*(vu0_q *)&moby->position;
        vec_jitter(&position, 2.0f);
        speed=rand_range(0.10000000894069672f,0.20000001788139343f);
        angle=rand_angle();
        pitch=rand_range(0.0f,0.785398006439209f);
        dir_from_angles(&velocity,speed,angle,pitch);
        vec_jitter(&velocity,0.06000000238418579f);
        life=rand_int(40,80);
        color=colour_lerp(0x808080,0xFFFFFF,rand_range(0.0f,1.0f));
        x=rand_range(210000.0f,315000.0f);
        y=rand_range(630000.0f,1050000.0f);
        z=rand_range(0.0020000000949949026f,0.004000000189989805f);
        particle=particle_spawn_flame(&position,&velocity,life,color,rand_below(2)?3:-3,96,0,x,y,z,0);
        if (particle) {
            u8 value=particle_texture_lists_l07[0x7C][1];
            particle[3]=68;
            particle[2]=value;
        }
    } while (--i >= 0);
}
/* localdecomp:end func_L07_003B8D80 */
/* localdecomp:end func_L07_003B8D80 */

/* localdecomp:start func_L07_003B8F88 */
void arena_boss_joint_jets(void *, s32);

/* Sprays the jet particles from joints 2 and 3. */
void arena_boss_jets(void *moby) {
    arena_boss_joint_jets(moby, 2);
    arena_boss_joint_jets(moby, 3);
}
/* localdecomp:end func_L07_003B8F88 */

/* localdecomp:start func_L07_003B8FC0 */
__asm__(".extern D_L07_001DE4B0,4");
extern struct ArenaBossJetParams arena_boss_jet_params __attribute__((section(".sdata")));
/* Sprays three jet particles from a joint of the moby, back along the joint's third axis tilted
   by 45 degrees. */
void arena_boss_joint_jets(void *moby,s32 joint) {
    extern void moby_joint_matrix(void *,s32,void *);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_jitter(void *,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern void particle_spawn_jet(s32,void *,void *,void *,s32);
    struct ArenaBossJetParams matrix[4],direction,position,velocity;
    struct ArenaBossJetParams *config=&arena_boss_jet_params;
    s32 i;
    f32 speed;
    moby_joint_matrix(moby,joint,matrix);
    vec_neg(&direction,&matrix[2]);
    vec_rotate_axis(&direction,&direction,&matrix[1],0.7853981852531433f);
    vec_set_length(&direction,&direction,1.0f);
    for(i=0;i<3;i++) {
        position.unk_00=matrix[3].unk_00;
        vec_jitter(&position,0.1f);
        speed=rand_range(0.20000001788139343f,0.24000000953674316f);
        vec_scale(&velocity,&direction,speed);
        particle_spawn_jet(0,&position,&velocity,config,i<2);
        config++;
    }
}
/* localdecomp:end func_L07_003B8FC0 */
