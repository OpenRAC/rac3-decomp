#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_spawn_death_copy.h"
#include "pvars/shared_moby.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A4280 */

extern s32 D_L31_001DE910;
__asm__(".extern D_L31_001DE910, 4");
extern s32 death_copy_default_frames;
__asm__(".extern D_L31_001DE930, 4");
extern struct Moby *moby_spawn(s32, s32);
extern void moby_set_class(void *, s32);
extern void moby_follow_parent(void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void moby_anim_keys(void *);
extern void moby_anim_advance(void *);
extern void class_sound_play(s32, s32, void *, s32);

/* Spawns a class 0x1A94 copy of a moby, with the same model, position, size and animation pose,
   that remembers the original and lasts for duration frames (a default when -1). Probably the
   fading body left when an enemy dies. */
s32 moby_spawn_death_copy(struct Moby *source, s32 duration) {
    struct Moby *copy;
    struct MobySpawnDeathCopyVars *vars;
    u8 *weight;
    u8 *copy_angles;
    u8 anim;
    s32 i;

    if (source == 0) {
        return 0;
    }
    copy = moby_spawn(0x1A94, 0x80);
    if (copy == 0) {
        return 0;
    }
    copy->position = source->position;
    copy_angles = &copy->rotation;
    copy->rotation = source->rotation;
    moby_set_class(copy, source->oclass);
    moby_follow_parent(copy, 0);
    mat3_from_euler_vu0(copy->matrix, copy_angles);
    copy->scale = copy->pclass->scale * (source->scale / source->pclass->scale);
    refresh_moby_spatial_bounds_from_basis(copy);
    copy->mode_flags = copy->mode_flags & 0xFEDE;
    copy->collision = 0;
    anim = source->cur_seq;
    copy->cur_seq = anim;
    copy->prev_seq = anim;
    copy->prev_key = source->prev_key;
    copy->cur_key = source->cur_key;
    moby_anim_keys(copy);
    *(s32 *)&copy->anim_speed = 0;
    *(s32 *)&source->anim_speed = 0;
    *(s32 *)&copy->anim_time = 0;
    moby_anim_advance(copy);
    vars = copy->pvar;
    vars->source = source;
    i = 3;
    weight = &vars->unk_04[32];
    do {
        ((s32 *)weight)[-8] = 0;
        i--;
        *(s32 *)(weight - 0x10) = 0;
        *(f32 *)weight = 1.0f;
        weight += 4;
    } while (i >= 0);
    vars->unk_34 = D_L31_001DE910;
    if (duration == -1) {
        vars->duration = death_copy_default_frames;
    } else {
        vars->duration = duration;
    }
    vars->unk_44 = 1;
    vars->duration2 = vars->duration;
    vars->unk_40 = 0;
    vars->oclass = vars->source->oclass;
    class_sound_play(0, 0, copy, 0x1A94);
    return (s32)copy;
}
/* localdecomp:end func_L31_003A4280 */

/* localdecomp:start func_L31_003A4410 */
/*
 * Needs -mvu0-use-vf0-vf2 (vec_sub_ba/vec_add_ab in state 4) and --as ps2as (inline lui/ori float
 * constants; the $gp floats then need their .extern size hints), plus the div.s nop row 2 2 2 0 2
 * 1. The query struct of state 4 is 0x30 bytes (frame 0xC0). Its store order is the scheduler's:
 * equal-priority stores come out last-written first, and the load of s->b14 waits for the stores
 * written before it.
 */

typedef struct {
    u8 pad0[0x14];
    u8 unk_14;
    u8 pad15[0x50 - 0x15];
    u8 layer[0xB8 - 0x50];
    f32 unk_B8;
    u8 padBC[0xD0 - 0xBC];
    u8 layer2[0x138 - 0xD0];
    f32 unk_138;
    u8 pad13C[0x160 - 0x13C];
    f32 velocity[4];
    u8 pad170[0x180 - 0x170];
    f32 pos[4];
    u8 pad190[0x1B0 - 0x190];
    s32 cuboid_index;
    u8 pad1B4[4];
    s32 cuboid_index2;
    u8 pad1BC[4];
    s32 unk_1C0;
    u8 rate[4];
    s32 unk_1C8;
    s32 counter;
    f32 unk_1D0;
    s32 unk_1D4;
} VidcomicSideEnemyVars;

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x43 - 0x21];
    u8 cur_seq;
    u8 pad44[4];
    f32 anim_speed;
    u8 pad4C[0x60 - 0x4C];
    u8 anim_flags;
    u8 pad61[0x68 - 0x61];
    VidcomicSideEnemyVars *vars;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAA - 0x9C];
    u16 oclass;
    u8 padAC[0xF8 - 0xAC];
    f32 unk_F8;
} VidcomicSideEnemy;


typedef struct {
    u8 pad0[0x10];
    void *moby;
    s32 mask;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    f32 unk_1C;
    u8 pad20[0x10];
} VidcomicStrikeQuery;

extern struct Hero hero;
extern f32 hero_position[4];

extern f32 vidcomic_enemy_turn_accel;
extern f32 vidcomic_enemy_turn_decel;
extern f32 vidcomic_enemy_facing_tolerance_l31;
extern f32 vidcomic_enemy_turn_rate_max;
extern f32 vidcomic_enemy_goal_reach_distance;
extern f32 vidcomic_enemy_windup_end_frame;
extern f32 vidcomic_enemy_strike_hit_frame;
extern f32 vidcomic_enemy_hit_braking;
extern f32 vidcomic_enemy_death_braking_l31;
extern f32 vidcomic_enemy_body_radius;
extern s32 vidcomic_enemy_blend_ticks;
extern f32 vidcomic_enemy_gravity_l31;
extern f32 vidcomic_enemy_gait_anim_speed;
extern f32 vidcomic_enemy_walk_accel_l31;
extern f32 vidcomic_enemy_walk_decel_l31;
extern f32 vidcomic_enemy_sway_angle;
extern s32 vidcomic_enemy_sway_period;
extern f32 vidcomic_enemy_walk_braking_l31;
extern f32 vidcomic_enemy_walk_speed;
extern f32 vidcomic_enemy_run_accel;
extern f32 vidcomic_enemy_run_decel;
extern f32 vidcomic_enemy_run_braking;
extern f32 vidcomic_enemy_run_speed;
extern f32 vidcomic_enemy_idle_anim_threshold;
extern f32 vidcomic_enemy_sight_range;
extern f32 vidcomic_enemy_strike_reach;
extern f32 vidcomic_enemy_turn_anim_speed;
extern f32 vidcomic_enemy_joint2_damping;
extern f32 vidcomic_enemy_joint2_gain;
extern f32 vidcomic_enemy_joint1_damping;
extern f32 vidcomic_enemy_joint1_gain;

__asm__(".extern D_L31_001DE958, 4");
__asm__(".extern D_L31_001DE95C, 4");
__asm__(".extern D_L31_001DE960, 4");
__asm__(".extern D_L31_001DE964, 4");
__asm__(".extern D_L31_001DE968, 4");
__asm__(".extern D_L31_001DE978, 4");
__asm__(".extern D_L31_001DE97C, 4");
__asm__(".extern D_L31_001DE988, 4");
__asm__(".extern D_L31_001DE99C, 4");
__asm__(".extern D_L31_001DE9B0, 4");
__asm__(".extern D_L31_001DE9B4, 4");
__asm__(".extern D_L31_001DE9BC, 4");
__asm__(".extern D_L31_001DE9C0, 4");
__asm__(".extern D_L31_001DE9C4, 4");
__asm__(".extern D_L31_001DE9C8, 4");
__asm__(".extern D_L31_001DE9CC, 4");
__asm__(".extern D_L31_001DE9D0, 4");
__asm__(".extern D_L31_001DE9D4, 4");
__asm__(".extern D_L31_001DE9D8, 4");
__asm__(".extern D_L31_001DE9E0, 4");
__asm__(".extern D_L31_001DE9E4, 4");
__asm__(".extern D_L31_001DE9E8, 4");
__asm__(".extern D_L31_001DE9EC, 4");
__asm__(".extern D_L31_001DE9F0, 4");
__asm__(".extern D_L31_001DE9F8, 4");
__asm__(".extern D_L31_001DE9FC, 4");
__asm__(".extern D_L31_001DEA04, 4");
__asm__(".extern D_L31_001DEA08, 4");
__asm__(".extern D_L31_001DEA0C, 4");
__asm__(".extern D_L31_001DEA10, 4");
__asm__(".extern D_L31_001DEA14, 4");

extern s32 vidcomic_point_in_view(void *, f32);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 moby_spawn_death_copy(struct Moby *, s32);
extern void vidcomic_enemy_switch_patrol_end(u8 *a0);
extern int vidcomic_enemy_is_facing(void *, f32 *);
extern void vidcomic_enemy_take_hits(void *);
extern int vidcomic_enemy_sees_hero(); /* defined below with its own Moby type */
extern void vidcomic_enemy_init_patrol(void *);
extern void vidcomic_enemy_enter_state(u8 *a0, s32 a1);
extern void vidcomic_enemy_run_to_target(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern s32 vidcomic_enemy_left_area(u8 *a0, f32 r);
extern void vidcomic_enemy_reset_turn_rate(void *arg0);
extern void vidcomic_enemy_resume_behavior(u8 *a0);
extern f32 side_heading_to(void *, f32 *);
extern s32 vidcomic_enemy_has_ground_ahead(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_front(f32);
extern void moby_remove(void *);
extern void moby_point_position(void *, s32, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);

typedef void (*Fn5818_003A4410)(void *, void *, s32, f32, f32, f32, f32);

/*
 * Update of the side-view vid-comic enemy: a state machine covering walking, chasing the hero
 * along x, attacking, idling, turning, being hit and dying. It finishes by driving two joint
 * layers. The vidcomic enemy's state machine (switch on the moby's state byte).
 */
void vidcomic_l31_enemy_update(VidcomicSideEnemy *moby) {
    VidcomicSideEnemyVars *vars = moby->vars;

    if (moby->state == 0) {
        vidcomic_enemy_init_patrol(moby);
        if (vars->unk_1C0 != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 13);
        } else {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
    }
    vidcomic_enemy_take_hits(moby);

    switch (moby->state) {
    case 1:
        moby_state_entered(moby);
        if (fabs_asm(moby->pos[0] - hero.pos.x) < vidcomic_enemy_sight_range &&
            fabs_asm(moby->pos[2] - hero.pos.z) < vidcomic_enemy_sight_range &&
            vidcomic_enemy_is_facing(moby, &hero.pos.x) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 4);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (vidcomic_enemy_has_ground_ahead(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 2);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            vidcomic_enemy_reset_turn_rate(moby);
        }
        *(vu0_q *)vars->pos = *(vu0_q *)hero_position;
        if (vidcomic_enemy_is_facing(moby, vars->pos) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 12);
            break;
        }
        if (vidcomic_enemy_has_ground_ahead(moby) == 0 && vars->unk_1D4 == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 1);
            break;
        }
        moby->anim_speed = vidcomic_enemy_gait_anim_speed * vec_length(vars->velocity) / vidcomic_enemy_run_speed;
        ((Fn5818_003A4410)vidcomic_enemy_run_to_target)(moby, vars->pos, 0, vidcomic_enemy_sight_range, vidcomic_enemy_run_speed, vidcomic_enemy_run_accel, vidcomic_enemy_run_decel);
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, vidcomic_enemy_run_speed, vidcomic_enemy_run_speed, 1000.0f, 0.0f, vidcomic_enemy_run_braking, 0);
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 4);
        }
        break;
    case 3:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (anim_frame_reached(moby, vidcomic_enemy_windup_end_frame) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 4);
        }
        break;
    case 4: {
        f32 a[4] __attribute__((aligned(16)));
        f32 b[4] __attribute__((aligned(16)));
        f32 alignment[4] __attribute__((aligned(16)));
        VidcomicStrikeQuery query __attribute__((aligned(16)));

        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        query.mask = 0x1010001;
        query.moby = moby;
        query.unk_1C = vars->unk_14;
        query.unk_18 = 3;
        query.unk_19 = 2;
        query.oclass = moby->oclass;
        qzero(&query);
        moby_point_position(moby, 3, a);
        moby_point_position(moby, 0, b);
        vec_sub_ab(alignment, b, a);
        vec_set_length(alignment, alignment, vidcomic_enemy_strike_reach);
        vec_add_ab(alignment, alignment, b);
        coll_line(b, alignment, 0x10, moby, &query);
        if (anim_frame_reached(moby, vidcomic_enemy_strike_hit_frame) == 0) {
            break;
        }
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 3);
        } else {
            vidcomic_enemy_enter_state((u8 *)moby, 11);
        }
        break;
    }
    /* State 66 is death. */
    case 66:
        if (moby_state_entered(moby) == 0) {
            break;
        }
        if (vidcomic_point_in_view(moby->pos, 1.0f) != 0) {
            moby_spawn_death_copy((u8 *)moby, -1);
        }
        moby_remove(moby);
        return;
    case 5:
        if (moby_state_entered(moby) != 0) {
            moby->collision = 0;
            vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 0.0f, vidcomic_enemy_death_braking_l31, 0);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 0.0f, vidcomic_enemy_death_braking_l31, 0);
        if (moby->anim_flags & 2) {
            vidcomic_enemy_enter_state((u8 *)moby, 66);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            vidcomic_enemy_reset_turn_rate(moby);
            if (vec_distance(moby->pos, vars->pos) < vidcomic_enemy_goal_reach_distance) {
                vidcomic_enemy_switch_patrol_end((u8 *)moby);
            }
        }
        if (vidcomic_enemy_is_facing(moby, vars->pos) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 12);
            break;
        }
        moby->anim_speed = vidcomic_enemy_gait_anim_speed * vec_length(vars->velocity) / vidcomic_enemy_run_speed;
        ((Fn5818_003A4410)vidcomic_enemy_run_to_target)(moby, vars->pos, 0, vidcomic_enemy_sight_range, vidcomic_enemy_run_speed, vidcomic_enemy_run_accel, vidcomic_enemy_run_decel);
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, vidcomic_enemy_run_speed, vidcomic_enemy_run_speed, 1000.0f, 0.0f, vidcomic_enemy_run_braking, 0);
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 4);
        }
        if (vidcomic_enemy_is_facing(moby, hero_position) == 0 || point_in_cuboid(hero_position, vars->cuboid_index, 0) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 8);
        }
        if (vidcomic_enemy_left_area((u8 *)moby, vidcomic_enemy_sight_range) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 5);
        }
        if (vec_distance(moby->pos, vars->pos) < vidcomic_enemy_goal_reach_distance) {
            vidcomic_enemy_enter_state((u8 *)moby, 8);
        }
        break;
    case 7:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (moby->anim_flags & 2) {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            vidcomic_enemy_reset_turn_rate(moby);
            if (vec_distance(moby->pos, vars->pos) < vidcomic_enemy_goal_reach_distance) {
                vidcomic_enemy_switch_patrol_end((u8 *)moby);
            }
            vars->counter = 0;
        }
        vars->counter++;
        if (vidcomic_enemy_is_facing(moby, vars->pos) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 12);
            break;
        }
        moby->anim_speed = vidcomic_enemy_gait_anim_speed * vec_length(vars->velocity) / vidcomic_enemy_walk_speed;
        ((Fn5818_003A4410)vidcomic_enemy_run_to_target)(moby, vars->pos, 0, vidcomic_enemy_goal_reach_distance, vidcomic_enemy_walk_speed, vidcomic_enemy_walk_accel_l31, vidcomic_enemy_walk_decel_l31);
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, vidcomic_enemy_walk_speed, vidcomic_enemy_walk_speed, 1000.0f, 0.0f, vidcomic_enemy_walk_braking_l31, 0);
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 3);
        }
        if (vidcomic_enemy_is_facing(moby, hero_position) != 0 && point_in_cuboid(hero_position, vars->cuboid_index, 0) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 6);
        }
        vars->unk_138 = vidcomic_enemy_sway_angle * fast_sin((f32)(vars->counter % vidcomic_enemy_sway_period) * 6.2831855f / (f32)vidcomic_enemy_sway_period);
        if (vidcomic_enemy_left_area((u8 *)moby, vidcomic_enemy_sight_range) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 5);
        }
        if (vec_distance(moby->pos, vars->pos) < vidcomic_enemy_goal_reach_distance) {
            vidcomic_enemy_enter_state((u8 *)moby, 8);
        }
        break;
    case 9:
        moby_state_entered(moby);
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 3);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (!(moby->anim_flags & 2)) {
            break;
        }
        if (vidcomic_enemy_idle_anim_threshold < rand_range(0.0f, 1.0f)) {
            if (moby->cur_seq == 0) {
                break;
            }
            moby_anim_blend(moby, 0, 0, vidcomic_enemy_blend_ticks);
        } else {
            if (moby->cur_seq == 1) {
                break;
            }
            moby_anim_blend(moby, 1, 0, vidcomic_enemy_blend_ticks);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 0.0f, vidcomic_enemy_hit_braking, 0);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 0.0f, vidcomic_enemy_hit_braking, 0);
        if (moby->anim_flags & 2) {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
        break;
    case 11:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (!(moby->anim_flags & 2)) {
            break;
        }
        if (vars->unk_1C8 == 1 && point_in_cuboid(hero_position, vars->cuboid_index, 0) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 7);
            break;
        }
        vidcomic_enemy_resume_behavior((u8 *)moby);
        break;
    /* Turn round to face the target. */
    case 12: {
        f32 turn_left;
        f32 max_speed;
        f32 speed_ratio;
        f32 alignment;

        if (moby_state_entered(moby) != 0) {
            vars->unk_1D0 = side_heading_to(moby, vars->pos);
            vars->velocity[0] = 0.0f;
        }
        turn_left = angle_sub(vars->unk_1D0, moby->unk_F8);
        if (vidcomic_enemy_facing_tolerance_l31 < fabs_asm(turn_left)) {
            angle_approach(&moby->unk_F8, vars->rate, vars->unk_1D0 == 0.0f ? 1 : -1, vars->unk_1D0, vidcomic_enemy_turn_accel, vidcomic_enemy_turn_decel, vidcomic_enemy_turn_rate_max);
            if (turn_left > 2.0943952f) {
                turn_left = 2.0943952f;
            } else if (turn_left < -2.0943952f) {
                turn_left = -2.0943952f;
            }
            vars->unk_B8 = turn_left * 0.5f;
            vars->unk_138 = turn_left * 0.4f;
        } else {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
        if (vars->unk_1C8 == 0) {
            max_speed = vidcomic_enemy_run_speed;
        } else {
            max_speed = vidcomic_enemy_walk_speed;
        }
        speed_ratio = vec_length(vars->velocity) / max_speed;
        alignment = fast_cos(angle_wrap_front(turn_left));
        if (alignment < 0.0f) {
            alignment = 0.0f;
        }
        moby->anim_speed = lerp(speed_ratio, vidcomic_enemy_turn_anim_speed, fabs_asm(turn_left) / 2.0943952f);
        max_speed = max_speed * fabs_asm(alignment);
        ((Fn5818_003A4410)vidcomic_enemy_run_to_target)(moby, vars->pos, 0, vidcomic_enemy_goal_reach_distance, vidcomic_enemy_walk_speed, vidcomic_enemy_walk_accel_l31, vidcomic_enemy_walk_decel_l31);
        if (max_speed < vars->velocity[0]) {
            vars->velocity[0] = max_speed;
        } else if (vars->velocity[0] < -max_speed) {
            vars->velocity[0] = -max_speed;
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, max_speed, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        break;
    }
    case 13:
        moby_state_entered(moby);
        if (moby_is_triggered(moby) != 0 || point_in_cuboid(hero_position, vars->cuboid_index2, 0) != 0) {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->velocity, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        break;
    }
    joint_layer_drive(moby, vars->layer, 1, vidcomic_enemy_joint1_gain, vidcomic_enemy_joint1_damping);
    joint_layer_drive(moby, vars->layer2, 2, vidcomic_enemy_joint2_gain, vidcomic_enemy_joint2_damping);
}
/* localdecomp:end func_L31_003A4410 */
