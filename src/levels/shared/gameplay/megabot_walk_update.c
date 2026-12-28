#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/megabot_walk_update.h"
#include "vu0.h"
#include "common.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/vector.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L06_00356C80 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0xA4];
    f32 arrive_radius;                   /* 0xA4 */
    u8 pad_A8[0x104 - 0xA8];
    s32 collision_flags;       /* 0x104 */
    s32 unk_108;                  /* 0x108 */
    u8 pad_10C[0x13C - 0x10C];
    f32 point_dist;                  /* 0x13C */
    u8 pad_140[0x220 - 0x140];
    vu0_v4 target_pos;               /* 0x220 */
    u8 pad_230[0x260 - 0x230];
    u8 *part;                  /* 0x260 */
    u8 pad_264[0x340 - 0x264];
    s32 path_loops;            /* 0x340 */
    s32 seg;                   /* 0x344 */
    f32 t;                     /* 0x348 */
    f32 distance_left;         /* 0x34C */
    u8 pad_350[0x358 - 0x350];
    s32 *spline;               /* 0x358 */
    u8 pad_35C[0x364 - 0x35C];
    s32 dest_segment;          /* 0x364 */
    f32 dest_dist;             /* 0x368 */
    s32 queued_state;          /* 0x36C */
    u8 pad_370[0x384 - 0x370];
    s32 armed;                  /* 0x384 */
    u8 pad_388[0x394 - 0x388];
    s32 stuck;                 /* 0x394 */
    u8 pad_398[0x4A0 - 0x398];
    vu0_v4 dest_pos;                /* 0x4A0 */
} MegabotWalkVars;

extern int moby_state_entered_00356C80(u8 *);
extern void spline_advance(s32 *, f32 *, s32 *, f32 *, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 megabot_path_takeoff_point(MegabotWalkVars *, s32, s32, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void path_locate(void *, void *, void *, void *);
extern f32 path_segment_distance(void *, s32, f32, s32, f32);
extern void megabot_set_walk_anim(u8 *, u8 *, s32);
extern f32 vec3_dot(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void megabot_change_walk_anim(u8 *, u8 *, s32);
extern f32 fast_atan2(f32 a, f32 b);
extern f32 angle_add(f32, f32);
extern void walker_step(void *, void *, f32);
extern f32 dist2_xy_00356C80(void *, void *);
extern void moby_set_state_00356C80(u8 *, int, int);
extern void path_point_along(void *, s32 *, s32, f32);
extern int megabot_turret_aim_00356C80(u8 *, u8 *, u8 *);
extern s32 megabot_turret_center_00356C80(u8 *, u8 *);
extern void megabot_sync_anim_to_part_00356C80(u8 *, u8 *, s32);
extern void moby_anim_blend_with_part_00356C80(u8 *, u8 *, int, int, int);


/* Walking update: heads for a point up to 5 units ahead on the path (or the destination),
   choosing forward or backward gait by where the target is, and aims or relaxes the guns.
   Detects being stuck. Returns 1 on arrival or when it gives up. */
s32 megabot_walk_update(struct Moby *moby)
{
    MegabotWalkVars *vars = moby->pvar;
    vu0_v4 to_ahead;
    vu0_v4 ahead_pos;
    vu0_v4 takeoff;
    vu0_v4 path_pos;
    vu0_v4 start_pos;
    vu0_v4 ahead_dir;
    vu0_v4 target_dir;
    s32 segment;
    f32 segment_dist;
    f32 look_ahead;
    f32 f;
    f32 facing;
    f32 blend;
    f32 overshoot;
    f32 moby_along;
    f32 distance_left;

    start_pos = moby->position;
    if (moby_state_entered_00356C80((u8 *)moby))
        vars->stuck = 0;
    if (vars->distance_left < 0.0f) {
        look_ahead = -5.0f;
        if (look_ahead < vars->distance_left)
            look_ahead = vars->distance_left;
    } else {
        look_ahead = 5.0f;
        if (vars->distance_left < look_ahead)
            look_ahead = vars->distance_left;
    }
    segment = vars->seg;
    segment_dist = vars->t;
    spline_advance(vars->spline, &ahead_pos.x, &segment, &segment_dist, vars->path_loops, look_ahead);
    vec_sub_ab(&to_ahead, &ahead_pos, &moby->position);
    to_ahead.z = 0.0f;
    vec_set_length(&to_ahead, &to_ahead, 1.0f);
    if (megabot_path_takeoff_point(vars, 0.0f <= vars->distance_left, segment, &takeoff)) {
        ahead_pos = takeoff;
    } else if (vars->queued_state != 0) {
        f = fabs_asm(vars->distance_left);
        if (f < 20.0f) {
            if (f < 10.0f) {
                ahead_pos = vars->dest_pos;
            } else {
                blend = (f - 10.0f) / 10.0f;
                if (1.0f < blend)
                    blend = 1.0f;
                else if (blend < 0.0f)
                    blend = 0.0f;
                vec3_lerp(&ahead_pos, &vars->dest_pos, &ahead_pos, blend);
                if (vec_distance_xy(&moby->position, &ahead_pos) < 0.75f) {
                    ahead_pos = vars->dest_pos;
                    path_locate(vars->spline, &moby->position, &vars->seg, &vars->t);
                    vars->distance_left = path_segment_distance(vars->spline, vars->seg, vars->t, vars->dest_segment, vars->dest_dist);
                }
            }
        }
    }
    if (moby->behavior == 4) {
        megabot_set_walk_anim((u8 *)moby, (u8 *)vars, 0x14);
    } else if (vars->armed != 0) {
        vec_sub_ab(&ahead_dir, &ahead_pos, &moby->position);
        vec_set_length(&ahead_dir, &ahead_dir, 1.0f);
        vec_sub_ab(&target_dir, &vars->target_pos, &moby->position);
        vec_set_length(&target_dir, &target_dir, 1.0f);
        facing = vec3_dot(&ahead_dir, &target_dir);
        if (moby->cur_seq == 0x14) {
            if (facing < -0.20000000298023224f)
                megabot_set_walk_anim((u8 *)moby, (u8 *)vars, 0x15);
        } else if (moby->cur_seq == 0x15) {
            if (0.10000000149011612f < facing)
                megabot_set_walk_anim((u8 *)moby, (u8 *)vars, 0x14);
        } else if (facing < 0.20000000298023224f) {
            megabot_set_walk_anim((u8 *)moby, (u8 *)vars, 0x15);
        } else {
            megabot_set_walk_anim((u8 *)moby, (u8 *)vars, 0x14);
        }
    } else if (moby->cur_seq != 5) {
        walker_set_params(moby, 0.006000000052154064f, 0.20000001788139343f, 0.010053097270429134f,
                          0.25132742524147034f);
        megabot_change_walk_anim((u8 *)moby, (u8 *)vars, 5);
    }
    if (moby->cur_seq == 0x15)
        f = angle_add(fast_atan2(ahead_pos.x - moby->position.x, ahead_pos.y - moby->position.y), 3.1415927410125732f);
    else
        f = fast_atan2(ahead_pos.x - moby->position.x, ahead_pos.y - moby->position.y);
    walker_step(moby, &ahead_pos, f);
    ((MegabotWalkVarsPart *)vars->part)->anim_speed = moby->anim_speed;
    if (vars->collision_flags & 4)
        moby->position.z += 0.009999999776482582f;
    if (dist2_xy_00356C80(&start_pos, &moby->position) < 9.999999747378752e-05f)
        vars->stuck++;
    else
        vars->stuck = 0;
    if (((vars->collision_flags & 0xF) && (vars->unk_108 & 0xF)) || vars->stuck >= 0x2E) {
        if (vars->point_dist < 1.0f) {
            if (0.0f < vars->distance_left)
                vars->distance_left = 0.375f;
            else
                vars->distance_left = -0.375f;
            vars->point_dist = 0.0f;
        } else {
            moby_set_state_00356C80((u8 *)moby, 8, -1);
            return 1;
        }
    }
    path_point_along(&path_pos, vars->spline, vars->seg, vars->t);
    moby_along = vec3_dot(&moby->position, &to_ahead);
    overshoot = moby_along - vec3_dot(&path_pos, &to_ahead);
    if (0.0f <= overshoot) {
        distance_left = vars->distance_left;
        if (0.0f < distance_left) {
            distance_left = distance_left - overshoot;
            vars->distance_left = distance_left;
            if (distance_left < 0.375f)
                vars->distance_left = 0.375f;
        } else {
            distance_left = distance_left + overshoot;
            vars->distance_left = distance_left;
            if (-0.375f < distance_left)
                vars->distance_left = -0.375f;
            overshoot = -overshoot;
        }
        spline_advance(vars->spline, &ahead_pos.x, &vars->seg, &vars->t, vars->path_loops, overshoot);
    }
    if (vars->armed != 0)
        megabot_turret_aim_00356C80((u8 *)moby, (u8 *)vars, (u8 *)&vars->target_pos);
    else
        megabot_turret_center_00356C80((u8 *)moby, (u8 *)vars);
    if (vars->point_dist < vars->arrive_radius) {
        if (0.0f < vars->distance_left) {
            if (0.0f < vars->t) {
                vars->seg++;
                if (*vars->spline - 1 < vars->seg)
                    vars->seg = *vars->spline - 1;
                vars->t = 0.0f;
            }
        } else if (0.0f < vars->t) {
            vars->seg--;
            if (vars->seg < 0)
                vars->seg = 0;
            vars->t = 0.0f;
        }
        moby_set_state_00356C80((u8 *)moby, 3, -1);
        if (vars->armed != 0)
            megabot_sync_anim_to_part_00356C80((u8 *)moby, (u8 *)vars, 10);
        else
            moby_anim_blend_with_part_00356C80((u8 *)moby, (u8 *)vars, 2, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00356C80 */

/* localdecomp:start func_L06_003573A0 */
extern int moby_state_entered(struct Moby *);
extern void moby_anim_blend_with_part(struct Moby *, void *, int, int, int);
extern int megabot_turret_aim(struct Moby *, void *, u8 *);
extern void moby_set_state(struct Moby *, int, int);

/* Deploying the guns: plays sequence 9 while aiming; when it finishes, marks the robot armed,
   goes to state 3 and returns 1. */
int megabot_deploy_guns_update(struct Moby *moby) {
    struct MegabotDeployGunsVars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        moby_anim_blend_with_part(moby, pvars, 9, 0, 10);
    }
    megabot_turret_aim(moby, pvars, pvars->target);
    if (moby->anim_flags & 2) {
        pvars->unk_384 = 1;
        moby_set_state(moby, 3, -1);
        moby_anim_blend_with_part(moby, pvars, 10, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003573A0 */

/* localdecomp:start func_L06_00357440 */
extern s32 moby_state_entered(struct Moby *);
extern s32 megabot_turret_center(struct Moby *, void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_anim_blend_with_part(struct Moby *, void *, s32, s32, s32);

/* Stowing the guns: plays sequence 12 while the aim relaxes; when it finishes, clears the armed
   flag, goes to state 3 and returns 1. */
s32 megabot_stow_guns_update(struct Moby *moby) {
    struct MegabotStowGunsVars *pvars = moby->pvar;
    s32 done;
    if (moby_state_entered(moby)) {
        moby_anim_blend_with_part(moby, pvars, 12, 0, 10);
    }
    megabot_turret_center(moby, pvars);
    if ((moby->anim_flags & 2) == 0) {
        done = 0;
    } else {
        pvars->unk_384 = 0;
        moby_set_state(moby, 3, -1);
        moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
        done = 1;
    }
    return done;
}
/* localdecomp:end func_L06_00357440 */

/* localdecomp:start func_L06_003574E0 */
extern void megabot_reset_volley(s32, void *);
/* Plays sequence 0x12 with the robot stopped and disarmed; when it finishes, goes to state 1 or
   0x18 and returns 1. */
s32 megabot_disarm_stopped_update(struct Moby *moby) {
    struct MegabotDisarmVars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        moby_anim_blend_with_part(moby, pvars, 0x12, 0, 10);
        megabot_reset_volley((s32)moby, pvars);
        pvars->unk_384 = 0;
        qzero(&pvars->unk_110);
    }
    megabot_turret_center(moby, pvars);
    if (moby->anim_flags & 2) {
        moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
        pvars->unk_34C = 0.0f;
        if (pvars->unk_328 == pvars->unk_34C) {
            moby_set_state(moby, 1, -1);
        } else {
            moby_set_state(moby, 0x18, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003574E0 */

/* localdecomp:start func_L06_003575B8 */
/* Stops the robot, starts state 3 with sequence 7 and returns 1. */
s32 megabot_halt_update(struct Moby *moby) {
    struct MegabotHaltVars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        qzero(&pvars->unk_110);
    }
    moby_set_state(moby, 3, -1);
    moby_anim_blend_with_part(moby, pvars, 7, 0, 10);
    return 1;
}
/* localdecomp:end func_L06_003575B8 */

/* localdecomp:start func_L06_00357620 */

/* Turning around: reverses the patrol direction on entry and plays sequence 3; when it finishes,
   goes to state 1 and returns 1. */
s32 megabot_turn_around_update(struct Moby *moby) {
    struct MegabotTurnAroundVars *pvars = moby->pvar;

    if (((s32 (*)(void *))moby_state_entered)(moby)) {
        pvars->unk_27C = -pvars->unk_27C;
        ((void (*)(void *, void *, s32, s32, s32))moby_anim_blend_with_part)(moby, pvars, 3, 0, 10);
    }
    if (moby->anim_flags & 2) {
        ((void (*)(void *, s32, s32))moby_set_state)(moby, 1, -1);
        ((void (*)(void *, void *, s32, s32, s32))moby_anim_blend_with_part)(moby, pvars, 2, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357620 */

/* localdecomp:start func_L06_003576B8 */

/* Deploys the guns where the robot stands and goes to state 0x12; if already armed it does so at
   once. Returns 1 when it changes state. */
s32 megabot_deploy_guns_in_place_update(struct Moby *moby) {
    struct MegabotDeployGunsVars *pvars = moby->pvar;
    if (pvars->unk_384 != 0) {
        moby_set_state(moby, 0x12, -1);
        moby_anim_blend_with_part(moby, pvars, 10, 0, 10);
        return 1;
    }
    if (moby_state_entered(moby)) {
        moby_anim_blend_with_part(moby, pvars, 9, 0, 10);
    }
    megabot_turret_aim(moby, pvars, pvars->target);
    if (moby->anim_flags & 2) {
        pvars->unk_384 = 1;
        moby_set_state(moby, 0x12, -1);
        moby_anim_blend_with_part(moby, pvars, 10, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003576B8 */

/* localdecomp:start func_L06_00357768 */
extern s32 megabot_close_timer_done(struct Moby *, struct MegabotChooseAttackVars *);
extern void megabot_nearest_path_point(struct Moby *, struct MegabotChooseAttackVars *, void *, s32 *, f32 *);
extern s32 megabot_mortar_allowed(struct Moby *, struct MegabotChooseAttackVars *, s32, f32);
extern void megabot_choose_mortar_position(struct Moby *, struct MegabotChooseAttackVars *, s32, void *);
extern void megabot_choose_gun_position(struct Moby *, struct MegabotChooseAttackVars *, s32, void *);
extern f32 rand_range(f32, f32);
/* If pvars +0x278 is clear, picks an attack position: for the mortar half the time when the
   mortar is allowed, otherwise for the guns. Returns 1 if it did. */
s32 megabot_choose_attack(struct Moby *moby, struct MegabotChooseAttackVars *pvars) {
    vu0_v4 target_point;
    s32 target_segment;
    f32 target_off_path;
    f32 target_dist;
    if (megabot_close_timer_done(moby, pvars)) {
        target_dist = vec_distance_xy(&moby->position, &pvars->unk_220);
        megabot_nearest_path_point(moby, pvars, &target_point, &target_segment, &target_off_path);
        if (megabot_mortar_allowed(moby, pvars, 0, target_dist) && rand_range(0.0f, 1.0f) < 0.5f) {
            megabot_choose_mortar_position(moby, pvars, target_segment, &target_point);
        } else {
            megabot_choose_gun_position(moby, pvars, target_segment, &target_point);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357768 */

/* localdecomp:start func_L06_00357850 */
extern s32 megabot_choose_attack(struct Moby *, struct MegabotChooseAttackVars *);
extern s32 timer_tick(s32 *a0);
extern s32 megabot_gun_ready(struct Moby *, struct MegabotVars *);
extern void megabot_set_gun_cooldown_short(struct Moby *, struct MegabotVars *);
/* State 0x12, aiming: returns 3 if a new attack position was chosen, 2 when leaving because it
   is unarmed or the part is already in sequence 0xB, 1 when the guns are aimed and ready and
   firing starts, otherwise 0. */
s32 megabot_aim_update(struct Moby *moby) {
    struct MegabotVars *pvars = moby->pvar;
    if (megabot_choose_attack(moby, pvars)) {
        return 3;
    }
    if (pvars->unk_384 == 0) {
        pvars->unk_35C = 0;
        moby_set_state(moby, 0x11, -1);
        return 2;
    }
    if (moby_state_entered(moby)) {
        if (((u8 *)pvars->part)[0x43] == 0xB) {
            megabot_turret_aim(moby, pvars, &pvars->unk_220);
            moby_set_state(moby, 0x13, -1);
            return 2;
        }
        if (megabot_gun_ready(moby, pvars)) {
            megabot_set_gun_cooldown_short(moby, pvars);
        } else {
            pvars->unk_35C = 0;
        }
    }
    if (megabot_turret_aim(moby, pvars, &pvars->unk_220)) {
        if (((s32 (*)(void *))timer_tick)(&pvars->timer_330) && megabot_gun_ready(moby, pvars)) {
            moby_set_state(moby, 0x13, -1);
            return 1;
        }
    } else {
        ((s32 (*)(void *))timer_tick)(&pvars->timer_330);
    }
    return 0;
}
/* localdecomp:end func_L06_00357850 */

/* localdecomp:start func_L06_00357968 */
extern void megabot_sync_anim_to_part(struct Moby *, struct MegabotFireVars *, s32);
extern void megabot_start_gun_volley(struct Moby *, struct MegabotFireVars *);
extern s32 megabot_gun_volley_tick(struct Moby *, struct MegabotFireVars *);
extern void megabot_set_gun_cooldown(struct Moby *, struct MegabotFireVars *);
/* State 0x13, firing: keeps the guns aimed and fires the volley; when the shots run out sets the
   cooldown and goes to state 0x14. Returns 1 when it leaves the state. */
s32 megabot_fire_update(struct Moby *moby) {
    struct MegabotFireVars *pvars = moby->pvar;
    if (megabot_choose_attack(moby, pvars)) {
        return 1;
    }
    if (moby_state_entered(moby)) {
        if ((*(u8 **)&pvars->target[64])[0x43] == 0xB) {
            megabot_sync_anim_to_part(moby, pvars, 10);
        } else {
            moby_anim_blend_with_part(moby, pvars, 0xB, 6, 10);
            megabot_start_gun_volley(moby, pvars);
        }
    }
    megabot_turret_aim(moby, pvars, pvars->target);
    megabot_gun_volley_tick(moby, pvars);
    if (pvars->unk_35C < 0) {
        megabot_set_gun_cooldown(moby, pvars);
        moby_set_state(moby, 0x14, -1);
        moby_anim_blend_with_part(moby, pvars, 10, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357968 */

/* localdecomp:start func_L06_00357A58 */
extern s32 megabot_choose_attack(struct Moby *a0, struct MegabotChooseAttackVars *a1);
extern void moby_set_state(struct Moby *a0, s32 a1, s32 a2);
/* Returns 1 if a new attack position was chosen. Otherwise waits 20 frames, then goes to state
   0x16 and returns 1. */
s32 megabot_attack_wait_update(struct Moby *moby) {
    struct MegabotAttackWaitVars *pvars = moby->pvar;
    if (megabot_choose_attack(moby, pvars) != 0) {
        return 1;
    }
    if (((s32 (*)(struct Moby *moby))((s32 (*)(void *))moby_state_entered))(moby) != 0) {
        pvars->timer = 20;
    }
    if (timer_tick(&pvars->timer) != 0) {
        moby_set_state(moby, 22, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357A58 */

/* localdecomp:start func_L06_00357AD0 */

/* Goes to state 0x16 once the gun aim has relaxed to center, or at once if unarmed. */
s32 megabot_center_guns_update(struct Moby *moby) {
    struct Moby *obj = moby;
    struct MegabotCenterGunsVars *pvars = obj->pvar;
    if (pvars->unk_384 == 0) {
        moby_set_state(moby, 22, -1);
        return 1;
    }
    if (megabot_turret_center(obj, pvars) != 0) {
        moby_set_state(obj, 22, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357AD0 */

/* localdecomp:start func_L06_00357B28 */
extern f32 dist2_xy(void *, void *);
/* Start of the mortar attack: returns 2 and switches to state 0x12 if the target is within 15
   units; otherwise plays sequence 0xD, then disarms and goes to state 0x19, returning 1. */
s32 megabot_mortar_start_update(struct Moby *moby) {
    struct MegabotMortar3Vars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        if (pvars->unk_23C != 0 && dist2_xy(&pvars->target, &moby->position) < 225.0f) {
            moby_set_state(moby, 0x12, -1);
            return 2;
        }
        moby_anim_blend_with_part(moby, pvars, 0xD, 0, 10);
    }
    megabot_turret_aim(moby, pvars, &pvars->target);
    if (moby->anim_flags & 2) {
        pvars->unk_384 = 0;
        moby_set_state(moby, 0x19, -1);
        moby_anim_blend_with_part(moby, pvars, 0xE, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357B28 */

/* localdecomp:start func_L06_00357C10 */
typedef struct {
    char pad0[72];
    f32 anim_speed;
} MegabotPartAnim;

typedef struct {
    char pad0[544];
    char target_pos[64];
    MegabotPartAnim *part;
    char pad264[288];
    s32 delay;
} MegabotVolleyVars;


extern void megabot_start_mortar_volley(struct Moby *, MegabotVolleyVars *);

/* Plays sequence 13 at 1.5 times speed while aiming; when it finishes, goes to state 0x1A and
   starts the mortar volley. */
int megabot_mortar_deploy_update(struct Moby *moby)
{
    MegabotVolleyVars *pvars = moby->pvar;

    if (((int (*)(struct Moby *))moby_state_entered)(moby)) {
        ((void (*)(struct Moby *, MegabotVolleyVars *, int, int, int))moby_anim_blend_with_part)(moby, pvars, 13, 0, 10);
        moby->anim_speed = 1.5f;
        pvars->part->anim_speed = 1.5f;
    }
    ((int (*)(struct Moby *, MegabotVolleyVars *, void *))megabot_turret_aim)(moby, pvars, pvars->target_pos);
    if (moby->anim_flags & 2) {
        pvars->delay = 0;
        ((void (*)(struct Moby *, MegabotVolleyVars *, int, int, int))moby_anim_blend_with_part)(moby, pvars, 14, 0, 10);
        ((void (*)(struct Moby *, int, int))moby_set_state)(moby, 26, -1);
        megabot_start_mortar_volley(moby, pvars);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357C10 */

/* localdecomp:start func_L06_00357CD8 */

/* Keeps aiming for 30 frames, then goes to state 0x1A and starts the mortar volley. */
s32 megabot_mortar_aim_update(struct Moby *moby) {
    struct Megabot2Vars *pvars = moby->pvar;

    if (((s32 (*)(void *))moby_state_entered)(moby) != 0) {
        pvars->unk_330 = 30;
    }
    ((void (*)(void *, void *, void *))megabot_turret_aim)(moby, pvars, &pvars->unk_00[544]);
    if (((s32 (*)(void *))timer_tick)(&pvars->unk_330) != 0) {
        ((void (*)(void *, s32, s32))moby_set_state)(moby, 26, -1);
        ((void (*)(void *, void *))megabot_start_mortar_volley)(moby, pvars);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357CD8 */

/* localdecomp:start func_L06_00357D58 */
extern int megabot_mortar_volley_tick(struct Moby *, struct MegabotMortar2Vars *);

/* Firing the mortar volley; when no shells are left, goes to state 0x1B with a 30-frame delay
   and returns 1. */
int megabot_mortar_update(struct Moby *moby) {
    struct MegabotMortar2Vars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        moby_anim_blend_with_part(moby, pvars, 15, 0, 10);
        pvars->unk_330 = 20;
    }
    megabot_mortar_volley_tick(moby, pvars);
    if (pvars->unk_35C == 0) {
        moby_set_state(moby, 27, -1);
        moby_anim_blend_with_part(moby, pvars, 14, 0, 10);
        pvars->unk_330 = 30;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357D58 */

/* localdecomp:start func_L06_00357DF8 */

/* Waits for the delay at pvars +0x330, then goes to state 0x1C. */
s32 megabot_mortar_delay_update(struct Moby *moby) {
    s32 done;
    if (((s32 (*)(u8 *))timer_tick)((u8 *)moby->pvar + 816) == 0) {
        done = 0;
    } else {
        moby_set_state(moby, 28, -1);
        done = 1;
    }
    return done;
}
/* localdecomp:end func_L06_00357DF8 */

/* localdecomp:start func_L06_00357E48 */

/* Plays sequence 16; when it finishes, starts a 300-frame attack cooldown (pvars +0x324), goes
   to state 0x1D and returns 1. */
s32 megabot_mortar_finish_update(struct Moby *moby) {
    struct MegabotMortar2Vars *pvars = moby->pvar;

    if (((s32 (*)(void *))moby_state_entered)(moby)) {
        ((void (*)(void *, void *, s32, s32, s32))moby_anim_blend_with_part)(moby, pvars, 16, 0, 10);
    }
    if (moby->anim_flags & 2) {
        ((void (*)(void *, s32, s32))moby_set_state)(moby, 29, -1);
        pvars->unk_330 = 0;
        pvars->unk_324 = 300;
        ((void (*)(void *, void *, s32, s32, s32))moby_anim_blend_with_part)(moby, pvars, 2, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357E48 */

/* localdecomp:start func_L06_00357EE0 */
/* Plays sequence 0x12 disarmed; when it finishes, goes to state 1, or 0x18 if pvars +0x328 is
   positive, and returns 1. */
s32 megabot_disarm_update(struct Moby *moby) {
    struct MegabotDisarmVars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        moby_anim_blend_with_part(moby, pvars, 0x12, 0, 10);
        megabot_reset_volley((s32)moby, pvars);
        pvars->unk_384 = 0;
    }
    megabot_turret_center(moby, pvars);
    if (moby->anim_flags & 2) {
        moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
        if (pvars->unk_328 <= 0.0f) {
            moby_set_state(moby, 1, -1);
        } else {
            moby_set_state(moby, 0x18, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00357EE0 */

/* localdecomp:start func_L06_00357FB8 */
extern s32 anim_frame_reached(void *, f32);
extern void megabot_destroy(struct Moby *, struct Megabot3Vars *);
extern struct CameraTransformMegabot camera_transform_megabot;
/* Death animation: plays sequence 0x13 with what is probably a screen shake at frames 21 and 53,
   then destroys the robot and returns 5. */
s32 megabot_death_update(struct Moby *moby) {
    struct Megabot3Vars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        moby_anim_blend_with_part(moby, pvars, 0x13, 0, 10);
        megabot_reset_volley((s32)moby, pvars);
        pvars->unk_384 = 0;
        qzero(&pvars->unk_110);
    }
    megabot_turret_center(moby, pvars);
    if (anim_frame_reached(moby, 21.0f) || anim_frame_reached(moby, 53.0f)) {
        camera_transform_megabot.unk_20 = 0.1f;
        camera_transform_megabot.unk_28 = 25;
        camera_transform_megabot.unk_2C = 0;
    }
    if (moby->anim_flags & 2) {
        megabot_destroy(moby, pvars);
        return 5;
    }
    return 0;
}
/* localdecomp:end func_L06_00357FB8 */

/* localdecomp:start func_L06_00358098 */
extern void ball_damage_pushed(f32, f32, f32, struct Moby *, u8 *, s32, s32, s32, s32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 ball_damage(void *, f32, s32, void *, void *);
extern void sound_stop(s32);
extern void moby_remove(void *);
extern struct CollOutputMegabot coll_output_megabot;
extern u8 *D_L06_0021E63C[];
extern u8 sound_slots_base[];

/* Update of the Ninjabot's thrown projectile (class 0x169E): smoke trail, movement and hit test,
   damaging what it hits; it expires after 240 frames, then stops its sound and is removed. */
void ninjabot_projectile_update(struct Moby *moby) {
    struct NinjabotProjectileVars *pvars = moby->pvar;
    vu0_v4 trail_vel;
    vu0_v4 trail_pos;
    vu0_v4 next_pos;
    MegabotShotDamage damage;
    vu0_v4 knockback;
    MegabotShotDamage blast_damage;
    struct Particle *particle;
    struct Moby *hit_moby;
    struct LaserRecord *owner;
    s32 hit;
    s32 slot;
    struct CollOutputMegabot *g;

    if (++pvars->counter > 0xF0) {
        ball_damage_pushed(0.6f, pvars->damage, 0.0f, moby, &moby->position, pvars->push_strength, *(s32 *)&pvars->unk_34, 1, 0);
        moby_set_state(moby, 1, -1);
    }
    switch (moby->state) {
    case 0:
        vec_set_length(&trail_vel, pvars, 0.020000001f);
        particle = particle_spawn_sprite(&moby->position, &trail_vel, 0x11, 0x406080, 0, 0x30, 0, 105000.0f, 5250.0f, 0.0f, 0);
        if (particle != 0) {
            particle->texture = *D_L06_0021E63C[0];
            particle->blend = 0x48;
        }
        vec_set_length(&trail_vel, &trail_vel, -1.0f);
        vec_set_length(&trail_vel, &trail_vel, 0.25f);
        vec_add_ab(&trail_pos, &trail_vel, &moby->position);
        vec_set_length(&trail_vel, pvars, 0.020000001f);
        particle = particle_spawn_sprite(&trail_pos, &trail_vel, 0x11, 0x406080, 0, 0x30, 0, 105000.0f, 5250.0f, 0.0f, 0);
        if (particle != 0) {
            particle->texture = *D_L06_0021E63C[0];
            particle->blend = 0x48;
        }
        moby->rotation.z = angle_add(moby->rotation.z, 1.1170108f);
        vec_add_ba(&next_pos, &moby->position, pvars);
        damage_info_fill(&damage, moby, pvars->push_strength, pvars->damage, pvars);
        damage.unk_18 = pvars->unk_34;
        damage.oclass = moby->oclass;
        owner = (struct LaserRecord *)moby->parent;
        moby_list_coll_on();
        hit = coll_line(&moby->position, &next_pos, 0, owner, &damage);
        if (hit) {
            hit_moby = coll_output_megabot.moby;
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit) {
            g = &coll_output_megabot;
            if (g->moby != 0) {
                if (g->moby != pvars->unk_10) {
                    knockback = *(vu0_v4 *)&pvars->knockback;
                    vec_scale(&knockback, &knockback, 2.0f);
                    knockback.w = 5627.925f;
                    damage_info_fill(&blast_damage, moby, pvars->push_strength, pvars->damage, &knockback);
                    blast_damage.unk_18 = pvars->unk_34;
                    blast_damage.unk_19 = 1;
                    blast_damage.oclass = moby->oclass;
                    ball_damage(&g->pos, 0.3f, 0, moby->parent, &blast_damage);
                    moby_set_state(moby, 1, -1);
                    return;
                }
            } else {
                knockback = *(vu0_v4 *)&pvars->knockback;
                vec_scale(&knockback, &knockback, 3.0f);
                knockback.w = 5627.925f;
                damage_info_fill(&blast_damage, moby, pvars->push_strength, pvars->damage, &knockback);
                blast_damage.unk_18 = pvars->unk_34;
                blast_damage.unk_19 = 1;
                blast_damage.oclass = moby->oclass;
                ball_damage(&g->pos, 0.6f, 0, moby->parent, &blast_damage);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        *(vu0_v4 *)&moby->position = next_pos;
        return;
    case 1:
        slot = pvars->slot;
        if (slot != -1) {
            struct SoundSlot *entry = (struct SoundSlot *)(sound_slots_base + slot * 0x80);
            if (entry->owner == moby && entry->state != 0) {
                sound_stop(slot);
            }
        }
        pvars->slot = -1;
        moby_remove(moby);
        return;
    }
}
/* localdecomp:end func_L06_00358098 */

/* localdecomp:start func_L06_003584D0 */
extern struct Moby *moby_spawn(s32 a, s32 b);
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern void moby_update_bounds(struct Moby *m);
/* The Ninjabot's throw: spawns its projectile (class 0x169E) with owner a0, velocity a1,
   position a2, rotation a3, damage f and flags t0; t1 is stored at pvar +0x34. Returns the new
   moby or 0. */
struct Moby *ninjabot_throw(struct Moby *owner, void *velocity, void *pos, void *rotation, s32 damage_flags, s32 damage_kind, f32 damage) {
    struct Moby *projectile;
    struct NinjabotThrowVars *pvars;
    struct SoundSlot *sound_slot;
    projectile = moby_spawn(0x169E, 0x80);
    if (projectile != 0) {
        projectile->update_dist = 0xFF;
        projectile->draw_dist = 0xFF;
        projectile->in_view = 1;
        projectile->state = 0;
        pvars = projectile->pvar;
        projectile->light = owner->light;
        *(vu0_q *)&projectile->position = *(vu0_q *)pos;
        *(vu0_q *)&projectile->rotation = *(vu0_q *)rotation;
        projectile->parent = owner;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        pvars->owner = owner;
        pvars->damage = damage;
        pvars->unk_20 = 0.15f;
        pvars->damage_flags = damage_flags;
        pvars->damage_kind = damage_kind;
        projectile->scale = projectile->pclass->scale + projectile->pclass->scale;
        if (pvars->sound == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + pvars->sound * 0x80), sound_slot->owner != projectile) ||
            sound_slot->state == 0) {
            pvars->sound = moby_play_sound(0, 4, projectile);
        }
        pvars->unk_24 = 0;
        moby_update_bounds(projectile);
    }
    projectile->collision = 0;
    return projectile;
}
/* localdecomp:end func_L06_003584D0 */

/* localdecomp:start func_L06_00358630 */
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void megabot_shot_draw(struct Moby *);
__asm__(".extern D_L06_001DD360, 4");
extern f32 megabot_shot_grow_rate;
__asm__(".extern D_L06_001DD364, 4");
extern f32 megabot_shot_hit_radius;
__asm__(".extern D_L06_001DD368, 4");
extern f32 megabot_shot_damage_radius;
__asm__(".extern D_L06_001DD370, 4");
extern f32 megabot_shot_shrink_rate;
__asm__(".extern D_L06_001DD374, 4");
extern f32 megabot_shot_min_scale;

/* Update of the Megabot's gun shot: grows it, moves it by its velocity and, on hitting
   something, touching the hero or running out of time, deals damage, explodes in green and
   removes it. Also shrinks its size over time and queues its drawing. */
void megabot_shot_update(struct Moby *moby) {
    struct MegabotShotVars *pvars = moby->pvar;
    vu0_v4 next_pos;
    MegabotShotDamage damage;
    u8 *owner;
    struct Moby *hit_moby;
    s32 hit;
    f32 value;
    f32 min_size;

    if (pvars->unk_24 < 1.0f) {
        value = pvars->unk_24 + megabot_shot_grow_rate;
        pvars->unk_24 = value;
        if (1.0f < value) {
            pvars->unk_24 = 1.0f;
        }
    }
    vec_add_ba(&next_pos, &moby->position, pvars);
    damage_info_fill(&damage, pvars->owner, 0x10001, pvars->damage, pvars);
    damage.oclass = moby->oclass;
    vec_sub_ab(&damage.dir, &moby->position, (u8 *)pvars->owner + 0x10);
    damage.dir.z = 0.0f;
    vec_set_length(&damage.dir, &damage.dir, 2.0000002f);
    damage.unk_18 = 1;
    damage.dir.w = 5627.925f;
    damage.flags |= 1;
    owner = pvars->owner;
    moby_list_coll_on();
    hit = coll_line(&moby->position, &next_pos, 0, owner, &damage);
    if (hit) {
        hit_moby = coll_output_megabot.moby;
        if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
            hit_moby->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit || coll_sphere_push(&moby->position, megabot_shot_hit_radius, 1, pvars->owner) ||
        timer_tick((s32 *)pvars->unk_1C)) {
        ball_damage(&moby->position, megabot_shot_damage_radius, 0, pvars->owner, &damage);
        explosion_spawn(&moby->position, 0, 8, 5, 8, 8, 0, 0, 0.4f, 0.0f, 0.0f, 1.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x8EF738, 0x63F700, 0x7FFF40, 0x20FF00, 0x8FFF00,
                          0x64FF30, 0x7FA0FF60, 0x2800FF00, 0x64FF30, 0);
        moby_remove(moby);
        return;
    }
    moby->position = next_pos;
    if (timer_tick((s32 *)pvars->unk_28)) {
        min_size = megabot_shot_min_scale;
        if (min_size < pvars->min_size) {
            value = pvars->min_size - megabot_shot_shrink_rate;
            pvars->min_size = value;
            if (value < min_size) {
                pvars->min_size = min_size;
            }
        }
    }
    draw_callback_add(megabot_shot_draw, moby);
}
/* localdecomp:end func_L06_00358630 */

/* localdecomp:start func_L06_00358938 */
extern f32 vec_length_xy(f32 *v);
extern void mat3_from_euler_vu0(u8 *a, u8 *b);
extern s32 megabot_shot_lifetime;
__asm__(".extern D_L06_001DD358, 4");
extern f32 megabot_shot_start_scale;
__asm__(".extern D_L06_001DD35C, 4");
extern s32 megabot_shot_shrink_delay;
__asm__(".extern D_L06_001DD36C, 4");

/* Spawns a Megabot gun shot (class 0x1738) owned by a0 at a1 with velocity a2, turned to face
   its flight; a3 selects its texture, f12 its roll and f13 its damage. Returns the moby or 0. */
struct Moby *megabot_spawn_shot(struct Moby *owner, f32 *pos, f32 *velocity, s32 texture, f32 roll, f32 damage) {
    struct Moby *shot = (struct Moby *)moby_spawn(0x1738, 0x80);
    struct MegabotSpawnShotVars *pvars;
    s32 lifetime, size;
    f32 start_scale;

    if (shot != 0) {
        shot->update_dist = 0xFF;
        shot->state = 0;
        shot->draw_dist = 0xFF;
        shot->in_view = 1;
        pvars = shot->pvar;
        shot->light = owner->light;
        *(vu0_q *)&shot->position = *(vu0_q *)pos;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        lifetime = megabot_shot_lifetime;
        size = megabot_shot_shrink_delay;
        start_scale = megabot_shot_start_scale;
        pvars->unk_2C = 1.0f;
        pvars->size = size;
        pvars->owner = owner;
        pvars->texture = texture;
        pvars->damage = damage;
        pvars->start_scale = start_scale;
        pvars->unk_1C = (lifetime * 5 + 2) / 6;
        shot->rotation.x = roll;
        shot->rotation.z = fast_atan2(velocity[0], velocity[1]);
        shot->rotation.y = -fast_atan2(vec_length_xy(velocity), velocity[2]);
        mat3_from_euler_vu0((u8 *)shot->matrix, (u8 *)&shot->rotation);
    }
    return shot;
}
/* localdecomp:end func_L06_00358938 */


/* localdecomp:start func_L06_00358A70 */

extern f32 megabot_shot_near_distance;
__asm__(".extern D_L06_001DD378, 4");
extern f32 megabot_shot_near_scale;
__asm__(".extern D_L06_001DD37C, 4");
extern f32 megabot_shot_uv_scroll_speed;
__asm__(".extern D_L06_001DD380, 4");
extern f32 megabot_shot_quad_length_offsets[] __attribute__((section(".sdata")));
__asm__(".extern D_L06_001DD388, 8");
extern f32 megabot_shot_quad_width_offsets[] __attribute__((section(".sdata")));
extern f32 D_L06_001DD3A8_00358A70[] __attribute__((section(".sdata")));
__asm__(".extern D_L06_001DD3A8_00358A70, 8");
extern f32 D_L06_001DD3AC_00358A70[] __attribute__((section(".sdata")));
extern vu0_v4 camera_vectors_megabot;
extern Vec3f megabot_shot_vertices[] __attribute__((section(".sdata")));
extern u32 megabot_shot_vertex_colors[] __attribute__((section(".sdata")));
extern f32 megabot_shot_vertex_u[] __attribute__((section(".sdata")));
extern f32 megabot_shot_vertex_v[] __attribute__((section(".sdata")));
typedef struct {
    /* 0x00 */ f32 a, b, c;
} MegabotShotStripOffset;
extern MegabotShotStripOffset megabot_shot_strip_offsets[][4];

/* Draws a gun shot: a textured quad and five more 4-corner strips in two blend passes each, with
   a scrolling texture coordinate, sized by the shot's scale and reduced when close to the
   camera. */
void megabot_shot_draw(struct Moby *moby) {
    extern void packet_set_gs_register(s32, unsigned long);
    extern unsigned long fx_tex0(s32);
    extern void fx_strip_vu1_setup(void);
    extern f32 vec_distance(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void fx_strip(s32, void *, void *, void *, s32);
    struct MegabotShotVars *pvars = moby->pvar;
    vu0_v4 corner;
    vu0_v4 axis_offset;
    f32 scroll;
    f32 camera_dist;
    f32 near_scale;
    f32 width;
    f32 length;
    s32 i;
    s32 strip;
    s32 corner_index;

    scroll = pvars->unk_10 + megabot_shot_uv_scroll_speed;
    pvars->unk_10 = scroll - (f32)(s32)scroll;
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    fx_strip_vu1_setup();
    camera_dist = vec_distance(&moby->position, &camera_vectors_megabot);
    if (camera_dist < megabot_shot_near_distance) {
        near_scale = megabot_shot_near_scale + camera_dist / megabot_shot_near_distance * (1.0f - megabot_shot_near_scale);
    } else {
        near_scale = 1.0f;
    }
    width = pvars->min_size * near_scale;
    length = width * pvars->unk_24;
    for (i = 0; i < 4; i++) {
        vec_scale(&corner, moby->matrix, megabot_shot_quad_length_offsets[i * 2] * length);
        vec_scale(&axis_offset, &moby->matrix[1], megabot_shot_quad_width_offsets[i * 2] * width);
        vec_add_ab(&corner, &axis_offset, &corner);
        vec_add_ba(&corner, &corner, &moby->position);
        megabot_shot_vertices[i].x = corner.x;
        megabot_shot_vertices[i].y = corner.y;
        megabot_shot_vertices[i].z = corner.z;
        megabot_shot_vertex_colors[i] = 0xF0808080;
        megabot_shot_vertex_u[i * 2] = D_L06_001DD3A8_00358A70[i * 2];
        megabot_shot_vertex_v[i * 2] = D_L06_001DD3AC_00358A70[i * 2];
    }
    packet_set_gs_register(6, fx_tex0(pvars->unk_20 + 0x64));
    packet_set_gs_register(0x42, 0x800000006AUL);
    fx_strip(4, megabot_shot_vertices, megabot_shot_vertex_colors, megabot_shot_vertex_u, 1);
    for (i = 0; i < 4; i++) {
        megabot_shot_vertex_v[i * 2] += pvars->unk_10;
    }
    packet_set_gs_register(0x42, 0x8000000058UL);
    fx_strip(4, megabot_shot_vertices, megabot_shot_vertex_colors, megabot_shot_vertex_u, 1);
    packet_set_gs_register(6, fx_tex0(pvars->unk_20 + 0x65));
    for (strip = 0; strip < 5; strip++) {
        for (corner_index = 0; corner_index < 4; corner_index++) {
            vec_scale(&corner, moby->matrix, megabot_shot_strip_offsets[strip][corner_index].a * length);
            vec_scale(&axis_offset, &moby->matrix[1], megabot_shot_strip_offsets[strip][corner_index].b * width);
            vec_add_ab(&corner, &axis_offset, &corner);
            vec_scale(&axis_offset, &moby->matrix[2], megabot_shot_strip_offsets[strip][corner_index].c * width);
            vec_add_ab(&corner, &axis_offset, &corner);
            vec_add_ba(&corner, &corner, &moby->position);
            megabot_shot_vertices[corner_index].x = corner.x;
            megabot_shot_vertices[corner_index].y = corner.y;
            megabot_shot_vertices[corner_index].z = corner.z;
            megabot_shot_vertex_u[corner_index * 2] = D_L06_001DD3A8_00358A70[corner_index * 2];
            megabot_shot_vertex_v[corner_index * 2] = D_L06_001DD3AC_00358A70[corner_index * 2];
        }
        packet_set_gs_register(0x42, 0x800000006AUL);
        fx_strip(4, megabot_shot_vertices, megabot_shot_vertex_colors, megabot_shot_vertex_u, 1);
        for (i = 0; i < 4; i++) {
            megabot_shot_vertex_v[i * 2] += pvars->unk_10;
        }
        packet_set_gs_register(0x42, 0x8000000058UL);
        fx_strip(4, megabot_shot_vertices, megabot_shot_vertex_colors, megabot_shot_vertex_u, 1);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L06_00358A70 */

/* localdecomp:start func_L06_00358FF0 */
extern void draw_callback2_add(void *, void *);
extern void moby_set_state(struct Moby *m, s32 a, s32 b);
extern void moby_sounds_stop(void *, s32);
extern s32 sound_start(u8 *, s32, s32, s32, s32);
extern s32 megabot_mortar_pick_landing(struct Moby *a0, struct MegabotMortarVars *a1);
extern void megabot_mortar_exhaust(u8 *a0, struct MegabotMortarVars *a1);
struct MegabotMarkerShell;
extern void megabot_mortar_marker_draw(struct MegabotMarkerShell *);
extern s16 D_L06_001DD3D8;
extern s16 D_L06_001DD3DA;

/* Update of the mortar shell: it flies up and grows, picks a landing spot, shows a warning
   marker there, then drops from 24 units above it, explodes and is removed. State 1 launches, 2
   aims, 3 and 4 wait with the marker, 5 falls and 6 cleans up. */
void megabot_mortar_shell_update(struct Moby *moby) {
    struct MegabotMortarVars *pvars = moby->pvar;
    vu0_v4 next_pos;
    MegabotShellDamage damage;
    u8 *owner;
    struct Moby *hit_moby;
    s32 hit;
    f32 scale;
    f32 base_scale;

    switch (moby->state) {
    case 1:
        scale = (f32)pvars->timer / 100.0f;
        *(f32 *)&moby->scale = (moby->pclass->scale + moby->pclass->scale) * scale;
        *(s16 *)&pvars->unk_38 = (f32)D_L06_001DD3D8 * scale;
        pvars->unk_3A = (f32)D_L06_001DD3DA * scale;
        vec_add_ba(&next_pos, &moby->position, &pvars->push);
        moby->rotation.x = angle_add(moby->rotation.x, 0.11170108f);
        mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
        moby->position = next_pos;
        megabot_mortar_exhaust((u8 *)moby, pvars);
        if (timer_tick((s32 *)pvars)) {
            moby_set_state(moby, 2, -1);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->timer = 10;
        }
        break;
    case 2:
        if (timer_tick((s32 *)pvars)) {
            moby_set_state(moby, 3, -1);
            if (megabot_mortar_pick_landing((u8 *)moby, pvars) == 0) {
                moby_remove(moby);
            } else {
                pvars->timer = 60;
                sound_start(*(u8 **)&moby->pclass->sounds + 0x20, 0, 0, (s32)&pvars->spot, 0x400);
            }
        }
        break;
    case 3:
        draw_callback2_add(megabot_mortar_marker_draw, moby);
        if (timer_tick((s32 *)pvars)) {
            moby_set_state(moby, 4, -1);
            pvars->timer = 5;
        }
        break;
    case 4:
        draw_callback2_add(megabot_mortar_marker_draw, moby);
        if (timer_tick((s32 *)pvars)) {
            f32 *fall_dir;
            moby_set_state(moby, 5, -1);
            fall_dir = &pvars->push.x;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
            qzero(fall_dir);
            pvars->push.z = -pvars->unk_08;
            moby->rotation.z = fast_atan2(pvars->push.x, pvars->push.y);
            moby->rotation.y = -fast_atan2(vec_length_xy(fall_dir), pvars->push.z);
            mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
            moby->position = pvars->spot;
            moby->position.z += 24.0f;
            pvars->timer = 240;
        }
        break;
    case 5:
        draw_callback2_add(megabot_mortar_marker_draw, moby);
        base_scale = moby->pclass->scale;
        scale = moby->scale / base_scale + 0.06f;
        if (2.0f < scale)
            scale = 2.0f;
        *(f32 *)&moby->scale = base_scale * scale;
        scale = scale * 0.5f;
        *(s16 *)&pvars->unk_38 = (f32)D_L06_001DD3D8 * scale;
        pvars->unk_3A = (f32)D_L06_001DD3DA * scale;
        vec_add_ba(&next_pos, &moby->position, &pvars->push);
        damage_info_fill(&damage, moby->parent, 0x10001, pvars->damage, &pvars->push);
        damage.oclass = (u16)(moby)->oclass;
        vec_sub_ab(&damage.dir, &moby->position, &moby->parent->position);
        damage.dir.z = 0.0f;
        vec_set_length(&damage.dir, &damage.dir, 2.0000002f);
        damage.unk_18 = 3;
        damage.dir.w = 5627.925f;
        damage.flags |= 1;
        owner = moby->parent;
        moby_list_coll_on();
        hit = coll_line(&moby->position, &next_pos, 0, owner, &damage);
        if (hit) {
            hit_moby = (struct Moby *)coll_output_megabot.moby;
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_line(&moby->position, &next_pos, 0, moby->parent, &damage) ||
            coll_sphere_push(&moby->position, 0.2f, 1, moby->parent) || timer_tick((s32 *)pvars)) {
            ball_damage(&moby->position, 1.5f, 0, moby->parent, &damage);
            moby_play_sound(0, 0, moby);
            explosion_spawn(&moby->position, 1, 0xF, 0xA, 0xA, 0xA, 0x19, 1, 0.75f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 6, -1);
        } else {
            moby->position = next_pos;
            megabot_mortar_exhaust((u8 *)moby, pvars);
        }
        break;
    case 6:
        if (moby_state_entered(moby))
            pvars->timer = 60;
        if (timer_tick((s32 *)pvars))
            moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L06_00358FF0 */

/* localdecomp:start func_L06_00359650 */

extern f32 vec_length(f32 *v);
extern f32 rand_angle(void);
extern void copy_memory_aligned(void *d, void *s, s32 n);
extern s32 megabot_shell_exhaust_params;
__asm__(".extern D_L06_001DD3D0, 4");

/* Spawns a mortar shell (class 0x1747) for owner a0 at a1 with velocity a2. f is its damage,
   stored negated when a3 is set to mark a shell aimed straight at the target. */
struct Moby *megabot_spawn_mortar_shell(struct LaserRecord *owner, u8 *pos, f32 *velocity, s32 aim_direct, f32 damage) {
    struct Moby *shell;
    struct MegabotSpawnMortarShellVars *pvars;

    shell = moby_spawn(5959, 128);
    if (shell != 0) {
        shell->update_dist = 255;
        shell->draw_dist = 255;
        shell->in_view = 1;
        shell->parent = (struct Moby *)owner;
        shell->state = 0;
        pvars = shell->pvar;
        shell->light = owner->light;
        *(vu0_q *)&shell->position = *(vu0_q *)pos;
        *(vu0_q *)&pvars->unk_10 = *(vu0_q *)velocity;
        pvars->length = vec_length(velocity);
        pvars->damage = damage;
        if (aim_direct != 0) {
            pvars->damage = -damage;
        }
        moby_set_state(shell, 1, -1);
        pvars->unk_00 = 100;
        shell->rotation.x = rand_angle();
        shell->rotation.z = fast_atan2(velocity[0], velocity[1]);
        shell->rotation.y = -fast_atan2(vec_length_xy(velocity), velocity[2]);
        mat3_from_euler_vu0(shell->matrix, &shell->rotation);
        shell->scale = shell->pclass->scale + shell->pclass->scale;
        copy_memory_aligned(pvars->unk_30, &megabot_shell_exhaust_params, 16);
        moby_update_bounds(shell);
    }
    return shell;
}
/* localdecomp:end func_L06_00359650 */

/* localdecomp:start func_L06_003597A0 */
extern f32 ground_l04_height_below(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern vu0_v4 coll_hit_point_phoenix_attack;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ vu0_v4 *target;
} MegabotMortarPickLandingVars;


/* Chooses where a mortar shell lands, using the owner's target: the target itself for a direct
   shell, otherwise a random point 1.75 units around it that is clear of the owner and has open
   sky. Stores it in the pvars and returns 1, or 0 if there is none. */
s32 megabot_mortar_pick_landing(struct Moby *shell, struct MegabotMortarVars *pvars) {
    vu0_v4 spot;
    vu0_v4 to_spot;
    vu0_v4 best_spot;
    vu0_v4 *target;
    f32 angle;
    f32 height;
    s32 i;

    target = ((MegabotMortarPickLandingVars *)shell->parent->pvar)->target;
    if (pvars->damage < 0.0f) {
        pvars->damage = -pvars->damage;
        spot = *target;
        if (4.0f < dist2_xy(*(u8 **)&shell->parent + 0x10, &spot)) {
            spot.z += 0.5f;
            height = ground_l04_height_below(&spot);
            if (target->z + 64.0f <= height) {
                spot.z = raycast_down_height_front(&spot, 0, 0, 0.0f);
                pvars->spot = spot;
                pvars->spot.z += 0.1f;
                return 1;
            }
        }
    }
    best_spot.z = -1.0f;
    for (i = 0; i < 8; i++) {
        angle = rand_angle();
        spot.x = fast_cos(angle) * 1.75f;
        spot.y = fast_sin(angle) * 1.75f;
        spot.z = 0.0f;
        vec_add_ab(&spot, &spot, target);
        if (dist2_xy(*(u8 **)&shell->parent + 0x10, &spot) < 4.0f) {
            continue;
        }
        if (coll_line(target, &spot, 2, 0, 0)) {
            vec_sub_ab(&to_spot, &spot, target);
            vec_set_length(&spot, &to_spot, -0.8f);
            vec_add_ab(&spot, &spot, &coll_hit_point_phoenix_attack);
        }
        spot.z += 0.5f;
        height = ground_l04_height_below(&spot);
        if (height < target->z + 64.0f) {
            continue;
        }
        height = raycast_down_height_front(&spot, 0, 0, 0.0f);
        spot.z = height;
        if (2.5f < target->z - height && best_spot.z < height) {
            best_spot = spot;
        }
        pvars->spot = spot;
        pvars->spot.z += 0.1f;
        return 1;
    }
    if (0.0f <= best_spot.z) {
        pvars->spot = best_spot;
        pvars->spot.z += 0.1f;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003597A0 */

/* localdecomp:start func_L06_00359A88 */
extern void particle_spawn_jet(void *, void *, void *, void *, s32);
/* Emits one exhaust particle behind a flying mortar shell, with a slightly random velocity
   backwards. */
void megabot_mortar_exhaust(u8 *shell, struct MegabotMortarVars *pvars) {
    vu0_v4 offset;
    vu0_v4 velocity;
    velocity.x = rand_range(-1.0f, -0.9f) * pvars->unk_08;
    velocity.y = rand_range(-0.05f, 0.05f) * pvars->unk_08;
    velocity.z = rand_range(-0.05f, 0.05f) * pvars->unk_08;
    vec_sub_ba(&offset, shell + 0x10, &pvars->push);
    particle_spawn_jet(shell, &offset, &velocity, pvars->config, 1);
}
/* localdecomp:end func_L06_00359A88 */

/* localdecomp:start func_L06_00359B60 */
extern f32 quad_corner_offsets_x[] __attribute__((section(".sdata")));
__asm__(".extern D_L06_001DD400, 32");
extern f32 quad_corner_offsets_y[] __attribute__((section(".sdata")));
__asm__(".extern D_L06_001DD404, 28");

/* Writes the four corners of a square around the center at a0+0x20 to a1, rotated by angle and
   scaled. */
void quad_set_rotated_corners(struct Moby *a0, u8 *corners, f32 scale, f32 angle) {
    f32 s = fast_cos(angle);
    f32 c = fast_sin(angle);
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 x = quad_corner_offsets_x[i * 2];
        f32 y = quad_corner_offsets_y[i * 2];
        *(vu0_q *)corners = *(vu0_q *)&a0->state;
        ((vu0_v4 *) corners)->x += (x * s - y * c) * scale;
        ((vu0_v4 *) corners)->y += (y * s + x * c) * scale;
        corners += 0x10;
    }
}
/* localdecomp:end func_L06_00359B60 */

/* localdecomp:start func_L06_00359C38 */
extern s32 colour_lerp(s32, s32, f32);
/* Sets the four vertex colors at a0+0x40 to the blend of colors a1 and a2 by factor f. */
void quad_set_blended_color(u8 *quad, s32 color_from, s32 color_to, f32 blend) {
    s32 *color = (s32 *)(quad + 64);
    s32 i;
    for (i = 3; i >= 0; i--) {
        *color++ = colour_lerp(color_from, color_to, blend);
    }
}
/* localdecomp:end func_L06_00359C38 */

/* localdecomp:start func_L06_00359CA8 */
/* from rac4-decomp's func_L05_004D6808, renamed */
void quad_set_color(s32 quad, s32 color) {
    u32 dest;
    s32 i;
    dest = (u32)(quad + 0x4C);
    i = 3;
    do {
        *(s32 *)dest = color;
        i -= 1;
        dest -= 4;
    } while (i >= 0);
}
/* localdecomp:end func_L06_00359CA8 */

/* localdecomp:start func_L06_00359CD0 */
/* from `drop_target_marker_draw` (level 20's sibling of this function) */
typedef struct MegabotMarkerUv {
    /* 0x00 */ f32 u, v;
} MegabotMarkerUv;
typedef struct MegabotMarkerQuad {
    u8 vertices[0x50];
    MegabotMarkerUv uv[4];
    unsigned long regs[4];
} MegabotMarkerQuad;
typedef struct MegabotMarkerContext {
    /* 0x00 */ u8 bytes[0x40];
} MegabotMarkerContext;
typedef struct MegabotMarkerVars {
    /* 0x00 */ s32 timer;
} MegabotMarkerVars;
typedef struct MegabotMarkerShell {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[0x47];
    /* 0x68 */ MegabotMarkerVars *data;
    /* 0x6C */ u8 pad6C[0x84];
    /* 0xF0 */ f32 angle;
} MegabotMarkerShell;
extern f32 megabot_marker_uvs_u[] __attribute__((section(".sdata")));
__asm__(".extern D_L06_001DD3E0, 32");
extern f32 megabot_marker_uvs_v[] __attribute__((section(".sdata")));
__asm__(".extern D_L06_001DD3E4, 28");
extern void mat4_identity(MegabotMarkerContext *);
extern unsigned long fx_tex0(s32);
extern void quad_set_blended_color(u8 *a0, s32 a1, s32 a2, f32 f);
extern void quad_set_rotated_corners(struct Moby *a0, u8 *a1, f32 scale, f32 angle);
extern void fx_quad_draw(MegabotMarkerQuad *, MegabotMarkerContext *, s32);
extern void quad_set_color(s32 arg0, s32 arg1);
/* Draws the mortar's landing marker from state 3 on: several spinning, color-blended squares
   while the warning timer runs, then a single steady square. */
void megabot_mortar_marker_draw(MegabotMarkerShell *shell) {
    MegabotMarkerQuad quad;
    MegabotMarkerContext ctx;
    MegabotMarkerVars *pvars;
    f32 progress, blend, fade;
    s32 i;
    pvars = shell->data;
    if (shell->state < 3) return;
    if (shell->state == 3) progress = 1.0f - (f32)pvars->timer / 60.0f;
    else progress = 1.0f;
    mat4_identity(&ctx);
    quad.regs[1] = fx_tex0(0x27);
    quad.regs[2] = 0xFF9000000260UL;
    quad.regs[3] = 0x8000000048UL;
    quad.regs[0] = 0;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = megabot_marker_uvs_u[i * 2];
        quad.uv[i].v = megabot_marker_uvs_v[i * 2];
    }
    switch (shell->state) {
    case 3:
        if (progress >= 0.0f && progress < 0.5f) {
            blend = (progress - 0.0f) * 2.0f;
            quad_set_blended_color((u8 *)&quad, 0x20C03030, 0x80C03030, blend);
            fade = 1.0f - blend;
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f + fade * 0.8f * 0.5f, shell->angle + fade * DEG_TO_RAD(45.0f));
            fx_quad_draw(&quad, &ctx, 0);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f - fade * 0.8f * 0.5f, shell->angle + fade * -DEG_TO_RAD(45.0f));
            fx_quad_draw(&quad, &ctx, 0);
        }
        if (progress >= 0.5f && progress < 0.9f) {
            blend = (progress - 0.5f) / 0.3999999761581421f;
            quad_set_blended_color((u8 *)&quad, 0x6000F0F0, 0x0000F0F0, blend);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f + blend * 0.8f * 0.05f, shell->angle);
            fx_quad_draw(&quad, &ctx, 0);
        }
        if (progress >= 0.5f && progress < 1.0f) {
            blend = (progress - 0.5f) * 2.0f;
            quad_set_blended_color((u8 *)&quad, 0x80800080, 0x04F00060, blend);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f + blend * 0.8f * 0.25f, shell->angle + blend * (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME));
            fx_quad_draw(&quad, &ctx, 0);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f - blend * 0.8f * 0.25f, shell->angle + blend * -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME));
            fx_quad_draw(&quad, &ctx, 0);
        }
        if (progress >= 0.5f && progress < 0.7f) {
            quad_set_blended_color((u8 *)&quad, 0x102040D0, 0x802050F0, (progress - 0.5f) / 0.19999998807907104f);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f, shell->angle);
            fx_quad_draw(&quad, &ctx, 0);
        }
        if (progress < 0.7f) break;
    case 4:
    case 5:
        quad_set_color((s32)&quad, 0x802050F0);
        quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f, shell->angle);
        fx_quad_draw(&quad, &ctx, 0);
        break;
    }
}
/* localdecomp:end func_L06_00359CD0 */
