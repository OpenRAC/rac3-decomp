#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/collision/collision_material_is_hazard.h"
#include "pvars/shared_collision.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/shared_effects_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_system.h"
#include "structs/weapon.h"
#include "structs/collision_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef struct {
    u8 pad[0x38];
    f32 unk_38;
    u8 pad3C[0x180 - 0x3C];
    vu0_q unk_180;
    vu0_q unk_190;
    vu0_q unk_1A0;
    u8 pad1B0[0x1D0 - 0x1B0];
    s32 unk_1D0;
} AgentGoalVars;
typedef struct {
    u8 pad0[1724];
    s32 idx;
    s32 arr[1];
} TransportStopChunkList;
typedef struct {
    u8 unk_00[0x24];
    s32 moby_group_index;
    u8 unk_28[0x698];
    s32 a1728[36];
    s32 a1872[4];
} TransportFlightChunks;
typedef struct TransportSquadMoby TransportSquadMoby;
typedef struct {
    u8 pad0[80];
    s32 link;
    u8 pad84[1360 - 84];
    TransportSquadMoby *child;
} TransportSquadVars;
struct TransportSquadMoby {
    u8 pad0[32];
    u8 state;
    u8 pad21[52 - 33];
    u16 flags;
    u8 pad36[104 - 54];
    TransportSquadVars *vars;
    u8 pad6C[152 - 108];
    s32 collision;
    u8 pad9C[256 - 156];
};

LINKER_REMNANT("asm/levels", func_L01_003BE598);

/* localdecomp:start func_L01_003BE5A0 */
#include "vu0.h"
extern f32 loose_object_gravity_scale;
extern f32 loose_object_fade_frames;
__asm__(".extern D_L01_001DEB80, 4");
__asm__(".extern D_L01_001DEB84, 4");
extern s32 hero_moby[];
extern struct CollResolvedPosition coll_resolved_position;
extern vu0_v4 coll_hit_point_l01;
/* Update of a loose object thrown into the world. State 0 flies it under gravity, spinning and
   bouncing, until it is slow enough to rest (state 1) or its timer runs out or it leaves the
   level; state 1 keeps it on the ground or moving platform below; state 2 also fades it out and
   then removes it. */
void loose_object_update(struct Moby *moby) {
    extern f32 angle_add(f32, f32);
    extern void offset_down_gravity(void *, void *, void *, f32);
    extern s32 coll_sphere_push(void *, s32, s32, f32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, struct Moby *, s32);
    extern f32 vec_length(void *);
    extern s32 timer_tick(void *);
    extern s32 moby_state_entered(struct Moby *);
    extern void moby_carry_pose(struct Moby *, struct Moby *, void *, void *, void *, void *);
    extern void moby_set_state(struct Moby *, s32, s32);
    extern s32 lerp_int(s32, s32, f32);
    extern void moby_remove(struct Moby *);
    AgentProbeVector probe_top, probe_bottom;
    struct LooseObjectVars *vars = moby->pvar;
    f32 *velocity;
    u8 *position;
    u8 *ground_pos;
    u8 *normal;
    f32 fade;
    s32 one = 1;
    struct LooseObjectHit *hit;
    struct Moby *platform;
    switch (moby->state) {
    case 0:
        position = &moby->position;
        probe_top.q = *(vu0_q *)position;
        velocity = (f32 *)(vars->unk_20);
        moby->rotation.z = angle_add(moby->rotation.z, vars->angle);
        vec_add_ab(position, position, velocity);
        offset_down_gravity(position, velocity, velocity, loose_object_gravity_scale * 0.00040000002f);
        if (coll_sphere_push(position, 4, hero_moby[0], 0.07f)) {
            *(vu0_q *)position = coll_resolved_position.position;
            normal = (u8 *)&coll_resolved_position.normal;
            if (vec3_dot(velocity, normal) < 0.0f) {
                vec_reflect(velocity, velocity, normal);
                vec_scale(velocity, velocity, 0.15f);
            }
            goto speed_check;
        } else if (coll_line(&probe_top, position, 2, 0, 0)) {
            *(vu0_q *)position = *(vu0_q *)&coll_hit_point_l01;
            vec_reflect(velocity, velocity, (u8 *)&coll_hit_point_l01 + 0x20);
            vec_scale(velocity, velocity, 0.15f);
speed_check:
            if (vec_length(velocity) < 0.014f) {
                moby->state = one;
                break;
            }
        }
        if (timer_tick(vars) || moby->position.x < 2.0f || moby->position.x > 1021.0f ||
            moby->position.y < 2.0f || moby->position.y > 1021.0f ||
            moby->position.z < 2.0f) goto destroy;
        if (!(moby->position.z > 1021.0f)) break;
        goto destroy;
    case 1:
        if (moby_state_entered(moby)) {
            probe_top.q = *(vu0_q *)&moby->position;
            probe_top.f[2] += 1.0f;
            probe_bottom.q = probe_top.q;
            probe_bottom.f[2] = 0.0f;
            if (coll_line(&probe_top, &probe_bottom, 0, (struct Moby *)moby, 0)) moby->position.z = coll_hit_point_l01.z + 0.057f;
        } else {
            ground_pos = &moby->position;
            probe_top.q = *(vu0_q *)ground_pos;
            probe_top.f[2] += 1.0f;
            probe_bottom.q = probe_top.q;
            probe_bottom.f[2] = 0.0f;
            if (coll_line(&probe_top, &probe_bottom, 0, (struct Moby *)moby, 0)) {
                /* The collision record starts 0x20 bytes before its position vector. */
                hit = (u8 *)&coll_hit_point_l01 - 0x20;
                platform = hit->platform;
                if (platform != 0) moby_carry_pose(moby, platform, ground_pos, &moby->rotation, ground_pos, &moby->rotation);
                else moby->position.z = hit->unk_28 + 0.057f;
            }
        }
        if (moby->behavior == 1) moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) moby->mode_flags |= 0x2800;
        ground_pos = &moby->position;
        probe_top.q = *(vu0_q *)ground_pos;
        probe_top.f[2] += 1.0f;
        probe_bottom.q = probe_top.q;
        probe_bottom.f[2] = 0.0f;
        if (coll_line(&probe_top, &probe_bottom, 0, (struct Moby *)moby, 0)) {
            hit = (u8 *)&coll_hit_point_l01 - 0x20;
            platform = hit->platform;
            if (platform != 0) moby_carry_pose(moby, platform, ground_pos, &moby->rotation, ground_pos, &moby->rotation);
            else moby->position.z = hit->unk_28 + 0.057f;
        }
        fade = (f32)moby->state_time / loose_object_fade_frames;
        fade = 1.0f < fade ? 1.0f : fade;
        moby->opacity = lerp_int(128, 0, fade);
        if (moby->opacity < 2) {
destroy:
            moby_remove(moby);
            return;
        }
        break;
    }
    (moby->state_time)++;
}
/* localdecomp:end func_L01_003BE5A0 */

LINKER_REMNANT("asm/levels", func_L01_003BEA58);

/* localdecomp:start func_L01_003BEA60 */

extern s32 gravity_cylinder_mode;
extern s16 hero_on_gravity_boots[];

/*
 * Returns 1 when the moby's pvar word is 2, or `gravity_cylinder_mode` (cylinder gravity) or the
 * hero halfword is set; agents then turn with the local up (probably a gravity surface).
 */
s32 agent_on_gravity_surface(struct Moby *moby) {
    struct AgentOnGravitySurfaceVars *vars = moby->pvar;
    if ((vars != 0 && vars->unk_108 == 2) || gravity_cylinder_mode != 0 || hero_on_gravity_boots[0] != 0) return 1;
    return 0;
}
/* localdecomp:end func_L01_003BEA60 */

/* localdecomp:start func_L01_003BEAA0 */
extern s32 level_custom_gravity;
/* Returns the level's word at `level_custom_gravity`, which agents treat as a special gravity mode
   (probably). */
s32 level_custom_gravity_get(void) {
    return level_custom_gravity;
}
/* localdecomp:end func_L01_003BEAA0 */

/* localdecomp:start func_L01_003BEAA8 */
/* Returns 1 for collision materials 0, 1, 11, 13 and 14, the ones an agent cannot survive on
   (probably water and other hazards). */
s32 collision_material_is_hazard(u32 material) {
    s32 is_hazard = 0;
    if (material < 2 || material == 11 || material == 13 || material == 14) {
        is_hazard = 1;
    }
    return is_hazard;
}
/* localdecomp:end func_L01_003BEAA8 */

/* localdecomp:start func_L01_003BEAE0 */
struct AgentVarsLocal;
typedef struct AgentMoby {
    u8 pad0[0x10];
    AgentProbeVector pos;
    u8 state;
    u8 pad21[2];
    u8 unk_23;
    AgentClassCollision *unk_24;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0xA];
    u8 pad40[2];
    u8 anim;
    u8 unk_43;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 unk_60;
    u8 pad61[7];
    struct AgentVarsLocal *vars;
    u8 pad6C[0xC];
    u32 unk_78;
    u8 pad7C[0x1C];
    s32 collision;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0xC];
    s32 parent;
    u8 padBC[4];
    vu0_q unk_C0;
    vu0_q unk_D0;
    vu0_q unk_E0;
    AgentProbeVector rot;
} AgentMoby;
typedef struct AgentVarsLocal {
    u8 pad0[0x30];
    f32 unk_30;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    u8 pad44[0x18];
    s32 unk_5C;
    f32 unk_60;
    f32 unk_64;
    s32 unk_68;
    u8 pad6C[0xB4];
    vu0_q pos;
    u8 pad130[4];
    u8 goal2[8];
    s32 on_slot;
    AgentMoby *target;
    s32 life_frames;
    u8 pad148[4];
    f32 saved;
    s32 unk_150;
    u8 pad154[8];
    s16 side_slot;
    u8 pad15E[2];
    AgentProbeVector wander_point;
    AgentProbeVector start_position;
    AgentProbeVector destination;
    AgentProbeVector goal;
    AgentProbeVector unk_1A0;
    u8 pad1B0[0x10];
    s32 unk_1C0;
    u8 pad1C4[4];
    f32 vel_x;
    f32 drop_z;
    AgentMoby *follow;
    f32 unk_1D4;
    u8 pad1D8[0x128];
    AgentMoby *shot_target;
    u8 goal22[4];
    s32 slot;
    u8 pad30C[4];
    f32 unk_310;
    f32 unk_314;
    u8 pad318[8];
    AgentProbeVector target2;
    u8 rate[0xC];
    s32 timer;
    s32 timer2;
    s32 timer3;
} AgentVars;
extern struct Hero hero_003BEAE0;
extern s32 agent_slots[2];
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern vu0_q hero_side_points[] __attribute__((section(".sdata")));
extern vu0_v4 camera_position[];
extern u8 *D_L01_002210B4[];
extern s32 agent_shared_ammo;
extern s32 frame_counter;

extern s32 agent_tick(void *);
extern s32 level_custom_gravity_get_003BEAE0(void);
extern void agent_remove(struct Moby *);
extern void agent_end(struct Moby *);
extern void agent_path_find(struct Moby *, f32);
extern void agent_take_goal_if_clear(struct Moby *);
extern s32 agent_drop_check_003BEAE0(u8 *);
extern void agent_jets_emit(AgentSpawnView *);
extern u8 *agent_comet_spawn(void *, s32, void *, void *, s32, s32);
extern s32 coll_line(void *, void *, s32, struct Moby *, s32);
extern s32 coll_sphere_push(void *, s32, s32, f32);
extern s32 collision_hit_material(void);
extern s32 timer_tick(void *);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern void mat4_from_mat3(void *, void *);
extern f32 angle_add(f32, f32);
extern s32 sphere_frustum_classify(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void raycast_to_gravity_center_front(void *, void *, s32, f32, void *);
extern void vec_spring(void *, void *, void *, f32, f32, f32);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void matrix_to_angles(void *, void *);
extern void vec_jitter(vu0_q *, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 moby_state_entered(struct Moby *);
extern void walker_step(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_gravity_move_to(void *, void *);
extern s32 walker_frame_move_to(void *, void *);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void gravity_up(u8 *, u8 *);
extern void vec_copy_unless_flag(void *, void *);
extern void target_mark_draw(void *, void *, s32);
extern s32 hero_ground_carry_check(void);
extern s32 random_next(void);

/* Update of an Agents of Doom agent, after its targeting tick. While walking it idles, wanders,
   follows the hero, chases its target and jumps between heights; while on one of the hero's
   slots (from V4) it appears, flies to the slot, hovers there and jumps down. It also counts
   down the agent's lifetime and removes it when it is too far from the hero or on a hazard. */
void agent_update(AgentMoby *moby) {
    AgentVars *vars = moby->vars;
    AgentProbeVector point;
    AgentProbeVector offset;
    AgentProbeVector point2;

    if (agent_tick(moby)) {
        agent_remove(moby);
        return;
    }
    if (vars->on_slot == 0) {
        switch (moby->state) {
        case 13:
            if (timer_tick(&vars->timer2) || vars->target == 0) {
                if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state(moby, 12, -1);
            } else {
                walker_set_params(moby, 0.00173333345f, vars->unk_310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                target_mark_draw(&point, vars->target, 0);
                walker_frame_move_to(moby, &point);
            }
            break;
        case 17: {
            s32 hit;
            agent_jets_emit((AgentSpawnView *)moby);
            hit = 0;
            moby->speed = 1.0f;
            if (moby->anim == 5) {
                if (anim_frame_reached(moby, 59.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->unk_43 != hit) moby_anim_blend(moby, 1, 0, 3);
                    } else {
                        if (moby->unk_43 != 4) moby_anim_blend(moby, 4, 0, 3);
                    }
                }
            }
            if (moby->anim == 4) {
                if (anim_frame_reached(moby, 30.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->unk_43 != hit) moby_anim_blend(moby, 1, 0, 3);
                    } else {
                        if (moby->unk_43 != 5) moby_anim_blend(moby, 5, 0, 3);
                    }
                }
            }
            if (moby->anim == 1) {
                if (anim_frame_reached(moby, 35.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->unk_43 != 5) moby_anim_blend(moby, 5, 0, 3);
                    } else {
                        if (moby->unk_43 != 4) moby_anim_blend(moby, 4, 0, 3);
                    }
                }
            }
            if (hit) {
                if (1.5f < vec_distance(&moby->pos, &hero_003BEAE0.pos)) {
                    if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                    moby_set_state(moby, 12, -1);
                    moby->speed = 3.0f;
                }
            }
            break;
        }
        case 12:
            moby->flags |= 0x100;
            vars->unk_34 = 0.25f;
            vars->unk_68 |= 4;
            vars->unk_64 = 0.5f;
            vars->unk_30 = 0.25f;
            vars->unk_60 = 2.09439516f;
            vars->unk_38 = 0.75f;
            vars->unk_3C = 1.0f;
            vars->unk_5C = 0;
            vars->unk_40 = 6.28318548f;
            walker_set_params(moby, 0.00173333345f, vars->unk_310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            walker_frame_move_to(moby, &hero_003BEAE0.pos);
            if (vec_distance(&moby->pos, &hero_003BEAE0.pos) < 1.75f) {
                if (vars->target == 0) {
                    if (moby->unk_43 != 5) moby_anim_blend(moby, 5, 0, 8);
                    moby_set_state(moby, 17, -1);
                    moby->speed = 0.5f;
                }
            }
            break;
        case 15:
            if (timer_tick(&vars->timer2) || vars->target == 0) {
                if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state(moby, 14, -1);
            } else {
                walker_set_params(moby, 0.00520000048f, vars->unk_310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                target_mark_draw(&point, vars->target, 0);
                walker_gravity_move_to(moby, &point);
                raycast_to_gravity_center_front(&moby->pos, &moby->pos, 0, 0.5f, 0);
            }
            break;
        case 14: {
            vu0_q *pp;
            moby->flags |= 0x100;
            pp = &moby->pos.q;
            vars->unk_68 |= 1;
            walker_set_params(moby, 0.00520000048f, vars->unk_310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            walker_gravity_move_to(moby, &hero_003BEAE0.pos);
            raycast_to_gravity_center_front(pp, pp, 0, 0.5f, 0);
            if (vec_distance(pp, &hero_003BEAE0.pos) < 1.0f) {
                if (moby->unk_43 != 5) moby_anim_blend(moby, 5, 0, 8);
                moby_set_state(moby, 0, -1);
                moby->speed = 0.5f;
            }
            break;
        }
        case 3: {
            s32 mode;
            f32 ang;
            f32 *yp;
            AgentProbeVector *vp;
            if (hero_003BEAE0.gravity_boots_on != 0) {
                moby_set_state(moby, 12, -1);
                break;
            }
            if (level_custom_gravity_get_003BEAE0()) {
                moby_set_state(moby, 14, -1);
                break;
            }
            if (moby_state_entered(moby)) {
                AgentMoby *p = (struct AgentMoby *)hero_003BEAE0.body_moby;
                vars->follow = p;
                vars->goal.q = p->pos.q;
                vars->destination.q = p->pos.q;
                vars->unk_1A0.q = p->pos.q;
                agent_path_find((struct Moby *)moby, 12.0f);
                vars->start_position.q = moby->pos.q;
                walker_set_params(moby, 0.00520000048f, vars->unk_310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            }
            mode = agent_drop_check_003BEAE0((u8 *)moby);
            if (mode == 0) {
                agent_take_goal_if_clear((struct Moby *)moby);
                point.q = *(vu0_q *)&hero_003BEAE0.pos;
                if (vec_distance_xy(&vars->unk_1A0, &point) > 1.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->unk_1A0.q = vars->follow->pos.q;
                    agent_path_find((struct Moby *)moby, 12.0f);
                    vars->start_position.q = moby->pos.q;
                    vars->unk_1C0 = 0;
                }
                vp = &vars->destination;
                if (vec_distance_xy(&moby->pos, vp) < 0.75f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->unk_1A0.q = vars->follow->pos.q;
                    agent_path_find((struct Moby *)moby, 12.0f);
                    vars->start_position.q = moby->pos.q;
                    vars->unk_1C0 = 0;
                }
                if (vec_distance_xy(&moby->pos, &vars->start_position) > 4.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->unk_1A0.q = vars->follow->pos.q;
                    agent_path_find((struct Moby *)moby, 12.0f);
                    vars->start_position.q = moby->pos.q;
                    vars->unk_1C0 = 0;
                }
                vars->goal.q = vars->follow->pos.q;
                yp = &moby->rot.f[2];
                walker_step(moby, vp, moby->rot.f[2]);
                ang = fast_atan2(vars->destination.f[0] - moby->pos.f[0], vars->destination.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->goal2, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (vec_distance_xy(&moby->pos, &hero_003BEAE0.pos) < rand_range(1.0f, 4.0f)) {
                if (moby->unk_43 != 5) moby_anim_blend(moby, 5, 0, 8);
                moby_set_state(moby, 0, -1);
                moby->speed = 0.5f;
            }
            if (mode == 1) {
                if (vars->drop_z <= moby->pos.f[2] || fabs_asm(moby->pos.f[2] - vars->drop_z) < 0.5f) {
                    moby_set_state(moby, 9, -1);
                } else {
                    moby_set_state(moby, 10, -1);
                }
                if (moby->unk_43 != 8) moby_anim_blend(moby, 8, 0, 7);
            } else if (mode == 2) {
                u8 x;
                if (vars->side_slot != -1) agent_slots[vars->side_slot] = 0;
                x = weapon_table_l01[item_weapon_rows[87]].level;
                if (x != 0) if (x < 4) {
                    struct AgentRecord *e = agent_comet_spawn(moby, vars->slot, &moby->pos, hero_003BEAE0.body_moby->matrix, 1, 0);
                    if (e) e->parent = moby->parent;
                }
                agent_end(moby);
            }
            break;
        }
        case 9: {
            f32 d;
            struct DamageRecord *s;
            vu0_q *pp;
            agent_jets_emit((AgentSpawnView *)moby);
            pp = &moby->pos.q;
            point.q = moby->pos.q;
            if (moby_state_entered(moby)) {
                vars->vel_x = 0;
                vars->unk_1D4 = moby->pos.f[2];
                vars->wander_point.f[2] = vars->drop_z;
                vars->unk_150 = 0;
            }
            if (vars->target) {
                s = moby_damage_record(vars->target);
                if (vec_distance_xy(pp, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                    vars->target->state != 0xFD && s && *(f32 *)s > 0.0f && !(vars->target->flags & 2) &&
                    vars->target->oclass != 0x1AE6) {
                    u8 x;
                    if (vars->side_slot != -1) agent_slots[vars->side_slot] = 0;
                    x = weapon_table_l01[item_weapon_rows[87]].level;
                    if (x != 0) if (x < 4) {
                        struct AgentRecord *e = agent_comet_spawn(moby, vars->slot, pp, hero_003BEAE0.body_moby->matrix, 1, 0);
                        if (e) e->parent = moby->parent;
                    }
                    agent_end(moby);
                    break;
                }
            }
            d = moby_anim_frame_number(moby);
            if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
                moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
                if (moby->pos.f[2] != vars->drop_z) {
                    f32 k = 0.200000018f;
                    offset.f[0] = fast_cos(moby->rot.f[2]) * k;
                    offset.f[1] = fast_sin(moby->rot.f[2]) * k;
                    offset.f[2] = 0;
                    vec_add_ab(&point, &point, &offset);
                }
            }
            if (moby->unk_43 == 6) {
                if (fabs_asm(vars->drop_z - moby->pos.f[2]) <= 1.35000002f) {
                    if (moby->anim == 6) moby_anim_blend(moby, 7, 0, 0);
                    else moby_anim_blend(moby, 7, 0, 7);
                } else if (moby->anim != 6) {
                    approach_eased(&point.f[2], &vars->vel_x, vars->drop_z, 0.00200000009f, 0.00400000019f, 0.0800000057f);
                } else {
                    approach_eased(&point.f[2], &vars->vel_x, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
            }
            if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= moby_anim_frame_number(moby) && moby->anim == moby->unk_43) {
                    approach_eased(&point.f[2], &vars->vel_x, vars->unk_1D4 + 1.35000002f, 0.0280000009f, 0.00800000038f, 0.600000024f);
                }
                if (moby->unk_60 & 2) {
                    vars->vel_x = 0;
                    if (moby->unk_43 != 6) moby_anim_blend(moby, 6, 0, 12);
                }
            }
            if (moby->anim == 7) {
                if (moby_anim_frame_number(moby) <= 28.0f) {
                    approach_eased(&point.f[2], &vars->vel_x, vars->drop_z, 0.0120000001f, 0.0400000028f, 0.150000006f);
                }
                if (moby->unk_60 & 2) {
                    if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                    moby_set_state(moby, 3, -1);
                }
            }
            if (moby->unk_43 == 7 && moby->anim != moby->unk_43 && moby->anim != 6) {
                approach_eased(&point.f[2], &vars->vel_x, vars->drop_z, 0.00200000009f, 0.0120000001f, 0.0800000057f);
            }
            vec_sub_ab(&offset, &point, &moby->pos);
            walker_move_by(moby, &offset);
            break;
        }
        case 10: {
            f32 d;
            struct DamageRecord *s;
            vu0_q *pp;
            agent_jets_emit((AgentSpawnView *)moby);
            pp = &moby->pos.q;
            point.q = moby->pos.q;
            if (moby_state_entered(moby)) {
                vars->vel_x = 0;
                vars->unk_1D4 = moby->pos.f[2];
                vars->wander_point.f[2] = vars->drop_z;
                vars->unk_150 = 0;
            }
            if (vars->target) {
                s = moby_damage_record(vars->target);
                if (vec_distance_xy(pp, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                    vars->target->state != 0xFD && s && *(f32 *)s > 0.0f && !(vars->target->flags & 2) &&
                    vars->target->oclass != 0x1AE6) {
                    u8 x;
                    if (vars->side_slot != -1) agent_slots[vars->side_slot] = 0;
                    x = weapon_table_l01[item_weapon_rows[87]].level;
                    if (x != 0) if (x < 4) {
                        struct AgentRecord *e = agent_comet_spawn(moby, vars->slot, pp, hero_003BEAE0.body_moby->matrix, 1, 0);
                        if (e) e->parent = moby->parent;
                    }
                    agent_end(moby);
                    break;
                }
            }
            d = moby_anim_frame_number(moby);
            if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
                moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
                if (moby->pos.f[2] != vars->drop_z) {
                    f32 k = 0.26000002f;
                    offset.f[0] = fast_cos(moby->rot.f[2]) * k;
                    offset.f[1] = fast_sin(moby->rot.f[2]) * k;
                    offset.f[2] = 0;
                    vec_add_ab(&point, &moby->pos, &offset);
                }
            }
            if (moby->unk_43 == 6) {
                if (fabs_asm(vars->drop_z - moby->pos.f[2]) <= 1.0f && vars->vel_x <= 0.0f) {
                    if (moby->anim == 6) moby_anim_blend(moby, 7, 0, 0);
                    else moby_anim_blend(moby, 7, 0, 7);
                } else {
                    u8 a = moby->anim;
                    if (a != 6) approach_eased(&point.f[2], &vars->vel_x, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                    if (a == 6) approach_eased(&point.f[2], &vars->vel_x, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
            }
            if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= moby_anim_frame_number(moby) && moby->anim == moby->unk_43) {
                    approach_eased(&point.f[2], &vars->vel_x, vars->drop_z + 4.0f, 0.0280000009f, 0.00800000038f, 1.20000005f);
                }
                if (moby->unk_60 & 2) {
                    if (moby->unk_43 != 6) moby_anim_blend(moby, 6, 0, 12);
                }
            }
            if (moby->anim == 7) {
                if (moby_anim_frame_number(moby) <= 28.0f) {
                    approach_eased(&point.f[2], &vars->vel_x, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
                if (moby->unk_60 & 2) {
                    if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                    moby_set_state(moby, 3, -1);
                }
            }
            if (moby->unk_43 == 7 && moby->anim != moby->unk_43 && moby->anim != 6) {
                approach_eased(&point.f[2], &vars->vel_x, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
            }
            vec_sub_ab(&offset, &point, &moby->pos);
            walker_move_by(moby, &offset);
            break;
        }
        case 0: {
            s32 hit;
            f32 ang;
            f32 *yp;
            vu0_q *pp;
            if (agent_on_gravity_surface((struct Moby *)moby)) {
                AgentProbeVector mtx[4];
                AgentProbeVector *rot;
                point.q = moby->unk_E0;
                rot = &moby->rot;
                vec_set_length(&point, &point, -1.0f);
                vec_sub_ba(&offset, camera_position, &moby->pos);
                vec_set_length(&offset, &offset, 1.0f);
                vec3_cross(&offset, &offset, &point);
                vec3_cross(&point2, &offset, &point);
                moby->unk_C0 = point2.q;
                moby->unk_D0 = offset.q;
                moby->unk_E0 = point.q;
                moby->rot.q = moby->pos.q;
                mat4_from_mat3(mtx, &moby->unk_C0);
                matrix_to_angles(mtx, rot);
            }
            agent_jets_emit((AgentSpawnView *)moby);
            if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                yp = &moby->rot.f[2];
                ang = fast_atan2(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->goal22, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            hit = 0;
            if (moby->anim == 5) {
                if (anim_frame_reached(moby, 59.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->unk_43 != hit) moby_anim_blend(moby, 1, 0, 3);
                    } else {
                        if (moby->unk_43 != 4) moby_anim_blend(moby, 4, 0, 3);
                    }
                }
            }
            if (moby->anim == 4) {
                if (anim_frame_reached(moby, 30.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->unk_43 != hit) moby_anim_blend(moby, 1, 0, 3);
                    } else {
                        if (moby->unk_43 != 5) moby_anim_blend(moby, 5, 0, 3);
                    }
                }
            }
            if (moby->anim == 1) {
                if (anim_frame_reached(moby, 35.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->unk_43 != 5) moby_anim_blend(moby, 5, 0, 3);
                    } else {
                        if (moby->unk_43 != 4) moby_anim_blend(moby, 4, 0, 3);
                    }
                }
            }
            if (hit) {
                if (!rand_below(3) &&
                    (vars->shot_target == 0 || vars->shot_target->state == 0xFE || vars->shot_target->state == 0xFD) &&
                    !agent_on_gravity_surface((struct Moby *)moby) && !level_custom_gravity_get_003BEAE0()) {
                    if (moby->unk_43 != 2) moby_anim_blend(moby, 2, 0, 14);
                    moby_set_state(moby, 1, -1);
                }
                if (4.0f < vec_distance_xy(&moby->pos, &hero_003BEAE0.pos) &&
                    !agent_on_gravity_surface((struct Moby *)moby) && !level_custom_gravity_get_003BEAE0()) {
                    if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                    moby_set_state(moby, 3, -1);
                    break;
                }
                if (agent_on_gravity_surface((struct Moby *)moby) || level_custom_gravity_get_003BEAE0()) {
                    if (2.0f < vec_distance_xy(&moby->pos, &hero_003BEAE0.pos)) {
                        if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                        moby_set_state(moby, 3, -1);
                    }
                }
            }
            break;
        }
        case 1: {
            f32 ang;
            f32 *yp;
            if (moby_state_entered(moby)) {
                f32 a;
                f32 b;
                vars->unk_64 = 0.400000006f;
                walker_set_params(moby, 0.000400000019f, 0.00500000035f, 0.00251327432f, 0.0209439527f);
                a = rand_angle();
                b = rand_range(2.0f, 6.0f);
                qzero(&vars->wander_point);
                vars->wander_point.f[0] = fast_cos(a) * b;
                vars->wander_point.f[1] = fast_sin(a) * b;
                vec_add_ba(&vars->wander_point, &vars->wander_point, &hero_003BEAE0.pos);
                vars->unk_68 |= 3;
            }
            walker_step(moby, &vars->wander_point, moby->rot.f[2]);
            yp = &moby->rot.f[2];
            ang = fast_atan2(vars->wander_point.f[0] - moby->pos.f[0], vars->wander_point.f[1] - moby->pos.f[1]);
            angle_approach(yp, ang, vars->goal2, 0.00181514258f, 0.00181514258f, 0.0209439527f, 0);
            if (vec_distance_xy(&moby->pos, &vars->wander_point) <= 0.5f) {
                f32 a;
                f32 b;
                a = rand_angle();
                b = rand_range(2.0f, 6.0f);
                qzero(&vars->wander_point);
                vars->wander_point.f[0] = fast_cos(a) * b;
                vars->wander_point.f[1] = fast_sin(a) * b;
                vec_add_ab(&vars->wander_point, &vars->wander_point, &hero_003BEAE0.pos);
            }
            if (5.5f < vec_distance_xy(&moby->pos, &hero_003BEAE0.pos)) {
                if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state(moby, 3, -1);
            }
            break;
        }
        case 5: {
            s32 mode;
            f32 ang;
            f32 *yp;
            AgentProbeVector *vp;
            vu0_q *pp;
            struct DamageRecord *s;
            if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                yp = &moby->rot.f[2];
                ang = fast_atan2(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->goal22, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (moby_state_entered((u8 *)moby) && vars->target) {
                AgentMoby *p;
                walker_set_params(moby, 0.00520000048f, vars->unk_314 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                p = vars->target;
                vars->follow = p;
                vars->goal.q = p->pos.q;
                vars->destination.q = p->pos.q;
                vars->unk_1A0.q = p->pos.q;
                agent_path_find((struct Moby *)moby, 12.0f);
                vars->start_position.q = moby->pos.q;
                moby->unk_78 = 0x80202080;
            }
            mode = agent_drop_check_003BEAE0((u8 *)moby);
            if (mode == 0) {
                agent_take_goal_if_clear((struct Moby *)moby);
                point.q = vars->follow->pos.q;
                if (vec_distance_xy(&vars->unk_1A0, &point) > 1.0f ||
                    (vars->target && frame_counter % 5 == 0 && vars->target->oclass == 0x1AB8)) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->unk_1A0.q = vars->follow->pos.q;
                    agent_path_find((struct Moby *)moby, 12.0f);
                    vars->start_position.q = moby->pos.q;
                    vars->unk_1C0 = 0;
                }
                pp = &moby->pos.q;
                vp = &vars->destination;
                if (vec_distance_xy(pp, vp) < 0.75f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->unk_1A0.q = vars->follow->pos.q;
                    agent_path_find((struct Moby *)moby, 12.0f);
                    vars->start_position.q = moby->pos.q;
                    vars->unk_1C0 = 0;
                }
                if (vec_distance_xy(pp, &vars->start_position) > 4.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->unk_1A0.q = vars->follow->pos.q;
                    agent_path_find((struct Moby *)moby, 12.0f);
                    vars->start_position.q = moby->pos.q;
                    vars->unk_1C0 = 0;
                }
                yp = &moby->rot.f[2];
                walker_step(moby, vp, moby->rot.f[2]);
                ang = fast_atan2(vars->destination.f[0] - moby->pos.f[0], vars->destination.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->goal2, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            vars->goal.q = vars->follow->pos.q;
            if (mode == 1) {
                if (vars->drop_z <= moby->pos.f[2] || fabs_asm(moby->pos.f[2] - vars->drop_z) < 0.5f) {
                    moby_set_state((u8 *)moby, 9, -1);
                } else {
                    moby_set_state((u8 *)moby, 10, -1);
                }
                if (moby->unk_43 != 8) moby_anim_blend(moby, 8, 0, 7);
            } else if (mode == 2) {
                if (moby->unk_43 != 5) moby_anim_blend(moby, 5, 0, 8);
                moby_set_state((u8 *)moby, 0, -1);
                moby->speed = 0.5f;
                yp = &moby->rot.f[2];
                ang = fast_atan2(vars->goal.f[0] - moby->pos.f[0], vars->goal.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->goal2, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (vars->target) {
                s = moby_damage_record(vars->target);
                if (vars->target == 0 || vars->target->state == 0xFE || vars->target->state == 0xFD || (s && *(f32 *)s <= 0.0f)) {
                    moby_set_state((u8 *)moby, 3, -1);
                    if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                }
                walker_step(moby, &vars->goal, moby->rot.f[2]);
                if (timer_tick(&vars->timer3) ||
                    (vec_distance_xy(&moby->pos, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                     vars->target->state != 0xFD && !(vars->target->flags & 2) && vars->target->oclass != 0x1AE6)) {
                    u8 x;
                    if (vars->side_slot != -1) agent_slots[vars->side_slot] = 0;
                    x = weapon_table_l01[item_weapon_rows[87]].level;
                    if (x != 0) if (x < 4) {
                        struct AgentRecord *e = agent_comet_spawn(moby, vars->slot, &moby->pos, hero_003BEAE0.body_moby->matrix, 1, 0);
                        if (e) e->parent = moby->parent;
                    }
                    agent_end((u8 *)moby);
                }
            } else {
                moby_set_state((u8 *)moby, 3, -1);
                if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
            }
            break;
        }
        case 11:
            agent_jets_emit((AgentSpawnView *)moby);
            if (fabs_asm(vars->target2.f[2] - moby->pos.f[2]) > 0.200000003f) {
                vec_spring(&moby->pos, &vars->target2, vars->rate, 0.000800000038f, 0.000800000038f, 0.0800000057f);
                vars->unk_68 |= 4;
            } else {
                moby_set_state((u8 *)moby, 5, -1);
                vars->timer3 = 350;
                moby_anim_blend(moby, 3, 0, 0);
                vars->unk_68 |= 1;
            }
            break;
        }
    } else if (vars->on_slot == 1) {
        switch (moby->state) {
        case 16:
            if (timer_tick(&vars->timer) == 0) {
                u32 c;
                s32 r;
                s32 n;
                struct Particle *e;
                point.q = moby->pos.q;
                offset.q = 0;
                vec_jitter(&point.q, 0.300000012f);
                c = random_next() & 0x2F;
                c |= ((random_next() + 0x10) & 0x3F) << 8;
                c |= 0x7F0000;
                c |= 0xFF000000;
                r = random_next() % 2;
                n = rand_int(20, 40);
                e = particle_spawn_sparkle(&point, n, rand_range(0.349999994f, 0.600000024f), 0.00100000005f, c, 2, r, &offset, -0.00180000009f, 0);
                if (e) {
                    e->blend = 0x48;
                    e->texture = D_L01_002210B4[0x61][rand_below(4)];
                }
                moby->flags |= 0x200;
                moby->unk_23 += 4;
                moby->rot.f[2] = angle_add(moby->rot.f[2], rand_range(100.0f, 1440.0f) * 0.0174532924f * 0.0200000014f);
            } else {
                moby->unk_23 = 0x80;
                moby->flags &= ~0x200;
                moby_set_state((u8 *)moby, 7, -1);
            }
            break;
        case 6: {
            f32 ang;
            f32 *yp;
            moby->collision = 0;
            yp = &moby->rot.f[2];
            vec_spring(&moby->pos, &hero_side_points[vars->side_slot], &vars->saved, rand_range(2.0f, 3.0f) * 0.000400000019f,
                              rand_range(1.0f, 2.0f) * 0.000400000019f, rand_range(3.5f, 5.0f) * 0.0200000014f);
            ang = fast_atan2(hero_003BEAE0.pos.x - moby->pos.f[0], hero_003BEAE0.pos.y - moby->pos.f[1]);
            angle_approach(yp, ang, vars->goal22, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            if (vec_distance_xy(&moby->pos, &hero_side_points[vars->side_slot]) < 0.100000001f || agent_shared_ammo <= 0) {
                moby_set_state((u8 *)moby, 7, -1);
            }
            break;
        }
        case 7: {
            f32 d;
            f32 ang;
            f32 *yp;
            moby->collision = 0;
            if (level_custom_gravity_get_003BEAE0() || agent_on_gravity_surface((struct Moby *)moby)) {
                moby->flags |= 0x100;
                moby->unk_C0 = *(vu0_q *)&hero_003BEAE0.body_moby->matrix[0];
                moby->unk_D0 = *(vu0_q *)&hero_003BEAE0.body_moby->matrix[1];
                moby->unk_E0 = *(vu0_q *)&hero_003BEAE0.body_moby->matrix[2];
            }
            d = vec_distance_squared(&moby->pos, &hero_003BEAE0.pos);
            if (100.0f < d) {
                vec_spring(&moby->pos, &hero_side_points[vars->side_slot], &vars->saved, 0.00160000008f, 0.00160000008f, 0.200000018f);
            } else if (40.0f < d && d < 100.0f) {
                f32 saved;
                point.q = moby->pos.q;
                saved = vars->saved;
                vec_spring(&point, &hero_side_points[vars->side_slot], &vars->saved, 0.00160000008f, 0.00160000008f, 0.200000018f);
                vec_sub_ba(&offset, &point, &moby->pos);
                vec_set_length(&offset, &offset, 0.200000003f);
                vec_add_ab(&point2, &offset, &moby->pos);
                if (coll_line(&moby->pos, &point2, 0, (struct Moby *)moby, 0)) {
                    vars->saved = saved;
                } else {
                    moby->pos.q = point.q;
                }
            } else {
                f32 saved;
                point.q = moby->pos.q;
                saved = vars->saved;
                vec_spring(&point, &hero_side_points[vars->side_slot], &vars->saved, rand_range(0.5f, 1.0f) * 0.000400000019f,
                                  rand_range(0.5f, 1.0f) * 0.000400000019f, rand_range(3.0f, 6.0f) * 0.0200000014f);
                vec_sub_ba(&offset, &point, &moby->pos);
                vec_set_length(&offset, &offset, 0.200000003f);
                vec_add_ab(&point2, &offset, &moby->pos);
                if (coll_line(&moby->pos, &point2, 0, (struct Moby *)moby, 0)) {
                    vars->saved = saved;
                } else {
                    moby->pos.q = point.q;
                }
            }
            if (!level_custom_gravity_get_003BEAE0() && !agent_on_gravity_surface((struct Moby *)moby)) {
                if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                    yp = &moby->rot.f[2];
                    ang = fast_atan2(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                    angle_approach(yp, ang, vars->goal22, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
                } else if (vec_distance(&moby->pos, &hero_side_points[vars->side_slot]) < 0.100000001f) {
                    yp = &moby->rot.f[2];
                    vec_add_ab(&point, &moby->pos, hero_003BEAE0.body_moby->matrix);
                    ang = fast_atan2(point.f[0] - moby->pos.f[0], point.f[1] - moby->pos.f[1]);
                    angle_approach(yp, ang, vars->goal22, 0.00558505394f, 0.00558505394f, 0.279252708f, 0);
                } else {
                    yp = &moby->rot.f[2];
                    ang = fast_atan2(((AgentProbeVector *)hero_side_points)[vars->side_slot].f[0] - moby->pos.f[0],
                                        ((AgentProbeVector *)hero_side_points)[vars->side_slot].f[1] - moby->pos.f[1]);
                    angle_approach(yp, ang, vars->goal22, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
                }
            }
            if (agent_shared_ammo > 0) break;
            gravity_up((u8 *)&moby->pos, (u8 *)&point);
            vec_set_length(&point, &point, -10.0f);
            vec_add_ab(&point2, &moby->pos, hero_003BEAE0.body_moby->matrix);
            vec_set_length(&point2, &point2, 5.0f);
            vec_add_ba(&point2, &moby->pos, &point2);
            vec_add_ab(&offset, &point, &point2);
            hero_003BEAE0.body_moby->collision = 0;
            if (coll_line(&moby->pos, &offset, 0, (struct Moby *)moby, 0)) {
                vars->pos = *(vu0_q *)&coll_hit_point_l01;
            } else {
                vars->pos = *(vu0_q *)&hero_003BEAE0.pos;
            }
            hero_003BEAE0.body_moby->collision = ((AgentClassCollision *)hero_003BEAE0.body_moby->pclass)->collision;
            if (level_custom_gravity_get_003BEAE0() || agent_on_gravity_surface((struct Moby *)moby)) {
                moby->flags &= ~0x100;
            }
            moby_set_state((u8 *)moby, 8, -1);
            agent_slots[vars->side_slot] = 0;
            break;
        }
        case 8: {
            f32 a;
            f32 b;
            moby->collision = moby->unk_24->collision;
            if (hero_ground_carry_check()) vec_copy_unless_flag(&vars->pos, &vars->pos);
            a = rand_range(1.0f, 2.0f) * 0.000400000019f;
            b = rand_range(1.0f, 2.0f) * 0.000400000019f;
            vec_spring(&moby->pos, &vars->pos, &vars->saved, a, b, rand_range(3.0f, 4.0f) * 0.0200000014f);
            if (vec_distance(&moby->pos, &vars->pos) < 0.100000001f) {
                vars->on_slot = 0;
                vars->unk_68 |= 1;
                if (hero_003BEAE0.gravity_boots_on) moby_set_state((u8 *)moby, 12, -1);
                else moby_set_state((u8 *)moby, 3, -1);
                if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 0);
            }
            break;
        }
        }
    }
    /* The last 25 frames of its life: fade out with sparkles, then remove. */
    timer_tick(&vars->life_frames);
    if (vars->life_frames < 25) {
        u32 c;
        s32 r;
        s32 n;
        struct Particle *e;
        point.q = moby->pos.q;
        offset.q = 0;
        vec_jitter(&point.q, 0.300000012f);
        c = random_next() & 0x2F;
        c |= ((random_next() + 0x10) & 0x3F) << 8;
        c |= 0x7F0000;
        c |= 0xFF000000;
        r = random_next() % 2;
        n = rand_int(20, 40);
        e = particle_spawn_sparkle(&point, n, rand_range(0.5f, 0.75f), 0.00100000005f, c, 2, r, &offset, -0.00180000009f, 0);
        if (e) {
            e->blend = rand_below(4) ? 0x48 : 0x44;
            e->texture = D_L01_002210B4[0x61][rand_below(4)];
        }
        moby->flags |= 0x200;
        moby->unk_23 -= 4;
        moby->rot.f[2] = angle_add(moby->rot.f[2], rand_range(100.0f, 1440.0f) * 0.0174532924f * 0.0200000014f);
        if (vars->life_frames <= 0) agent_remove((u8 *)moby);
    }
    {
        f32 d = 0.0f;
        if (frame_counter % 60 == 0) {
            d = vec_distance_squared(&moby->pos, &hero_003BEAE0.pos);
            if (625.0f < d) {
                u8 x;
                if (vars->side_slot != -1) agent_slots[vars->side_slot] = 0;
                x = weapon_table_l01[item_weapon_rows[87]].level;
                if (x != 0) if (x < 4) {
                    struct AgentRecord *e = agent_comet_spawn(moby, vars->slot, &moby->pos, hero_003BEAE0.body_moby->matrix, 1, 0);
                    if (e) e->parent = moby->parent;
                }
                agent_end((u8 *)moby);
            }
            if (coll_sphere_push(&moby->pos, 0, (s32)moby, 0.100000001f)) {
                if (collision_material_is_hazard(collision_hit_material())) {
                    u8 x;
                    if (vars->side_slot != -1) agent_slots[vars->side_slot] = 0;
                    x = weapon_table_l01[item_weapon_rows[87]].level;
                    if (x != 0) if (x < 4) {
                        struct AgentRecord *e = agent_comet_spawn(moby, vars->slot, &moby->pos, hero_003BEAE0.body_moby->matrix, 1, 0);
                        if (e) e->parent = moby->parent;
                    }
                    agent_end((u8 *)moby);
                }
            }
        }
        if (vars->on_slot) return;
        if (400.0f < d || 4.0f < fabs_asm(hero_003BEAE0.pos.z - moby->pos.f[2])) {
            if (agent_on_gravity_surface((struct Moby *)moby)) return;
            if (level_custom_gravity_get_003BEAE0()) return;
            point.q = moby->pos.q;
            point.f[3] = 0.25f;
            if (sphere_frustum_classify(&point, 64.0f) > 0) return;
            gravity_up((u8 *)camera_position, (u8 *)&offset);
            vec_scale(&offset, &offset, -10.0f);
            vec_add_ba(&point2, camera_position, &offset);
            if (coll_line(camera_position, &point2, 16, (struct Moby *)moby, 0)) {
                if (collision_material_is_hazard(collision_hit_material())) {
                    agent_remove((u8 *)moby);
                } else {
                    AgentProbeVector t3;
                    AgentProbeVector t4;
                    t3.q = *(vu0_q *)&coll_hit_point_l01;
                    vec_scale(&t4, &camera_position[2], -1.0f);
                    vec_add_ab(&moby->pos, &t3, &t4);
                }
            }
            if (!agent_on_gravity_surface((struct Moby *)moby) && !level_custom_gravity_get_003BEAE0()) {
                if (moby->unk_43 != 2) moby_anim_blend(moby, 2, 0, 14);
                moby_set_state((u8 *)moby, 1, -1);
            } else {
                if (moby->unk_43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state((u8 *)moby, 3, -1);
            }
        }
    }
}
/* localdecomp:end func_L01_003BEAE0 */

/* localdecomp:start func_L01_003C1978 */
extern s32 agents_out_count;
extern s32 agent_slots[];

extern u8 *coll_hit_moby_003C1978[];
extern u8 sound_slots_base[];
extern struct Hero hero_003C1978;
extern u8 D_L01_001DEBF8[];
extern s32 level_custom_gravity_get(void);
extern void agent_lists_reset(void);
extern void blob_shadow_add(void *, f32);
extern void ReleaseDeadOrExpiredSlots(void *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern u8 *target_search_level(void *, s32, f32, f32, f32, f32);
extern s32 target_claimed_free(void *, void *);
extern void target_claim(void *, void *, s32);
extern void sound_stop(s32);
extern void draw_callback2_add(void *, void *);
extern void agent_glows_draw(struct Moby *);
extern void moby_point_position(AgentSpawnView *, s32, vu0_q *);
extern s32 moby_play_sound_003C1978(s32, s32, u8 *);
extern void *enemy_bullet_spawn(void *, void *, void *, s32, f32);
extern u8 *small_missile_spawn(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern f32 vec_length_xy(void *);
extern s32 sound_slot_active_for_moby(s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
/* Per-frame upkeep of an agent: drops a dead or unsuitable target, searches for a new one and
   starts chasing it, fires at the nearest enemy (bullets at V2 to V4, missiles at V5) and poses
   its gun joints. Returns 1 when the agent was ended or has no pvars, so its update should stop. */
s32 agent_tick(void *self) {
    struct Moby *moby = self;
    struct AgentTickVars *vars = moby->pvar;
    struct Moby *target;
    struct Moby *missile;
    struct Moby *nearest;
    struct Moby *nearest_v5;
    struct MobyClass *target_class;
    struct AgentRecord *shot;
    s32 weapon_level, state, anim, idx, slot;
    u8 *item_rows;
    struct WeaponRow *weapons;
    vu0_v4 point, probe[2], velocity, missile_velocity, aim_point;
    f32 ang;
    if (vars == 0) {
        return 1;
    }
    if (frame_counter < 6) {
        agent_lists_reset();
    }
    if (!agent_on_gravity_surface(moby) && !level_custom_gravity_get()) {
        blob_shadow_add(moby, 0.3f);
    }
    if (hero_ground_carry_check()) {
        agents_out_count = 0;
        vec_copy_unless_flag(&moby->position, &moby->position);
    }
    ReleaseDeadOrExpiredSlots((u8 *)hero_003C1978.body_moby);
    /* revalidate the stored target and, when it is the shared target, finish it */
    if ((u8 *)&vars->target->bsphere != 0) {
        {
        struct Moby *tr = (u8 *)&vars->target->bsphere;
        if ((tr->mode_flags & 2) || tr->state == 0xFE || tr->state == 0xFD || tr->in_view == 0 || tr->pclass == 0 || (((u8 *)tr->pclass))[0x46] != 5 || tr->oclass == 0x1A17 || tr->oclass == 0x1B27 || tr->oclass == 0x1AE6 || tr->oclass == 0x107E || tr->oclass == 0x1D87) {
            vars->target = 0;
        }
        }
        if ((u8 *)&vars->target->bsphere != 0) {
            u8 *pos = &moby->position;
            point = *(vu0_v4 *)pos;
            point.z += 0.3f;
            if (coll_sphere_push(&point, 1, (s32)moby, 1.0f) && coll_hit_moby_003C1978[0] == (u8 *)&vars->target->bsphere &&
                ((struct Moby *)coll_hit_moby_003C1978[0])->oclass != 0x1A17) {
                slot = vars->slot;
                if (slot != -1) {
                    agent_slots[slot] = 0;
                }
                if (weapon_table_l01[item_weapon_rows[0x57]].level != 0) {
                    if (weapon_table_l01[item_weapon_rows[0x57]].level < 4) {
                        shot = agent_comet_spawn(moby, vars->slot2, pos, hero_003C1978.body_moby->matrix, 1, 0);
                        if (shot != 0) {
                            shot->parent = moby->parent;
                        }
                    }
                }
                agent_end(moby);
                return 1;
            }
        }
    }
    state = moby->state;
    if (state == 5 || state == 0xF || state == 0xD) {
        goto blockD;
    }
    if (state == 0xB || vars->unk_13C != 0) {
        goto blockD;
    }
    /* look for a new target */
    if (level_custom_gravity_get() || agent_on_gravity_surface(moby)) {
        *(Blob20 *)probe = *(Blob20 *)D_L01_001DEBF8;
        vars->target = gun_aim_target(&moby->position, &moby->matrix[0], 6.2831855f, 6.2831855f, 20.0f, &aim_point, 0, 0, 0, 0.0f, 0.0f, 0, probe, 1, -1, 0);
    } else {
        point = moby->position;
        vars->target = target_search_level(&point, 1, 0.34906584f, 30.0f, -1.0f, 0.0872664601f);
    }
    target = (u8 *)&vars->target->bsphere;
    if (target == 0) {
        goto blockE;
    }
    target_class = target->pclass;
    if (target_class == 0 || target_class->kind != 5) {
        goto blockD;
    }
    if (!target_claimed_free((u8 *)hero_003C1978.body_moby, target)) {
        goto blockD;
    }
    target = (u8 *)&vars->target->bsphere;
    if (target->mode_flags & 2) {
        goto blockD;
    }
    if (target == 0) {
        goto blockE;
    }
    if (target->state == 0xFE) {
        goto blockD;
    }
    if (target->state == 0xFD || moby->state == 0xA || moby->state == 9 || moby->state == 0xB) {
        goto blockD;
    }
    if (target->oclass == 0x18AD) {
        goto blockD;
    }
    target_claim((u8 *)hero_003C1978.body_moby, target, 60);
    vars->bsphere = (u8 *)&vars->target->bsphere;
    if (level_custom_gravity_get()) {
        moby_set_state(moby, 0xF, -1);
        vars->unk_340 = 0xFA;
    } else if (agent_on_gravity_surface(moby)) {
        moby_set_state(moby, 0xD, -1);
        vars->unk_340 = 0xFA;
    } else {
        moby_set_state(moby, 5, -1);
        vars->unk_344 = 0x15E;
    }
    moby_anim_blend(moby, 3, 0, 8);
    moby->anim_speed = 3.0f;
blockD:
    {
    struct Moby *tt = (u8 *)&vars->target->bsphere;
    if (tt != 0 && ((tt->mode_flags & 2) || tt->state == 0xFE || tt->state == 0xFD || tt->in_view == 0 || tt->pclass == 0 || (((u8 *)tt->pclass))[0x46] != 5 || tt->oclass == 0x1A17 || tt->oclass == 0x1B27 || tt->oclass == 0x1AE6 || tt->oclass == 0x107E || tt->oclass == 0x1D87)) {
        vars->target = 0;
    }
    }
blockE:
    if (vars->unk_13C == 0) {
        if (moby->prev_seq == 2 || moby->state == 0) {
            moby->anim_speed = 1.0f;
        } else {
            moby->anim_speed = 2.0f;
        }
        idx = vars->unk_318;
        if (idx != -1) {
            struct SoundSlot *e = sound_slots_base + idx * 128;
            if (e->owner == moby && e->state != 0) {
                sound_stop(idx);
            }
        }
        vars->unk_318 = -1;
    }
    draw_callback2_add(agent_glows_draw, moby);
    item_rows = item_weapon_rows;
    weapons = weapon_table_l01;
    weapon_level = weapons[item_rows[0x57]].level;
    if ((u32)(weapon_level - 1) < 3 && ((s16)vars->unk_15E > 0 || agent_shared_ammo > 0)) {
        point = moby->position;
        vars->unk_300 = target_search_level(&point, 1, 1.5707964f, 25.0f, -1.0f, -1.0f);
        nearest = (u8 *)&vars->unk_300->bsphere;
        if (nearest == 0 || !timer_tick(&vars->timer)) {
            goto blockF;
        }
        nearest = (u8 *)&vars->unk_300->bsphere;
        if (nearest == 0 || nearest->pclass == 0 || (((u8 *)nearest->pclass))[0x46] != 5 || (nearest->mode_flags & 2) || nearest->state == 0xFE || nearest->state == 0xFD || moby->state == 6 || nearest->oclass == 0x1A17 || nearest->oclass == 0x1AE6 || nearest->oclass == 0x107E || nearest->oclass == 0x1D87) {
            goto blockF;
        }
        moby_point_position((AgentSpawnView *)moby, 8, (vu0_q *)&point);
        probe[0] = vars->unk_300->position;
        target_mark_draw(&probe[0], &vars->unk_300->bsphere, 0);
        probe[0].x += rand_range(-0.05f, 0.05f);
        probe[0].y += rand_range(-0.05f, 0.05f);
        probe[0].z += rand_range(-0.05f, 0.05f);
        moby->collision = 0;
        if (coll_line(&point, &probe[0], 0, &vars->unk_300->bsphere, 0) == 0) {
            vec_sub_ab(&velocity, &probe[0], &point);
            vec_set_length(&velocity, &velocity, 0.50000006f);
            moby_play_sound_003C1978(7, 0, moby);
            shot = enemy_bullet_spawn(moby, &point, &velocity, 0x10000, weapons[item_rows[0x57]].damage * 0.0299999993f);
            if (shot != 0) {
                shot->parent = moby->parent;
            }
            if (weapon_level >= 3) {
                agent_shared_ammo = agent_shared_ammo - 1;
            } else {
                vars->unk_15E = vars->unk_15E - 1;
            }
            if (weapon_level == 1) {
                vars->timer = 0x19;
            } else if (weapon_level == 2) {
                vars->timer = 0xC;
            } else if (weapon_level == 3) {
                vars->timer = 0xC;
            }
        }
        moby->collision = moby->pclass->collision;
    } else if (weapon_level >= 4 && agent_shared_ammo > 0 && moby->state == 7) {
        f32 r1, r2, r3;
        point = moby->position;
        vars->unk_300 = target_search_level(&point, 1, 1.5707964f, 25.0f, -1.0f, -1.0f);
        nearest_v5 = (u8 *)&vars->unk_300->bsphere;
        if (nearest_v5 == 0 || !timer_tick(&vars->timer)) {
            goto blockF;
        }
        nearest_v5 = (u8 *)&vars->unk_300->bsphere;
        if (nearest_v5 == 0 || nearest_v5->pclass == 0 || (((u8 *)nearest_v5->pclass))[0x46] != 5 || (nearest_v5->mode_flags & 2) || nearest_v5->state == 0xFE || nearest_v5->state == 0xFD || moby->state == 6 || nearest_v5->oclass == 0x1A17 || nearest_v5->oclass == 0x1AE6 || nearest_v5->oclass == 0x107E || nearest_v5->oclass == 0x1D87) {
            goto blockF;
        }
        moby_point_position((AgentSpawnView *)moby, 6, (vu0_q *)&point);
        moby_point_position((AgentSpawnView *)moby, 7, (vu0_q *)&probe[0]);
        probe[1] = vars->unk_300->position;
        target_mark_draw(&probe[1], &vars->unk_300->bsphere, 0);
        moby->collision = 0;
        if (coll_line(&point, &probe[1], 0, &vars->unk_300->bsphere, 0) == 0) {
            vec_sub_ab(&missile_velocity, &probe[1], &point);
            vec_set_length(&missile_velocity, &missile_velocity, 0.50000006f);
            moby_play_sound_003C1978(8, 0, moby);
            if (rand_below(2)) {
                vu0_v4 *base = &point;
                r1 = rand_range(1.0f, 3.0f);
                r2 = rand_range(12.0f, 17.0f);
                r3 = rand_range(0.5f, 0.9f);
                missile = small_missile_spawn(base, &missile_velocity, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (weapon_table_l01 + item_weapon_rows[0x57])->damage * 0.25f, &vars->unk_300->bsphere, 0, 1);
                if (missile != 0) {
                    missile->parent = moby;
                }
            } else {
                r1 = rand_range(1.0f, 3.0f);
                r2 = rand_range(12.0f, 17.0f);
                r3 = rand_range(0.5f, 0.9f);
                missile = small_missile_spawn(&probe[0], &missile_velocity, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (weapon_table_l01 + item_weapon_rows[0x57])->damage * 0.25f, &vars->unk_300->bsphere, 0, 1);
                if (missile != 0) {
                    missile->parent = moby;
                }
            }
            agent_shared_ammo = agent_shared_ammo - 1;
            vars->timer = (rand_int(0x50, 0x78) * 5 + 2) / 6;
        }
        moby->collision = moby->pclass->collision;
    }
blockF:
    if (vars->unk_13C == 1) {
        f32 f;
        vars->angle2 = angle_add(vars->angle2, vars->angle);
        f = fast_sin(vars->angle2);
        f = f * rand_range(0.00249999994f, 0.00749999983f);
        moby->position.z = moby->position.z + f;
        point = moby->position;
        point.w = 1.0f;
        if (sphere_frustum_classify(&point, 100.0f) != -1) {
            agent_jets_emit((AgentSpawnView *)moby);
        }
        if (sound_slot_active_for_moby((s32)moby, vars->unk_318) == 0) {
            vars->unk_318 = moby_play_sound_003C1978(9, 4, moby);
        }
    }
    if (weapon_level >= 4) {
        anim = moby->cur_seq;
        if (anim == 2) {
            point = moby->matrix[0];
            *(s32 *)&vars->target2.x = 0;
            vars->target2.y = -fast_atan2(vec_length_xy(&point), point.z) + -1.39626336f;
            *(s32 *)&vars->target2.z = 0;
            *(s32 *)&vars->target2.w = 0;
            vars->layer.target = vars->target2;
        } else if (anim == 3) {
            point = moby->matrix[0];
            *(s32 *)&vars->target2.x = 0;
            vars->target2.y = -fast_atan2(vec_length_xy(&point), point.z) + -0.959931076f;
            *(s32 *)&vars->target2.z = 0;
            *(s32 *)&vars->target2.w = 0;
            vars->layer.target = vars->target2;
        }
        {
            f32 k1 = 0.0144000007f, k2 = 0.0288000014f;
            vars->unk_270 = 0.45f;
            vars->layer.factor = 0.45f;
            joint_layer_drive(moby, vars->layer2, 4, k1, k2);
            joint_layer_drive(moby, &vars->layer, 5, k1, k2);
        }
        return 0;
    }
    if ((u32)(weapon_level - 1) < 3) {
        anim = moby->cur_seq;
        if (anim == 2) {
            point = moby->matrix[0];
            *(s32 *)&vars->target2.x = 0;
            vars->target2.y = -fast_atan2(vec_length_xy(&point), point.z) + -1.39626336f;
            *(s32 *)&vars->target2.z = 0;
            *(s32 *)&vars->target2.w = 0;
        } else if (anim == 3) {
            point = moby->matrix[0];
            *(s32 *)&vars->target2.x = 0;
            vars->target2.y = -fast_atan2(vec_length_xy(&point), point.z) + -0.959931076f;
            *(s32 *)&vars->target2.z = 0;
            *(s32 *)&vars->target2.w = 0;
        }
        vars->unk_270 = 1.0f;
        joint_layer_drive(moby, vars->layer2, 9, 0.0144000007f, 0.0288000014f);
    }
    return 0;
}
/* localdecomp:end func_L01_003C1978 */

/* localdecomp:start func_L01_003C27E0 */
#include "vu0.h"
extern struct Hero hero;
/* Spawns an Agent of Doom at a position and sets it up from the weapon's level: ammunition,
   speeds, and either walking (following the hero or going straight after a nearby target) or
   flying to one of the hero's free slots (V4 and up). Returns the moby, or 0 if none was free. */
u8 *agent_spawn(s32 unused, vu0_q *position) {
    extern u8 *moby_spawn(s32,s32);
    extern void camera_pointer_list_add(u8 *);
    extern void moby_play_sound(s32,s32,struct Moby *);
    extern f32 rand_range(f32,f32);
    extern void agent_list_add(u8 *);
    extern s32 agent_slot_free(void);
    extern s32 AcquireEntitySlot(u8 *,s32,s32 *);
    extern s32 entity_slot_data(s32,s32);
    extern s32 agent_on_gravity_surface(struct Moby *);
    extern s32 level_custom_gravity_get(void);
    extern void gravity_up(u8 *,u8 *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void mat4_from_mat3(void *,void *);
    extern void matrix_to_angles(void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern u8 *target_search_level(void *,s32,f32,f32,f32,f32);
    extern void moby_set_state(struct Moby *,s32,s32);
    extern void agent_path_find(struct Moby *,f32);
    extern s32 agent_slot_claim(s32);
    extern void moby_update_bounds(struct TransportPartsSavePart *);
    vu0_v4 basis[3];
    vu0_q matrix[4];
    s32 extra;
    struct Moby *moby=(struct Moby *)moby_spawn(0x1ADA,0x380);
    struct AgentVars *vars;
    s32 weapon_level;
    if(moby) {
        moby->update_dist=127;
        moby->draw_dist=127;
        moby->in_view=1;
        vars=moby->pvar;
        *(vu0_q *)&moby->position=*position;
        camera_pointer_list_add((u8 *)moby);
        moby_play_sound(3,0,moby);
        vars->unk_148=rand_range(-50.0f,50.0f)*0.01745329238474369f;
        vars->unk_158=22;
        vars->settings=&vars->scale;
        agent_list_add((u8 *)moby);
        if(weapon_table_l01[item_weapon_rows[0x57]].level>=3) {
            if(agent_slot_free()) vars->mode=1;
        } else {
            moby->mode_flags&=~0x100;
            vars->mode=0;
        }
        vars->hero_side_point_index=-1;
        vars->unk_64=0.5f;
        vars->unk_34=0.25f;
        vars->scale=0.45f;
        vars->unk_60=2.094395160675049f;
        vars->unk_5C=0.003920000046491623f;
        vars->unk_38=0.75f;
        vars->unk_3C=1.0f;
        vars->unk_40=1.57079637f;
        vars->unk_310=rand_range(6.5f,8.0f);
        vars->unk_314=rand_range(5.5f,6.5f);
        vars->unk_6C=-1;
        weapon_level=weapon_table_l01[item_weapon_rows[0x57]].level;
        if(weapon_level>0) {
            vars->slot=AcquireEntitySlot((u8 *)moby,0,&extra);
            vars->unk_30C=entity_slot_data(moby->oclass,vars->slot);
        }
        if(weapon_level>=4) moby->bangles=5;
        if((u32)(weapon_level-1)<3) moby->bangles=9;
        else if(weapon_level==0) moby->bangles=1;
        agent_shared_ammo=0;
        vars->unk_15E=0;
        if(weapon_level==1) vars->unk_15E=50;
        else if(weapon_level==2) vars->unk_15E=50;
        else if(weapon_level==3) agent_shared_ammo=120;
        else if(weapon_level>=4) agent_shared_ammo=40;
        if(vars->mode==1) vars->flags|=4;
        else vars->flags|=1;
        walker_set_params(moby,0.0028000001329928637f,0.06000000238418579f,0.005026548635214567f,0.25132742524147034f);
        moby->glow_color=0x80808080;
        vars->unk_150=rand_range(0.02617993950843811f,0.06981317698955536f);
        vars->unk_318=-1;
        if(agent_on_gravity_surface(moby) || level_custom_gravity_get()) {
            u8 *rotation;
            gravity_up((u8 *)moby+0x10,(u8 *)&basis[0]);
            rotation=(u8 *)moby+0xF0;
            vec_set_length(&basis[0],&basis[0],-1.0f);
            vec_sub_ba(&basis[1],camera_position,(u8 *)moby+0x10);
            vec_set_length(&basis[1],&basis[1],1.0f);
            vec3_cross(&basis[1],&basis[1],&basis[0]);
            vec3_cross(&basis[2],&basis[1],&basis[0]);
            moby->matrix[0]=basis[2];
            moby->matrix[1]=basis[1];
            moby->matrix[2]=basis[0];
            moby->rotation=moby->position;
            mat4_from_mat3(matrix,(u8 *)moby+0xC0);
            matrix_to_angles(matrix,rotation);
        } else {
            struct Moby *target;
            qzero((u8 *)moby+0xF0);
            moby->rotation.z=fast_atan2(hero.pos.x-moby->position.x,hero.pos.y-moby->position.y);
            basis[0]=moby->position;
            target=(struct Moby *)target_search_level(&basis[0],0,0.3490658402442932f,25.0f,-1.0f,0.0872664600610733f);
            vars->target=target;
            if(target && vars->mode==0 && !(target->mode_flags&2) && target->state!=254 && target->state!=253 && moby->state!=11 && target->oclass!=0x18AD) {
                vars->attacked=target;
                moby_set_state(moby,5,-1);
                vars->unk_344=350;
                moby_anim_blend(moby,3,0,8);
                moby->anim_speed=3.0f;
                vars->attacked=vars->target;
                vars->unk_190=((struct Moby *)vars->target)->position;
                vars->target_position=((struct Moby *)vars->target)->position;
                vars->unk_1A0=((struct Moby *)vars->target)->position;
                agent_path_find((struct Moby *)moby,12.0f);
                vars->start_position=moby->position;
                moby->rotation.z=fast_atan2(vars->target_position.x-moby->position.x,vars->target_position.y-moby->position.y);
            }
        }
        vars->target=0;
        vars->unk_144=0x683;
        moby->collision=((struct MobyClass *)moby->pclass)->collision;
        if(vars->mode==1) {
            if(moby->cur_seq!=9) moby_anim_blend(moby,9,0,0);
            moby->anim_speed=rand_range(0.75f,1.25f);
            vars->hero_side_point_index=agent_slot_claim((s32)moby);
            moby_set_state(moby,16,-1);
            vars->unk_33C=25;
            moby->opacity=0;
            *(vu0_q *)&moby->position=hero_side_points[vars->hero_side_point_index];
        } else {
            moby_set_state(moby,3,-1);
            if(moby->cur_seq!=3) moby_anim_blend(moby,3,0,0);
        }
        moby_update_bounds(moby);
    }
    return (u8 *)moby;
}
/* localdecomp:end func_L01_003C27E0 */

/* localdecomp:start func_L01_003C2E10 */
/* The hero's four agent slots (the agent on each, 0 when free); declared small so the
   address is one la, as retail builds it. */

/* Whether one of the hero's four agent slots has no agent hovering on it. */
s32 agent_slot_free(void) {
    s32 slot;

    for (slot = 0; slot < 4; slot++) {
        if (agent_slots[slot] == 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003C2E10 */

/* localdecomp:start func_L01_003C2E48 */
/* Claims the first free one of the hero's four agent slots for the given agent and returns its
   index, or -1 when all are taken. */
s32 agent_slot_claim(s32 agent) {
    s32 slot;

    for (slot = 0; slot < 4; slot++) {
        if (agent_slots[slot] == 0) {
            agent_slots[slot] = agent;
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_003C2E48 */

/* localdecomp:start func_L01_003C2E88 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x38];
    f32 height;
    u8 pad3C[0x180 - 0x3C];
    vu0_q destination;
    vu0_q desired;
    u8 pad1A0[0x10];
    vu0_q best;
    u8 pad1C0[4];
    f32 best_distance;
    u8 pad1C8[8];
    void *target;
} AgentPathVars;
extern struct CollResult coll_result;
/* An agent finds its way towards what it follows: if the straight line is blocked, it casts rays
   fanned out in 10 degree steps to either side and takes the first clear one, falling back to
   the best blocked point seen. */
void agent_path_find(struct Moby *moby, f32 min_distance) {
    extern struct DamageRecord *moby_damage_record(void *);
    extern f32 vec_distance_squared(void *, void *);
    extern s32 coll_line(void *, void *, s32, struct Moby *, s32);
    extern f32 fast_atan2(f32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 candidate;
    vu0_v4 direction;
    vu0_v4 displacement;
    AgentPathVars *path = (AgentPathVars *)*(AgentGoalVars **)&moby->pvar;
    struct DamageRecord *target_record;
    f32 angle;
    f32 distance;
    f32 spread_degrees;
    f32 step;
    f32 collision_distance;
    f32 score;
    path->destination = path->desired;
    *(vu0_q *)&start = *(vu0_q *)&moby->position;
    *(vu0_q *)&end = path->desired;
    start.z += path->height;
    end.z += path->height;
    target_record = moby_damage_record(path->target);
    if (path->target == (void *)hero.body_moby) {
        end = hero.body_center;
    } else if (target_record != 0) {
        end.z += target_record->aim_height;
    }
    if (vec_distance_squared(&start, &end) >= 3600.0f) return;
    if (!coll_line(&start, &end, 16, moby, 0)) return;
    if ((void *)coll_result.moby != 0 && (void *)coll_result.moby == path->target) return;
    for (spread_degrees = 10.0f; spread_degrees <= 160.0f; spread_degrees += 10.0f) {
        vec_sub_ab(&direction, &end, &start);
        angle = fast_atan2(direction.x, direction.y);
        distance = vec_length_xy(&direction);
        if (distance < min_distance) distance = min_distance;
        step = spread_degrees * DEG_TO_RAD(1.0f);
        candidate.x = fast_cos(angle_add(step, angle)) * distance;
        candidate.y = fast_sin(angle_add(step, angle)) * distance;
        candidate.z = 0.0f;
        vec_add_ab(&candidate, &start, &candidate);
        if (candidate.x < 0.0f) candidate.x = 0.5f;
        if (candidate.y < 0.0f) candidate.y = 0.5f;
        if (candidate.z < 0.0f) candidate.z = 0.5f;
        if (!coll_line(&start, &candidate, 16, moby, 0)) {
            path->destination = *(vu0_q *)&candidate;
            return;
        }
        if ((void *)coll_result.moby != 0 && (void *)coll_result.moby == path->target) {
            path->destination = *(vu0_q *)&candidate;
        }
        vec_sub_ab(&displacement, &*(vu0_q *)&moby->position, &coll_hit_point_l01);
        collision_distance = vec_length_xy(&displacement);
        if (path->best_distance < collision_distance && spread_degrees < 60.0f) {
            score = vec_distance_xy(&coll_hit_point_l01, &path->desired);
            if (score < vec_distance_xy(&path->best, &path->desired)) {
                path->best_distance = collision_distance;
                path->best = *(vu0_q *)&coll_hit_point_l01;
            }
        }
        step = -(spread_degrees * DEG_TO_RAD(1.0f));
        candidate.x = fast_cos(angle_add(step, angle)) * distance;
        candidate.y = fast_sin(angle_add(step, angle)) * distance;
        candidate.z = 0.0f;
        vec_add_ab(&candidate, &start, &candidate);
        if (candidate.x < 0.0f) candidate.x = 0.5f;
        if (candidate.y < 0.0f) candidate.y = 0.5f;
        if (candidate.z < 0.0f) candidate.z = 0.5f;
        if (!coll_line(&start, &candidate, 16, moby, 0)) {
            path->destination = *(vu0_q *)&candidate;
            return;
        }
        if ((void *)coll_result.moby != 0 && (void *)coll_result.moby == path->target) {
            path->destination = *(vu0_q *)&candidate;
        }
        vec_sub_ab(&displacement, &*(vu0_q *)&moby->position, &coll_hit_point_l01);
        collision_distance = vec_length_xy(&displacement);
        if (path->best_distance < collision_distance && spread_degrees < 60.0f) {
            path->best_distance = collision_distance;
            path->best = *(vu0_q *)&coll_hit_point_l01;
        }
    }
    path->destination = path->best;
}
/* localdecomp:end func_L01_003C2E88 */

/* localdecomp:start func_L01_003C3320 */
extern s32 coll_hit_moby[];
/* If the line from the agent to its goal is within 60 units and clear, or blocked only by what
   it follows, takes the goal as its destination. */
void agent_take_goal_if_clear(struct Moby *moby) {
    AgentProbeVector from;
    AgentProbeVector to;
    AgentGoalVars *vars;
    from.q = *(vu0_q *)&moby->position;
    vars = *(AgentGoalVars **)&moby->pvar;
    from.f[2] += 0.1f;
    to.q = vars->unk_190;
    from.f[2] += vars->unk_38;
    to.f[2] += vars->unk_38;
    if (3600.0f <= vec_distance_squared(&from, &to)) {
        return;
    }
    if (coll_line(&from, &to, 16, moby, 0) != 0) {
        if (coll_hit_moby[0] == 0) {
            return;
        }
        if (coll_hit_moby[0] != vars->unk_1D0) {
            return;
        }
    }
    vars->unk_180 = vars->unk_190;
    vars->unk_1A0 = vars->unk_190;
}
/* localdecomp:end func_L01_003C3320 */

LINKER_REMNANT("asm/levels", func_L01_003C3408);

/* localdecomp:start func_L01_003C3410 */
#include "vu0.h"
extern vu0_q coll_hit_normal;
/* Checks the ground one unit ahead of an agent. Returns 0 to walk on, 1 when there is a lower,
   flat enough place to jump down to (stored in its pvars), or 2 when there is no way. */
s32 agent_drop_check(struct Moby *moby) {
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 raycast_down_height_front(void *,s32,s32,f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32,f32);
    AgentProbeVector probe,step,normal;
    struct AgentDropVars *vars;
    f32 ground_z, lowest_z, slope;
    probe.q=*(vu0_q *)&moby->position;
    vars=moby->pvar;
    step.f[0]=fast_cos(moby->rotation.z);
    step.f[1]=fast_sin(moby->rotation.z);
    step.f[2]=0;
    vec_add_ab(&probe,&probe,&step);
    ground_z=raycast_down_height_front(&probe,34,0,0.5f);
    if(ground_z<moby->position.z && vars->unk_3C<fabs_asm(ground_z-moby->position.z)) {
        step.f[0]=fast_cos(moby->rotation.z)*9.0f;
        step.f[1]=fast_sin(moby->rotation.z)*9.0f;
        step.f[2]=0;
        vec_add_ab(&probe,&moby->position,&step);
        *(vu0_q *)&vars->unk_160=probe.q;
        ground_z=raycast_down_height_front(&probe,34,0,6.0f);
        lowest_z=moby->position.z-2.0f;
        normal.q=coll_hit_normal;
        slope=vec_length_xy(&normal);
        slope=fast_atan2(normal.f[2],slope);
        if(lowest_z<ground_z && slope<DEG_TO_RAD(10.0f)) {
            vars->ground_z=ground_z;
            return 1;
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L01_003C3410 */

/* localdecomp:start func_L01_003C35A0 */
extern s32 game_mode_current;
extern s32 D_L01_001DEBC8;
__asm__(".extern D_L01_001DEBC8, 8");
extern s32 D_L01_001DEBD8;
__asm__(".extern D_L01_001DEBD8, 8");
extern s32 D_L01_001DEBE8;
__asm__(".extern D_L01_001DEBE8, 8");
extern f32 rand_range(f32 a, f32 b);
extern struct Particle *particle_spawn_jet(AgentSpawnView *, vu0_q *, vu0_q *, s32 *, s32);

/*
 * An agent's jets (V4 and up) while it hovers and lands: three type 0x4A particles a frame at its
 * point 0.
 */
void agent_jets_emit(AgentSpawnView *agent)
{
    vu0_q q[5];

    if (game_mode_current == 2)
        return;
    q[0] = 0;
    moby_point_position(agent, 0, &q[1]);
    ((vu0_v4 *) &q[1])->w = 0.0f;
    q[2] = q[1];
    q[3] = q[1];
    q[4] = q[1];
    vec_jitter(&q[1], 0.025f);
    vec_jitter(&q[2], 0.025f);
    vec_jitter(&q[3], 0.025f);
    vec_jitter(&q[4], 0.025f);
    ((vu0_v4 *) &q[0])->z = -(rand_range(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    particle_spawn_jet(agent, &q[2], &q[0], &D_L01_001DEBC8, 1);
    ((vu0_v4 *) &q[0])->z = -(rand_range(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    particle_spawn_jet(agent, &q[3], &q[0], &D_L01_001DEBD8, 1);
    ((vu0_v4 *) &q[0])->z = -(rand_range(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    particle_spawn_jet(agent, &q[4], &q[0], &D_L01_001DEBE8, 1);
}
/* localdecomp:end func_L01_003C35A0 */

/* localdecomp:start func_L01_003C3748 */
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
/* Draw callback for an agent: a small glow at its points 2 and 3, red while it is chasing (state
   5) and blue otherwise. Does nothing for a dead moby. */
void agent_glows_draw(struct Moby *moby) {
    vu0_q point;
    u32 colour;
    if (moby == 0) {
        return;
    }
    if (moby->state == 254) {
        return;
    }
    if (moby->state == 253) {
        return;
    }
    colour = (moby->state == 5) ? 0x40202080 : 0x40802020;
    moby_point_position(moby, 2, &point);
    fx_billboard(&point, 11, colour, 1, 0.1f, 0.08f, 0.0f);
    moby_point_position(moby, 3, &point);
    fx_billboard(&point, 11, colour, 1, 0.1f, 0.08f, 0.0f);
}
/* localdecomp:end func_L01_003C3748 */

/* localdecomp:start func_L01_003C3830 */
#include "vu0.h"
extern s32 agent_live_list[1];
/* Clears the agent bookkeeping: the eight-entry list of live agents, their count, and the hero's
   four slots with their positions. */
void agent_lists_reset(void) {
    s32 i, j;
    s32 *slot_owner;
    vu0_q *slot_position;
    for (i = 7; i >= 0; i--) {
        agent_live_list[i] = 0;
    }
    agents_out_count = 0;
    slot_owner = agent_slots;
    slot_position = hero_side_points;
    for (j = 3; j >= 0; j--) {
        qzero(slot_position);
        *slot_owner = 0;
        slot_position++;
        slot_owner++;
    }
}
/* localdecomp:end func_L01_003C3830 */

/* localdecomp:start func_L01_003C3898 */

/* Returns 1 when all eight entries of the live agent list are taken, else 0. */
s32 agent_list_full(void)
{
    s32 i;
    s32 *entry;

    i = 0;
    entry = agent_live_list;
    for (; i < 8; i++) {
        if (*entry == 0)
            return 0;
        entry++;
    }
    return 1;
}
/* localdecomp:end func_L01_003C3898 */

/* localdecomp:start func_L01_003C38D0 */
/* Removes an agent: releases its sounds or claims, frees its hero slot and list entry, lowers
   the agent count and deletes the moby. */
void agent_remove(struct Moby *moby) {
    extern void target_claims_release(s32);
    extern void camera_pointer_list_remove(struct Moby *);
    extern void moby_remove(struct Moby *);
    struct AgentVars *vars;
    s32 i;
    target_claims_release(hero_moby[0]);
    vars = moby->pvar;
    camera_pointer_list_remove(moby);
    if (vars != 0 && vars->hero_side_point_index != -1) {
        agent_slots[vars->hero_side_point_index] = 0;
    }
    for (i = 0; i < 8; i++) {
        if (agent_live_list[i] == (s32)moby) {
            agent_live_list[i] = 0;
            break;
        }
    }
    agents_out_count--;
    if (agents_out_count < 0) agents_out_count = 0;
    moby_remove(moby);
}
/* localdecomp:end func_L01_003C38D0 */

/* localdecomp:start func_L01_003C39A8 */


extern u8 *dread_blast_spawn(u8 *, u8 *);
extern void moby_play_sound(s32, s32, struct Moby *);
extern s32 level_custom_gravity_get_003C39A8(void);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ s32 parent;
} CollisionMaterialIsHazardEffect;


/* Ends an agent with its final effect for the weapon's level (an explosion that damages at V1, a
   comet at V2 to V3, the Dread blast from V4) and removes it. */
void agent_end(struct Moby *moby) {
    u8 up[16];
    CollisionMaterialIsHazardEffect *effect;
    u8 weapon_level;
    s32 below_v4;

    weapon_level = weapon_table_l01[item_weapon_rows[87]].level;
    below_v4 = weapon_level < 4;
    if (!below_v4) {
        gravity_up(&moby->position, up);
        effect = dread_blast_spawn(&moby->position, up);
        if (effect != 0) {
            effect->parent = (s32)moby->parent;
        }
    } else if (weapon_level == 0 || !below_v4) {
        moby_play_sound(0, 0, moby);
        explosion_spawn(&moby->position, 0, 20, 20, 20, 20, 0, 2, 0.5f, 0.0f, 0.0f, 2.0f,
                      level_custom_gravity_get_003C39A8() == 0, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        ball_damage_pushed(moby, &moby->position, 0x1010000, 0, 1, 0, 2.0f, weapon_table_l01[item_weapon_rows[87]].damage, 0.0f);
    }
    if (hero_ground_carry_check() != 0) {
        explosion_spawn(&moby->position, 0, 3, 3, 3, 6, 3, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    agent_remove(moby);
}
/* localdecomp:end func_L01_003C39A8 */

/* localdecomp:start func_L01_003C3C50 */
extern s32 agent_list_full(void);

/* Adds an agent to the eight-entry live list; when the list is full, ends a random agent and
   takes its place. */
void agent_list_add(u8 *moby) {
    s32 i;
    if (((s32 (*)(u8 *))agent_list_full)(moby) == 0) {
        for (i = 0; i < 8; i++) {
            if (((u8 **)agent_live_list)[i] == 0) {
                ((u8 **)agent_live_list)[i] = moby;
                return;
            }
        }
    } else {
        s32 victim = rand_below(8);
        agent_end(((u8 **)agent_live_list)[victim]);
        ((u8 **)agent_live_list)[victim] = moby;
    }
}
/* localdecomp:end func_L01_003C3C50 */

/* localdecomp:start func_L01_003C3CE8 */
extern s32 D_L01_002BB3E0[];
/* Class interface data lookup: for kind 0 returns D_L01_002BB3E0 and writes its size, 104, to
   the third argument; any other kind returns 0 and writes nothing. */
s32 *func_L01_003C3CE8(s32 class_id, s32 kind, s32 *size_out) {
    if (kind == 0) {
        *size_out = 104;
        return D_L01_002BB3E0;
    }
    return 0;
}
/* localdecomp:end func_L01_003C3CE8 */

/* localdecomp:start func_L01_003C3D08 */
extern void transport_init();
extern void transport_boarding_check(struct Moby *, struct TransportVars *);
extern void transport_hero_walk_end(struct Moby *, TransportWalkVars *);
extern s32 transport_called_stop(s32, struct TransportVars *);
extern void transport_set_stop(struct Moby *, s32, s32);
extern void transport_teleport_to_cuboid(void *, void *, int);
extern void transport_show(struct Moby *, struct TransportShowVars *);
extern void transport_ramp_snap_open(void *, s32);
extern s32 point_in_cuboid(u8 *, s32, s32);
extern s32 ship_flight_step(struct Moby *, u8 *);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void transport_ramp_open(struct Moby *, u8 *);
extern s32 transport_hero_aboard(struct Moby *);
extern void transport_barrier_off(void *, struct TransportVars *);
extern void transport_barrier_on(s32, struct TransportVars *);
extern void transport_ramp_close(struct Moby *, u8 *);
extern void ship_flight_start(struct Moby *, u8 *, s32, s32, s32);
extern void transport_hide(void *, TransportParticleVars *);
extern void transport_camera_update(struct Moby *, struct TransportVars *);
extern void transport_ride_end(s32, s32);
extern f32 ship_path_distance_left(struct Moby *, u8 *, f32);
void transport_seat_hero(s32, s32, s32);
extern void class_sounds_stop(s32, s32);
extern s32 transport_scenery_shown(void *, struct TransportVars *);
extern void transport_store_base_pose(struct TransportVars *, vu0_q *, vu0_q *);
extern s32 game_mode_in_cutscene(void);
extern void transport_bob(struct Moby *, u8 *, f32 *, f32 *, f32 *);
extern f32 angle_between(f32, f32);
extern void transport_update_parts(struct Moby *, struct TransportVars *);
extern s32 ship_ramp_open(struct Moby *, u8 *);
extern s32 ship_ramp_close(struct Moby *, u8 *);
extern void transport_squad_show(void *, TransportSquadOwnerVars *);
extern void transport_squad_hide(void *, TransportSquadOwnerVars *);
extern s32 transport_in_alt_chunk(struct Moby *);
extern void draw_callback_add(void *, void *);
extern void ship_effects_draw(u8 *);

extern u8 hero_position[];
extern u8 progress_flags[][16];
extern s16 D_001A4DC0[];
extern struct Pad *hero_pad;
extern s32 level_current;
extern s32 level_chunk_current[];
extern f32 screen_fade_level;
extern s32 transport_depart_frames;
extern f32 transport_depart_fade_distance;
extern f32 transport_depart_black_distance;
extern f32 transport_arrive_fade_distance;
extern f32 transport_arrive_black_distance;
extern s32 transport_skip_fade_frames;
__asm__(".extern D_L01_001DECD8, 4");
__asm__(".extern D_L01_001DECDC, 4");
__asm__(".extern D_L01_001DECE0, 4");
__asm__(".extern D_L01_001DECE4, 4");
__asm__(".extern D_L01_001DECE8, 4");
__asm__(".extern D_L01_001DECF8, 4");

typedef struct {
    vu0_q base_position;
    vu0_q base_angles;
    u8 pad20[0x4C - 0x20];
    s32 owner;
    u8 pad50[0xA0 - 0x50];
    s32 slot;
    s32 unk_A4;
    s32 slot2;
    s32 unk_AC;
    s32 ramp_state;
    u8 padB4[0xC8 - 0xB4];
    s32 unk_C8;
    u8 padCC[0xD8 - 0xCC];
    s32 owner2;
    u8 padDC[4];
    s32 unk_E0;
    u8 padE4[0xF0 - 0xE4];
    s32 timer;
    f32 bob_weight;
    f32 unk_F8;
    f32 unk_FC;
    u8 unk_100;
    u8 unk_101;
    u8 pad102[2];
    s32 unk_104;
    s32 unk_108;
    s32 unk_10C;
    vu0_q unk_110;
    f32 angle_b;
    f32 angle_b2;
    f32 angle_b3;
    u8 pad12C[0x674 - 0x12C];
    f32 ramp_angle;
    u8 pad678[0x6A8 - 0x678];
    f32 ramp_extension;
    u8 pad6AC[0x6BC - 0x6AC];
    s32 stop;
    s32 unk_6C0[4];
    s32 unk_6D0[4];
    s32 unk_6E0[4];
    u8 pad6F0[0x10];
    s32 unk_700[4];
    s32 unk_710[4];
    u8 pad720[0x750 - 0x720];
    s32 unk_750[4];
} TransportFlightVars;


static __inline__ s32 stop_003C3D08(s32 id, s32 owner)
{
    if (id != -1) {
        struct SoundSlot *e = sound_slots_base + id * 128;
        if (e->owner == owner && e->state != 0) {
            sound_stop(id);
        }
    }
    return -1;
}

/* Update of a transport that flies between up to four stops in a level (probably a troop
   dropship). It comes when the hero enters a stop's call area, lands, lowers its ramp while
   boarded, leaves, or carries the hero through a flight with a scripted camera and screen fade.
   It also bobs, keeps its sounds, parts and passengers in step with the loaded level chunk. */
void transport_flight_update(struct Moby *moby)
{
    u8 *vars_bytes = moby->pvar;
    TransportFlightVars *vars = (TransportFlightVars *)vars_bytes;
    vu0_v4 previous_position;
    vu0_v4 previous_angles;
    s32 i;
    s32 result;
    s32 sound_owner;
    s32 stop_chunk;
    s32 t;
    s32 parts_updated;
    f32 distance_left;
    f32 bob_height, bob_tilt_x, bob_tilt_y;

    if (moby->state == 0) {
        transport_init(moby, vars_bytes);
    }
    previous_position = moby->position;
    previous_angles = moby->rotation;
    *(vu0_q *)&moby->position = vars->base_position;
    *(vu0_q *)&moby->rotation = vars->base_angles;
    transport_boarding_check(moby, vars_bytes);
    transport_hero_walk_end((struct Moby *)moby, (TransportWalkVars *)vars_bytes);
    /* States: 1-2 away, 3 arriving, 4 landed, 5 waiting to leave, 6 leaving, 7 gone, 8-10
       departure with the hero, 11-12 arrival with the hero. */
    switch (moby->state) {
    case 1:
        i = transport_called_stop((s32)moby, vars_bytes);
        if (i >= 0) {
            if (i != vars->stop) {
                transport_set_stop(moby, i, 0);
            }
            transport_teleport_to_cuboid(moby, vars_bytes, vars->unk_6D0[i]);
            transport_show(moby, vars_bytes);
            transport_ramp_snap_open(moby, (s32)vars_bytes);
            moby_set_state(moby, 4, -1);
        } else {
            s32 t = vars->unk_710[vars->stop];
            if (t != -1 && point_in_cuboid(hero_position, t, 0)) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 2:
        i = transport_called_stop((s32)moby, vars_bytes);
        if (i >= 0) {
            if (i != vars->stop) {
                transport_set_stop(moby, i, 0);
            }
            transport_teleport_to_cuboid(moby, vars_bytes, vars->unk_6D0[i]);
            transport_show(moby, vars_bytes);
            transport_ramp_snap_open(moby, (s32)vars_bytes);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            transport_show(moby, vars_bytes);
        }
        result = ship_flight_step(moby, vars_bytes);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        if (result == 2) {
            vars->unk_C8 = 0;
            transport_ramp_open(moby, vars_bytes);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        i = transport_called_stop((s32)moby, vars_bytes);
        if (i >= 0 && i != vars->stop) {
            transport_set_stop(moby, i, 0);
            transport_teleport_to_cuboid(moby, vars_bytes, vars->unk_6D0[i]);
            transport_show(moby, vars_bytes);
            transport_ramp_snap_open(moby, (s32)vars_bytes);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 5:
        if (transport_hero_aboard((struct Moby *)moby)) {
            transport_barrier_off(moby, vars_bytes);
            transport_ramp_open(moby, vars_bytes);
        } else {
            transport_barrier_on((s32)moby, vars_bytes);
            transport_ramp_close(moby, vars_bytes);
        }
        if (vars->ramp_state == 0) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            transport_ramp_close(moby, vars_bytes);
            ship_flight_start(moby, vars_bytes, vars->unk_700[vars->stop], -1, 0);
        }
        result = ship_flight_step(moby, vars_bytes);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        if (result != 0) {
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            transport_hide(moby, (TransportParticleVars *)vars_bytes);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            vars->timer = 0;
        }
        D_001A4DC0[0] = 2;
        transport_camera_update(moby, vars_bytes);
        if (vars->timer != 0) {
            if (timer_tick(&vars->timer)) {
                screen_fade_level = 2.0f;
                transport_ride_end((s32)moby, (s32)vars_bytes);
                moby_set_state(moby, 10, -1);
            } else {
                screen_fade_level = (1.0f - (f32)vars->timer / (f32)transport_skip_fade_frames) * 1.1f;
            }
        } else if (hero_pad->menu_pressed & 0x40) {
            vars->timer = transport_skip_fade_frames;
        }
        moby->state_time++;
        if (moby->state_time > (transport_depart_frames * 5 + 2) / 6) {
            transport_ramp_close(moby, vars_bytes);
            moby_set_state(moby, 9, -1);
        } else {
            transport_seat_hero((s32)moby, (s32)vars_bytes, 1);
        }
        break;
    case 9:
        D_001A4DC0[0] = 2;
        if (vars->timer != 0) {
            if (timer_tick(&vars->timer)) {
                screen_fade_level = 2.0f;
                transport_ride_end((s32)moby, (s32)vars_bytes);
                moby_set_state(moby, 10, -1);
            } else {
                screen_fade_level = (1.0f - (f32)vars->timer / (f32)transport_skip_fade_frames) * 1.1f;
            }
        } else if (hero_pad->menu_pressed & 0x40) {
            vars->timer = transport_skip_fade_frames;
        }
        result = ship_flight_step(moby, vars_bytes);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        transport_camera_update(moby, vars_bytes);
        distance_left = ship_path_distance_left(moby, vars_bytes, transport_depart_fade_distance + transport_depart_black_distance + 1.0f);
        if (distance_left < transport_depart_fade_distance + transport_depart_black_distance) {
            if (distance_left < transport_depart_black_distance) {
                screen_fade_level = 2.0f;
                distance_left = 0.0f;
            } else {
                screen_fade_level = 1.0f - (distance_left - transport_depart_black_distance) / transport_depart_fade_distance;
            }
        }
        if (distance_left == 0.0f || result != 0) {
            screen_fade_level = 2.0f;
            transport_ride_end((s32)moby, (s32)vars_bytes);
            moby_set_state(moby, 10, -1);
        } else {
            transport_seat_hero((s32)moby, (s32)vars_bytes, 1);
        }
        break;
    case 11:
        if (moby_state_entered(moby)) {
            vars->timer = 0;
        }
        D_001A4DC0[0] = 2;
        if (vars->timer != 0) {
            if (timer_tick(&vars->timer)) {
                screen_fade_level = 2.0f;
                transport_ride_end((s32)moby, (s32)vars_bytes);
                moby_set_state(moby, 12, -1);
            } else {
                screen_fade_level = (1.0f - (f32)vars->timer / (f32)transport_skip_fade_frames) * 1.1f;
            }
        } else if (hero_pad->menu_pressed & 0x40) {
            vars->timer = transport_skip_fade_frames;
        }
        result = ship_flight_step(moby, vars_bytes);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        transport_camera_update(moby, vars_bytes);
        distance_left = ship_path_distance_left(moby, vars_bytes, transport_arrive_fade_distance + transport_arrive_black_distance + 1.0f);
        if (distance_left < transport_arrive_fade_distance + transport_arrive_black_distance) {
            if (distance_left < transport_arrive_black_distance) {
                screen_fade_level = 2.0f;
                distance_left = 0.0f;
            } else {
                screen_fade_level = 1.0f - (distance_left - transport_arrive_black_distance) / transport_arrive_fade_distance;
            }
        }
        if (distance_left == 0.0f || result != 0) {
            screen_fade_level = 2.0f;
            transport_ride_end((s32)moby, (s32)vars_bytes);
            moby_set_state(moby, 12, -1);
        } else {
            transport_seat_hero((s32)moby, (s32)vars_bytes, 1);
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            vars->unk_C8 = 0;
        }
    case 10:
        screen_fade_level = 2.0f;
        D_001A4DC0[0] = 2;
        break;
    }

    if (vars->unk_AC != level_chunk_current[0]) {
        class_sounds_stop(0, vars->owner);
        if (vars->owner2 != 0) {
            class_sounds_stop(0, vars->owner2);
        }
        vars->slot = -1;
        class_sounds_stop(1, vars->owner);
        if (vars->owner2 != 0) {
            class_sounds_stop(1, vars->owner2);
        }
        vars->slot2 = -1;
        vars->unk_AC = level_chunk_current[0];
    }
    if (level_chunk_current[0] == vars->unk_E0) {
        sound_owner = vars->owner2;
    } else {
        sound_owner = vars->owner;
    }
    if (transport_scenery_shown(moby, vars_bytes)) {
        parts_updated = 0;
        if (!sound_slot_active_for_moby(sound_owner, vars->slot2)) {
            if (hero.state != 0x74) {
                if (vars->unk_6E0[vars->stop] != 0 ||
                    moby->state == 8 || moby->state == 9 || moby->state == 10 || moby->state == 11 || moby->state == 12) {
                    vars->slot2 = ((s32 (*)(s32, s32, s32))moby_play_sound)(1, 4, sound_owner);
                } else {
                    vars->slot2 = stop_003C3D08(vars->slot2, sound_owner);
                }
            } else {
                vars->slot2 = stop_003C3D08(vars->slot2, sound_owner);
            }
        } else if (hero.state == 0x74) {
            vars->slot2 = stop_003C3D08(vars->slot2, sound_owner);
        }
        transport_store_base_pose(vars_bytes, &moby->position, &moby->rotation);
        if (game_mode_in_cutscene() && vars->bob_weight > 0.0f) {
            vars->bob_weight = vars->bob_weight - 0.020000001f;
            if (vars->bob_weight < 0.0f) {
                vars->bob_weight = 0.0f;
            }
        } else if (vars->bob_weight < 1.0f) {
            vars->bob_weight = vars->bob_weight + 0.020000001f;
            if (1.0f < vars->bob_weight) {
                vars->bob_weight = 1.0f;
            }
        }
        if (0.0f < vars->bob_weight) {
            transport_bob(moby, vars_bytes, &bob_height, &bob_tilt_x, &bob_tilt_y);
            moby->position.z = moby->position.z + bob_height * vars->bob_weight;
            moby->rotation.x = angle_add(moby->rotation.x, bob_tilt_x * vars->bob_weight);
            moby->rotation.y = angle_add(moby->rotation.y, bob_tilt_y * vars->bob_weight);
        }
        if (vec_distance_squared(&moby->position, &vars->unk_110) > 9.9999994e-11f ||
            angle_between(moby->rotation.x, vars->angle_b) > 1.7453292e-06f ||
            angle_between(moby->rotation.y, vars->angle_b2) > 1.7453292e-06f ||
            angle_between(moby->rotation.z, vars->angle_b3) > 1.7453292e-06f) {
            transport_update_parts(moby, vars_bytes);
            parts_updated = 1;
        }
        switch (vars->ramp_state) {
        case 0:
            vars->slot = stop_003C3D08(vars->slot, sound_owner);
            break;
        case 1:
            if (ship_ramp_open(moby, vars_bytes)) {
                vars->slot = stop_003C3D08(vars->slot, sound_owner);
                vars->ramp_state = 2;
            } else if (!sound_slot_active_for_moby(sound_owner, vars->slot) &&
                       hero.state != 0x74) {
                vars->slot = ((s32 (*)(s32, s32, s32))moby_play_sound)(0, 4, sound_owner);
            }
            break;
        case 2:
            vars->slot = stop_003C3D08(vars->slot, sound_owner);
            ship_ramp_open(moby, vars_bytes);
            break;
        case 3:
            if (ship_ramp_close(moby, vars_bytes)) {
                vars->slot = stop_003C3D08(vars->slot, sound_owner);
                vars->ramp_state = 0;
            } else if (!sound_slot_active_for_moby(sound_owner, vars->slot) &&
                       hero.state != 0x74) {
                vars->slot = ((s32 (*)(s32, s32, s32))moby_play_sound)(0, 4, sound_owner);
            }
            break;
        }
        if (!parts_updated) {
            if (fabs_asm(vars->ramp_angle - vars->unk_F8) > 1.7453292e-06f ||
                fabs_asm(vars->ramp_extension - vars->unk_FC) > 9.9999997e-06f) {
                transport_update_parts(moby, vars_bytes);
            }
        }
    } else {
        vars->slot = stop_003C3D08(vars->slot, sound_owner);
        vars->slot2 = stop_003C3D08(vars->slot2, sound_owner);
    }
    if (transport_scenery_shown(moby, vars_bytes)) {
        switch (moby->state) {
        case 8:
        case 9:
        case 10:
            t = vars->unk_750[vars->stop];
            if (t < 0) {
                stop_chunk = vars->unk_6C0[vars->stop];
            } else {
                stop_chunk = t;
            }
            break;
        case 11:
        case 12:
            t = vars->unk_750[vars->unk_104];
            if (t < 0) {
                stop_chunk = vars->unk_6C0[vars->unk_104];
            } else {
                stop_chunk = t;
            }
            break;
        default:
            stop_chunk = vars->unk_6C0[vars->stop];
            break;
        }
    } else {
        stop_chunk = -1;
    }
    if (vars->unk_108 != -1) {
        if (level_current == 9 && level_chunk_current[0] == vars->unk_E0) {
            transport_squad_show(moby, (TransportSquadOwnerVars *)vars_bytes);
        } else if (vars->unk_101 != 0 || stop_chunk != level_chunk_current[0] ||
                   (vars->unk_10C != -1 && !(progress_flags[level_current][vars->unk_10C] & 0x80))) {
            transport_squad_hide(moby, (TransportSquadOwnerVars *)vars_bytes);
        } else {
            transport_squad_show(moby, (TransportSquadOwnerVars *)vars_bytes);
        }
    }
    if (transport_scenery_shown(moby, vars_bytes) && stop_chunk == level_chunk_current[0] && !transport_in_alt_chunk(moby)) {
        draw_callback_add(ship_effects_draw, moby);
    }
}
/* localdecomp:end func_L01_003C3D08 */

/* localdecomp:start func_L01_003C4C40 */
typedef struct {
    u8 pad0[0x10];
    s16 unk_10;
    u8 pad12[0x1C - 0x12];
    u8 unk_1C;
    u8 pad1D[0x20 - 0x1D];
} TransportSceneryTie;
typedef struct {
    u8 pad0[0x20];
    s32 unk_20;
    s32 moby_group;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    u8 pad3C[4];
    struct Moby *unk_40;
    struct Moby *unk_44;
    struct Moby *unk_48;
    struct Moby *unk_4C;
    struct Moby *unk_50;
    struct Moby *unk_54;
    s32 a[6];
    s32 b[4];
    s32 c[4];
    s32 unk_90;
    s32 unk_94;
    f32 unk_98;
    f32 unk_9C;
    s32 unk_A0;
    s32 unk_A4;
    s32 unk_A8;
    s32 unk_AC;
    s32 unk_B0;
    f32 unk_B4;
    f32 unk_B8;
    f32 unk_BC;
    u8 padC0[0x10];
    s32 unk_D0;
    s32 unk_D4;
    struct Moby *unk_D8;
    struct Moby *unk_DC;
    u8 padE0[0x14];
    f32 unk_F4;
    f32 unk_F8;
    f32 unk_FC;
    u8 unk_100;
    u8 unk_101;
    u8 unk_102;
    u8 unk_103;
    u8 pad104[4];
    s32 unk_108;
    u8 pad10C[4];
    vu0_q unk_110;
    vu0_q unk_120;
    u8 pad130[0x40];
    u8 unk_170[0x4D];
    u8 unk_1BD;
    u8 pad1BE[0x670 - 0x1BE];
    u8 unk_670[0x20];
    u8 unk_690[0x2C];
    s32 unk_6BC;
    u8 pad6C0[0x40];
    s32 unk_700[4];
    u8 pad710[0x10];
    s32 unk_720[4];
    u8 pad730[0x50];
    s32 unk_780[4];
    s32 unk_790[4];
} TransportVars;
extern u16 *moby_groups[];
extern struct Moby *moby_array_003C4C40;
extern s32 moby_group_total;
extern u16 **tie_groups;
extern u8 *tie_bounds;
extern f32 transport_bob_height;
__asm__(".extern D_L01_001DEC54, 4");
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void fill_words(void *, s32, s32);
extern void attachment_set_extra(void *, s32, s32, void *, s32);
extern void ship_set_destination(void *, void *, s32);
extern void spline_measure_segments(s32, s32);

static __inline__ struct Moby *moby_003C4C40(u16 id)
{
    return moby_array_003C4C40 + (id & 0x7FFF);
}

static __inline__ s32 index_003C4C40(struct Moby *e)
{
    return e - moby_array_003C4C40;
}

/* Initializes the transport: links the mobys of its group by class (hull, parts, ramp, barrier),
   switches on its scenery group, resets the ramp, bob, particles and sounds, and places it at
   its starting stop. */
void transport_init(struct Moby *moby, TransportVars *vars)
{
    u16 *members;
    s32 i;
    s32 j;

    moby_build_attachment_transforms(moby, vars->unk_170, 16, vars->moby_group, vars->unk_20, -1, 7, 0);
    vars->unk_1BD = 1;
    fill_words(&vars->unk_40, 0, 24);
    members = moby_groups[vars->moby_group];
    while ((vars->moby_group & 0xFF) != 0xFF && vars->moby_group <= moby_group_total && members != 0 &&
           ((s16)members[-1] >= 0 || members == moby_groups[vars->moby_group])) {
        struct Moby *member = moby_003C4C40(*members);
        s16 oclass;

        if (member == 0) {
            break;
        }
        member->draw_dist = 0x80;
        oclass = member->oclass;
        if (oclass == vars->unk_34) {
            vars->unk_48 = member;
        } else if (oclass == vars->unk_90) {
            vars->unk_40 = member;
        } else if (oclass == vars->unk_94) {
            vars->unk_44 = member;
        } else if (oclass != vars->unk_30) {
            if (oclass == vars->unk_28) {
                vars->unk_4C = member;
                attachment_set_extra(vars->unk_170, 0, index_003C4C40(member), vars->unk_670, 0x60);
            } else if (oclass == vars->unk_2C) {
                vars->unk_50 = member;
                attachment_set_extra(vars->unk_170, 0, index_003C4C40(member), vars->unk_690, 0x60);
            } else if (oclass == vars->unk_38) {
                vars->unk_54 = member;
                attachment_set_extra(vars->unk_170, 0, index_003C4C40(member), vars->unk_690, 0x60);
                member->collision = 0;
            }
        }
        members++;
    }
    vars->unk_40->mode_flags |= 0x41;
    vars->unk_44->mode_flags |= 0x41;
    vars->unk_48->mode_flags |= 0x41;
    {
        u16 *scenery;

        for (scenery = tie_groups[vars->unk_20];
             scenery != 0 && ((s16)scenery[-1] >= 0 || scenery == tie_groups[vars->unk_20]);
             scenery++) {
            TransportSceneryTie *piece = (TransportSceneryTie *)tie_bounds + (*scenery & 0x7FFF);

            if (piece == 0) {
                break;
            }
            piece->unk_1C = 0x80;
            piece->unk_10 = 0x7F80;
        }
    }
    if (vars->unk_D0 != -1) {
        vars->unk_D8 = moby_array_003C4C40 + vars->unk_D0;
    }
    if (vars->unk_D4 != -1) {
        vars->unk_DC = moby_array_003C4C40 + vars->unk_D4;
    }
    moby->update_dist = 0xFF;
    vars->unk_100 = 0;
    vars->unk_B0 = 0;
    vars->unk_98 = 0.0f;
    vars->unk_9C = 0.0f;
    vars->unk_F8 = 0.0f;
    vars->unk_FC = 0.0f;
    vars->unk_A4 = 0;
    vars->unk_A0 = -1;
    vars->unk_A8 = -1;
    vars->unk_AC = -1;
    vars->unk_B4 = rand_range(-transport_bob_height, transport_bob_height);
    vars->unk_B8 = rand_range(0.0f, 3.1415927f);
    vars->unk_BC = rand_range(0.0f, 3.1415927f);
    vars->unk_F4 = 1.0f;
    for (j = 0; j < 6; j++) {
        vars->a[j] = 0;
    }
    for (j = 0; j < 4; j++) {
        vars->b[j] = 0;
        vars->c[j] = 0;
    }
    qzero(&vars->unk_110);
    qzero(&vars->unk_120);
    vars->unk_6BC = transport_start_stop(moby, (u8 *)vars);
    ship_set_destination(moby, vars, 1);
    transport_store_base_pose((u8 *)vars, &moby->position, &moby->rotation);
    vars->unk_102 = 1;
    if (vars->unk_108 != -1) {
        transport_squad_hide(moby, (TransportSquadOwnerVars *)vars);
    }
    vars->unk_103 = 0;
    for (i = 0; i < 4; i++) {
        if (vars->unk_700[i] != -1) {
            spline_measure_segments(vars->unk_700[i], 0);
        }
        if (vars->unk_720[i] != -1) {
            spline_measure_segments(vars->unk_720[i], 0);
        }
        if (vars->unk_780[i] != -1) {
            spline_measure_segments(vars->unk_780[i], 0);
        }
        if (vars->unk_790[i] != -1) {
            spline_measure_segments(vars->unk_790[i], 0);
        }
    }
}
/* localdecomp:end func_L01_003C4C40 */

/* localdecomp:start func_L01_003C5110 */

extern void moby_update_bounds(struct TransportPartsSavePart *a0);

/* Refreshes each of the transport's five part mobys and saves its position and angles, so the
   next move is measured from here. */
void transport_parts_save_pose(void *moby, struct TransportRecord *vars) {
    s32 i;
    u8 **parts = (u8 **)&vars->unk_00[64];
    for (i = 4; i >= 0; i--) {
        struct Moby *part = *parts++;
        if (part != 0) {
            struct TransportPartsSavePosePartVars *part_vars = part->pvar;
            moby_update_bounds(part);
            part_vars->unk_70 = part->position;
            part_vars->unk_80 = part->rotation;
        }
    }
}
/* localdecomp:end func_L01_003C5110 */

/* localdecomp:start func_L01_003C5188 */
extern void moby_record_motion(void *, void *, void *, void *);

/* Refreshes each of the five part mobys and records its movement since the saved pose in its
   pvars (probably so it carries whoever stands on it), then saves the new pose. */
void transport_parts_track_motion(struct Moby *moby, u8 *vars) {
    u8 **parts = (u8 **)(vars + 0x40);
    s32 i;

    for (i = 0; i < 5; i++) {
        struct Moby *part = parts[i];

        if (part != 0) {
            struct TransportPartsTrackMotionPartVars *part_vars = part->pvar;
            vu0_q delta;

            moby_update_bounds(part);
            vec_sub_ab(&delta, &part->position, &part_vars->position);
            moby_record_motion(&part_vars->unk_00[48], &delta, &part_vars->rot, &part->rotation);
            part_vars->position = part->position;
            part_vars->rot = part->rotation;
        }
    }
}
/* localdecomp:end func_L01_003C5188 */

/* localdecomp:start func_L01_003C5220 */

extern void moby_attachments_place(struct Moby *, u8 *);
extern void transport_parts_track_motion(struct Moby *, u8 *);

/* Rebuilds the transport's matrix, places its attached parts, records the pose and ramp values
   they were built from and updates the parts' motion. */
void transport_update_parts(struct Moby *moby, struct TransportVars *vars) {
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    moby_attachments_place(moby, vars->links);
    vars->unk_110 = moby->position;
    vars->unk_120 = moby->rotation;
    vars->unk_F8 = vars->wanted_angle;
    vars->unk_FC = vars->unk_6A8;
    transport_parts_track_motion(moby, vars);
}
/* localdecomp:end func_L01_003C5220 */

/* localdecomp:start func_L01_003C5290 */
extern vu0_v4 transport_engine_offsets[];
extern s32 D_L01_001DECFC;
extern f32 D_L01_001DED00;
extern f32 D_L01_001DED04;
extern s32 D_L01_001DED10;
extern s32 D_L01_001DED14;
extern f32 D_L01_001DED18;
extern f32 D_L01_001DED1C;
extern vu0_v4 transport_jet_offsets[] __attribute__((section(".sdata")));
extern f32 D_L01_001DEDB8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DECFC, 4");
__asm__(".extern D_L01_001DED00, 4");
__asm__(".extern D_L01_001DED04, 4");
__asm__(".extern D_L01_001DED10, 4");
__asm__(".extern D_L01_001DED14, 4");
__asm__(".extern D_L01_001DED18, 4");
__asm__(".extern D_L01_001DED1C, 4");
__asm__(".extern D_L01_001DED20, 4");
__asm__(".extern D_L01_001DEDB8, 4");
extern void attachments_show(void *, s32, s32);
extern struct Particle *particle_spawn_on_moby(void *, struct Moby *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u16 unk_34;
} TransportShowVarsUnk40;

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u16 unk_34;
} TransportShowVarsUnk44;

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u16 unk_34;
} TransportShowVarsUnk48;

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u16 unk_34;
} TransportShowVarsUnk54;


/* Brings the transport out: shows its attachments, sets mode bits 0x41 on its part mobys, turns
   the barrier off, places the parts and spawns any missing engine particles. */
void transport_show(struct Moby *moby, struct TransportShowVars *vars)
{
    TransportParticleVars *parts_vars = (TransportParticleVars *)vars;
    s32 i;
    struct Particle *particle;

    attachments_show(vars->unk_170, 128, 1);
    ((TransportShowVarsUnk40 *)vars->unk_40)->unk_34 |= 0x41;
    ((TransportShowVarsUnk44 *)vars->unk_44)->unk_34 |= 0x41;
    ((TransportShowVarsUnk48 *)vars->unk_48)->unk_34 |= 0x41;
    if (vars->unk_54) {
        ((TransportShowVarsUnk54 *)vars->unk_54)->unk_34 |= 0x41;
        transport_barrier_off(moby, vars);
    }
    transport_update_parts(moby, vars);
    for (i = 0; i < 6; i++) {
        if (parts_vars->a[i] == 0) {
            particle = particle_spawn_on_moby(&transport_engine_offsets[i], moby, D_L01_001DECFC, -1, 1, -1, 0, -1,
                                  D_L01_001DED00 * 210000.0f, D_L01_001DED04, 1.0f, 0, 0);
            parts_vars->a[i] = (s32)particle;
            if (particle) particle->blend = 0x44;
        }
    }
    for (i = 0; i < 4; i++) {
        if (parts_vars->b[i] == 0) {
            particle = particle_spawn_on_moby(&transport_jet_offsets[i], moby, D_L01_001DED10, -1, 1, -1, 3, -1,
                                  D_L01_001DEDB8[i] * 210000.0f, D_L01_001DED18, 1.0f, 0, 0);
            parts_vars->b[i] = (s32)particle;
            if (particle) particle->blend = 0x44;
        }
        if (parts_vars->c[i] == 0) {
            particle = particle_spawn_on_moby(&transport_jet_offsets[i], moby, D_L01_001DED14, -1, 1, -1, 0, -1,
                                  D_L01_001DEDB8[i] * 210000.0f, D_L01_001DED1C, 1.0f, 0, 0);
            parts_vars->c[i] = (s32)particle;
            if (particle) particle->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L01_003C5290 */

/* localdecomp:start func_L01_003C54E8 */
extern void transport_barrier_off(void *self, struct TransportVars *obj);

extern void attachments_release(void *, s32);
extern void particle_free(s32);

/* Puts the transport away: hides its attachments, turns the barrier off and frees all its
   particles. */
void transport_hide(void *moby, TransportParticleVars *vars) {
    s32 i;

    attachments_release(vars->links, 0);
    ((void (*)(void *, TransportParticleVars *))transport_barrier_off)(moby, vars);
    for (i = 0; i < 6; i++) {
        if (vars->a[i] != 0) {
            particle_free(vars->a[i]);
            vars->a[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (vars->b[i] != 0) {
            particle_free(vars->b[i]);
            vars->b[i] = 0;
        }
        if (vars->c[i] != 0) {
            particle_free(vars->c[i]);
            vars->c[i] = 0;
        }
    }
}
/* localdecomp:end func_L01_003C54E8 */

/* localdecomp:start func_L01_003C55B8 */
/*
 * Returns whether the first piece of the transport's scenery group has a non-zero byte, which is
 * read as the transport being present.
 */
s32 transport_scenery_shown(void *moby, struct TransportVars *vars) {
    u16 *group = tie_groups[vars->unk_20];
    u8 *piece = tie_bounds + ((*group & 0x7FFF) << 5);

    return piece[0x1C] != 0;
}
/* localdecomp:end func_L01_003C55B8 */

/* localdecomp:start func_L01_003C55F8 */
extern s32 transport_last_stop_index;
/* Returns the stop the transport was last sent to (`transport_last_stop_index`). */
s32 transport_last_stop(void) {
    return transport_last_stop_index;
}
/* localdecomp:end func_L01_003C55F8 */

/* localdecomp:start func_L01_003C5600 */
/* Returns the byte at pvar +0x103 of the transport, set once the hero has boarded it. */
u8 transport_is_boarded(struct Moby *moby) {
    return *((u8 *)moby->pvar + 0x103);
}
/* localdecomp:end func_L01_003C5600 */

/* localdecomp:start func_L01_003C5610 */
/* Snaps the transport's ramp fully open. */
void transport_ramp_open_now(struct Moby *moby) {
    transport_ramp_snap_open(moby, (s32)moby->pvar);
}
/* localdecomp:end func_L01_003C5610 */

/* localdecomp:start func_L01_003C5630 */
extern void transport_ramp_reset_shut(void *, s32);
/* Snaps the transport's ramp shut and stops its ramp sound. */
void transport_ramp_shut_now(struct Moby *moby) {
    transport_ramp_reset_shut(moby, (s32)moby->pvar);
}
/* localdecomp:end func_L01_003C5630 */

/* localdecomp:start func_L01_003C5650 */
extern void moby_set_triggered(struct Moby *o, s32 a);

/* Marks the transport as triggered and as boarded. */
void transport_trigger_board(struct Moby *moby) {
    struct TransportTriggerBoardVars *vars = moby->pvar;
    moby_set_triggered(moby, 1);
    vars->unk_103 = 1;
}
/* localdecomp:end func_L01_003C5650 */

/* localdecomp:start func_L01_003C5688 */
/* Sets the transport's boarded flag (pvar +0x103). */
void transport_set_boarded(struct Moby *moby) {
    ((u8 *)moby->pvar)[259] = 1;
}
/* localdecomp:end func_L01_003C5688 */

/* localdecomp:start func_L01_003C5698 */
extern u8 level_progress_flags_copy[1];

/* Returns the stop the transport starts at: the alternate one once the moby's progress flag or
   the level flag at pvar +0x6B4 is set, else the default. */
s32 transport_start_stop(struct Moby *moby, struct Transport3Vars *vars) {
    s32 flag;
    if ((moby->mission != 0xFF && (progress_flags[level_current][moby->mission] & 0x80)) ||
        ((flag = vars->unk_6B4) != -1 && (level_progress_flags_copy[flag] & 0x80))) {
        return vars->unk_6B8;
    }
    return vars->unk_6B0;
}
/* localdecomp:end func_L01_003C5698 */

/* localdecomp:start func_L01_003C5710 */

/* Stores the transport's base position and angles, before bobbing, in its pvars. */
void transport_store_base_pose(struct TransportVars *vars, vu0_q *position, vu0_q *angles) {
    *(vu0_q *)&vars->vars_addr = *position;
    *(vu0_q *)&vars->unk_10 = *angles;
}
/* localdecomp:end func_L01_003C5710 */

/* localdecomp:start func_L01_003C5728 */
extern void transport_parts_save_pose(void *a0, struct TransportRecord *a1);


/* Moves the transport at once to a position and angles: stores them as its base pose, rebuilds
   its matrix and attached parts and resets the parts' saved poses. */
void transport_teleport(struct Moby *moby, struct TransportRecord *vars, vu0_q *position, vu0_q *angles) {
    transport_store_base_pose(vars, position, angles);
    *(vu0_q *)&moby->position = *position;
    *(vu0_q *)&moby->rotation = *angles;
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    moby_attachments_place(moby, vars->unk_170);
    ((void (*)(u8 *, u8 *))transport_parts_save_pose)(moby, vars);
}
/* localdecomp:end func_L01_003C5728 */

/* localdecomp:start func_L01_003C57B0 */
extern void transport_teleport(struct Moby *m, struct TransportRecord *b, vu0_q *pos, vu0_q *dir);
extern char *level_cuboids_l01;
/* Moves the transport at once to the position and angles of level cuboid i. */
void transport_teleport_to_cuboid(void *moby, void *vars, int cuboid) {
    char *box = level_cuboids_l01 + cuboid * 128;
    ((void (*)(void *, void *, char *, char *))transport_teleport)(moby, vars, box + 48, box + 112);
}
/* localdecomp:end func_L01_003C57B0 */

/* localdecomp:start func_L01_003C57E0 */

/* Marks the transport triggered and boarded while the hero stands on it or is inside its
   boarding cuboid, and clears the trigger otherwise. Skipped while the hero is in states 49, 101
   or 116. */
void transport_boarding_check(struct Moby *moby, struct TransportVars *vars) {
    struct Hero *ratchet = &hero;
    s32 state = ratchet->state;
    if (state == 116 || state == 49 || state == 101) {
        return;
    }
    if ((s32)ratchet->ground_moby == vars->unk_48 ||
        (vars->cuboid != -1 && point_in_cuboid(&ratchet->pos, vars->cuboid, 0) != 0)) {
        moby_set_triggered(moby, 1);
        vars->unk_103 = 1;
    } else {
        moby_set_triggered(moby, 0);
    }
}
/* localdecomp:end func_L01_003C57E0 */

/* localdecomp:start func_L01_003C5888 */
extern s32 hero_move_to_status(void);
extern void hero_state_stop_or_run(void);
extern s32 moby_is_triggered(struct Moby *);
/* Ends a scripted hero walk started on the transport once it may: not for walk mode 2, not while
   the hero is still aboard with the barrier on, and only when the float at hero +0x283C is above
   0.9. Clears the walk mode when no walk is running. */
void transport_hero_walk_end(struct Moby *moby, TransportWalkVars *vars) {
    if (vars->unk_100 == 0) {
        return;
    }
    if (hero_move_to_status() != 0) {
        if (vars->unk_100 == 2) {
            return;
        }
        if (hero.state == 105) {
            return;
        }
        if (moby->state == 5 && transport_hero_aboard(moby) != 0) {
            if (vars->unk_54 == 0) {
                return;
            }
            if (vars->unk_54->collision == 0) {
                return;
            }
        }
        if (moby_is_triggered(moby) != 0) {
            return;
        }
        if (!(0.9f < hero.stick_length)) {
            return;
        }
        hero_state_stop_or_run();
        vars->unk_100 = 0;
    } else {
        vars->unk_100 = 0;
    }
}
/* localdecomp:end func_L01_003C5888 */

/* localdecomp:start func_L01_003C5970 */
extern struct U_3C41F8 moby_array __attribute__((section(".sdata")));
extern void level_chunk_load(s32, s32);


/* Loads the level chunk of the transport's current stop, brings the transport out and clears
   mode bit 0x80 on every moby of its group. */
void transport_show_at_stop(struct Moby *moby, struct TransportShowVars *vars) {
    s32 chunk = ((TransportStopChunkList *)vars)->arr[((TransportStopChunkList *)vars)->idx];
    u16 *members;
    struct Moby *member;

    if (chunk != -1 && chunk != level_chunk_current[0]) {
        level_chunk_load(chunk, 0);
    }
    transport_show(moby, vars);
    members = moby_groups[vars->moby_group_index];
    while ((vars->moby_group_index & 0xFF) != 255 && vars->moby_group_index <= moby_group_total && members != 0 &&
           ((s16)members[-1] >= 0 || members == moby_groups[vars->moby_group_index])) {
        member = (*(u8 * *)&moby_array) + ((*members & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        members++;
        member->mode_flags &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_003C5970 */

/* localdecomp:start func_L01_003C5A78 */

extern void level_chunk_load(s32 a, s32 b);

/* Loads the level chunk used for flying at stop i (the override if set, else the stop's own),
   brings the transport out and clears mode bit 0x80 on its group. */
void transport_show_for_flight(struct Moby *moby, TransportFlightChunks *vars, s32 stop) {
    u16 *members;
    struct Moby *member;
    s32 flight_chunk = vars->a1872[stop];

    if (flight_chunk == -1) {
        s32 stop_chunk = vars->a1728[stop];
        if (stop_chunk != flight_chunk && stop_chunk != level_chunk_current[0]) {
            level_chunk_load(stop_chunk, 0);
        }
    } else if (flight_chunk != level_chunk_current[0]) {
        level_chunk_load(flight_chunk, 0);
    }
    ((void (*)(struct Moby *moby, TransportFlightChunks *vars))transport_show)(moby, vars);
    for (members = moby_groups[vars->moby_group_index];
         (vars->moby_group_index & 0xFF) != 0xFF && vars->moby_group_index <= moby_group_total && members != 0 &&
         ((s16)members[-1] >= 0 || members == moby_groups[vars->moby_group_index]);
         members++) {
        member = *(struct Moby **)&moby_array + (members[0] & 0x7FFF);
        if (member == 0) {
            break;
        }
        member->mode_flags &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_003C5A78 */

/* localdecomp:start func_L01_003C5BA8 */


/* Returns the first stop whose call cuboid holds the hero and whose unlock flag, if any, is set,
   or -1. */
s32 transport_called_stop(s32 unused, struct TransportVars *vars) {
    s32 i;
    s32 *flags = (s32 *)((u8 *)vars + 1856);
    for (i = 0; i < 4; i++, flags++) {
        s32 cuboid = flags[-4];
        s32 flag;
        if (cuboid == -1) {
            continue;
        }
        flag = flags[0];
        if (flag != -1 && !(progress_flags[level_current][flag] & 0x80)) {
            continue;
        }
        if (((s32 (*)(void *cuboid, s32 flag, s32 c))point_in_cuboid)(hero_position, cuboid, 0) != 0) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_003C5BA8 */

/* localdecomp:start func_L01_003C5C60 */
extern void camera_pointer_list_add(u8 *);
/* Turns the collision of the transport's barrier moby back on. */
void transport_barrier_on(s32 moby, struct TransportVars *vars) {
    struct Moby *barrier = vars->barrier;
    if (barrier != 0 && barrier->collision == 0) {
        camera_pointer_list_add(barrier);
        barrier->collision = barrier->pclass->collision;
    }
}
/* localdecomp:end func_L01_003C5C60 */

/* localdecomp:start func_L01_003C5CA8 */
extern void camera_pointer_list_remove(struct Moby *);

/* Turns the collision of the transport's barrier moby off. */
void transport_barrier_off(void *moby, struct TransportVars *vars) {
    struct Moby *barrier = vars->barrier;
    if (barrier != 0 && barrier->collision != 0) {
        camera_pointer_list_remove(barrier);
        barrier->collision = 0;
    }
}
/* localdecomp:end func_L01_003C5CA8 */

#include "vu0.h"
/* localdecomp:start func_L01_003C5CE8 */

static __inline__ void vec_add_copy_003C5CE8(void *d, void *b, void *cd, void *cs, f32 *zp, f32 z) {
    vu0_q x, y, w;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(y), "j"(x));
    *zp = z;
    __asm__("lqc2 %0, %1" : "=j"(w) : "m"(*(vu0_v4 *)d));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(w) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(w));
}
extern f32 transport_camera_look_ahead;
extern f32 D_L01_001DECF0;
extern f32 transport_camera_look_height;
__asm__(".extern D_L01_001DECEC, 4");
__asm__(".extern D_L01_001DECF0, 4");
__asm__(".extern D_L01_001DECF4, 4");
extern vu0_v4 camera_transform[];
extern f32 vec_length_xy_front(void *);
extern f32 fast_atan2_front(f32, f32);
extern void vec_scale_front(void *, void *, f32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x760];
    /* 0x760 */ s32 unk_760;
} CollisionMaterialIsHazardVars;


/* Aims the scripted camera during a flight: it stays at the current stop's camera cuboid and
   looks at a point ahead of the transport. */
void transport_camera_update(struct Moby *moby, struct TransportVars *vars) {
    vu0_v4 target;
    vu0_v4 to_target;
    vu0_v4 angles;
    vu0_v4 camera;
    s32 i;
    f32 z;
    char *box;

    vec_scale_front(&target, moby->matrix, transport_camera_look_ahead + D_L01_001DECF0 * vars->dist);
    z = target.z + transport_camera_look_height;
    vec_add_copy_003C5CE8(&target, &moby->position, &camera, camera_transform, &target.z, z);
    vec_sub_ab(&to_target, &target, &camera);
    qzero(&angles);
    angles.y = -fast_atan2_front(vec_length_xy_front(&to_target), to_target.z);
    angles.z = fast_atan2_front(to_target.x, to_target.y);
    camera_scripted_set_angles(0, &angles);
    if ((u8)(moby->state - 11) < 2) {
        box = level_cuboids_l01 + ((CollisionMaterialIsHazardVars *)((vars->unk_104 << 2) + (u8 *)vars))->unk_760 * 128;
    } else {
        box = level_cuboids_l01 + ((CollisionMaterialIsHazardVars *)((vars->unk_6BC << 2) + (u8 *)vars))->unk_760 * 128;
    }
    camera_scripted_set_position(0, box + 0x30);
}
/* localdecomp:end func_L01_003C5CE8 */

/* localdecomp:start func_L01_003C5DF0 */
#include "vu0.h"
__asm__(".extern D_L01_001DEDD0, 8");
extern u8 transport_seat_offset[8];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} TransportSeatHeroRatchetUnk25C0;

/* Holds the hero in the transport's seat: sets his position and facing from the moby, then puts
   him in state 0x31 when the flag is set and 0x74 otherwise. */
void transport_seat_hero(s32 moby_addr, s32 unused, s32 riding) {
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 angle_add(f32, f32);
    extern void hero_change_state(s32, s32);
    vu0_v4 seat, angles;
    struct Moby *moby = (struct Moby *)moby_addr;
    struct TransportSeatHeroRatchet *ratchet;
    f32 yaw;
    vec_rotate_by_matrix(&seat, transport_seat_offset, moby->matrix);
    {
        vu0_q qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(seat));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->position));
        yaw = moby->rotation.z;
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(seat) : "j"(qr));
    }
    qzero(&angles);
    angles.z = angle_add(yaw, DEG_TO_RAD(180.0f));
    *(vu0_q *)hero_position = *(vu0_q *)&seat;
    ratchet = hero_position - 0x80;
    ((TransportSeatHeroRatchetUnk25C0 *)ratchet->body_moby)->unk_10 = *(vu0_q *)&seat;
    ratchet->angles = angles;
    if (riding) {
        if (ratchet->state != 0x31) hero_change_state(0x31, 1);
    } else {
        if (ratchet->state != 0x74) hero_change_state(0x74, 1);
    }
}
/* localdecomp:end func_L01_003C5DF0 */

/* localdecomp:start func_L01_003C5EC0 */
void transport_seat_hero(s32, s32, s32);
void camera_end_current(s32, s32);
extern s32 D_L01_001DF95C;

/* Ends a ride: ends the scripted camera, leaves the hero in the seat in state 0x74 and clears
   D_L01_001DF95C. */
void transport_ride_end(s32 moby, s32 vars) {
    camera_end_current(0, 3);
    transport_seat_hero(moby, vars, 0);
    D_L01_001DF95C = 0;
}
/* localdecomp:end func_L01_003C5EC0 */

/* localdecomp:start func_L01_003C5F10 */
extern u8 *moby_array_003C5F10;

typedef struct {
    /* 0x000 */ u8 pad_00[0x550];
    /* 0x550 */ u8 *unk_550;
} TransportSquadShowVarsView;

/* Brings the transport's squad aboard (probably Galactic Rangers): places each living member in
   its slot and makes it, its linked moby and that moby's attachment visible and solid again. */
void transport_squad_show(void *moby, TransportSquadOwnerVars *vars) {
    extern void transport_passenger_slot(void *, s32, vu0_q *, f32 *);
    extern void mat3_from_euler_vu0(u8 *, u8 *);
    extern void moby_attach_to_joint(u8 *, u8 *, s32, s32);
    vu0_q pos;
    f32 yaw;
    u16 *members;
    struct Moby *member;
    struct TransportSquadShowVars *member_vars;
    struct Moby *body;
    struct Moby *attachment;
    s32 i = 0;
    s32 group;
    members = moby_groups[vars->group];
    while (group = vars->group, (group & 255) != 255 && group <= moby_group_total && members != 0 &&
           ((s16)members[-1] >= 0 || members == moby_groups[group])) {
        member = moby_array_003C5F10 + ((*members & 0x7FFF) << 8);
        if (member == 0) break;
        if (member->state == 254) goto next;
        if (member->state == 253) goto next;
        member_vars = member->pvar;
        member->mode_flags &= 0xFFFD;
        transport_passenger_slot(moby, i, &pos, &yaw);
        *(vu0_q *)&member->position = pos;
        member->rotation.z = yaw;
        if (member_vars->moby_index == -1) goto next;
        body = moby_array_003C5F10 + (member_vars->moby_index << 8);
        *(vu0_q *)&body->position = pos;
        body->rotation.z = yaw;
        if (!(body->mode_flags & 2) && body->in_view && !(body->mode_flags & 0x80)) goto next;
        attachment = ((TransportSquadShowVarsView *)body->pvar)->unk_550;
        body->mode_flags &= 0xFFBC;
        body->mode_flags |= body->pclass->mode_flags & 0x1000;
        { s32 data = body->pclass->collision;
        body->mode_flags &= 0xFF7F;
        body->collision = data; }
        mat3_from_euler_vu0(&member->matrix[0], &member->rotation);
        mat3_from_euler_vu0(&body->matrix[0], &body->rotation);
        if (attachment != 0) {
            attachment->mode_flags &= 0xFFBE;
            attachment->mode_flags |= attachment->pclass->mode_flags & 0x1000;
            { s32 data = attachment->pclass->collision;
            attachment->mode_flags &= 0xFF7F;
            attachment->collision = data; }
            moby_attach_to_joint(body, attachment, 0, 0);
        }
next:
        i++;
        members++;
    }
    vars->active = 1;
}
/* localdecomp:end func_L01_003C5F10 */

/* localdecomp:start func_L01_003C6128 */
extern void moby_sounds_stop(TransportSquadMoby *m, s32 a1);
/* Takes the transport's squad away: flags each living member, hides its linked moby and
   attachment without collision, and stops their sounds. */
void transport_squad_hide(void *moby, TransportSquadOwnerVars *vars) {
    s16 *members;
    struct Moby *member;
    struct Moby *body;
    struct Moby *attachment;
    s32 group;

    members = ((s16 * *)&moby_groups)[vars->group];
    while (group = vars->group, (group & 0xFF) != 255 && group <= moby_group_total && members != 0 &&
             (members[-1] >= 0 || members == ((s16 * *)&moby_groups)[group])) {
        member = &(*(TransportSquadMoby * *)&moby_array)[*members & 0x7FFF];
        if (member == 0) {
            break;
        }
        if (member->state == 254) {
            goto next;
        }
        if (member->state == 253) {
            goto next;
        }
        if (member->mode_flags & 2) {
            goto next;
        }
        if (((TransportSquadVars *)member->pvar)->link == -1) {
            goto next;
        }
        body = &(*(TransportSquadMoby * *)&moby_array)[((TransportSquadVars *)member->pvar)->link];
        attachment = ((TransportSquadVars *)body->pvar)->child;
        member->mode_flags |= 2;
        body->collision = 0;
        body->mode_flags = (body->mode_flags | 0x43) & ~0x1000;
        moby_sounds_stop(body, 1);
        if (attachment != 0) {
            attachment->collision = 0;
            attachment->mode_flags = (attachment->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(attachment, 1);
        }
next:
        members++;
    }
    vars->active = 0;
}
/* localdecomp:end func_L01_003C6128 */

/* localdecomp:start func_L01_003C6288 */
typedef struct {
    u8 unk_00[0x170];
    s32 unk_170;
    s32 unk_174;
    u8 unk_178[8];
    s32 unk_180;
} V_003C6288;

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_teleport(void *, void *, s32, s32);
__asm__(".extern D_L01_001DEDD0, 8");

/* Shows the transport at its current stop and teleports the hero to its seat, facing back, in
   state 0x74. */
void transport_teleport_hero_to_seat(struct Moby *moby) {
    vu0_v4 seat;
    vu0_v4 angles;

    transport_show_at_stop(moby, moby->pvar);
    vec_rotate_by_matrix(&seat, transport_seat_offset, moby->matrix);
    vec_add_ba(&seat, &seat, &moby->position);
    qzero(&angles);
    angles.z = angle_add(moby->rotation.z, DEG_TO_RAD(180.0f));
    (*(V_003C6288 *)&hero).unk_170 = 0;
    (*(V_003C6288 *)&hero).unk_174 = 0;
    (*(V_003C6288 *)&hero).unk_180 = 0;
    hero_teleport(&seat, &angles, 0x74, 1);
}
/* localdecomp:end func_L01_003C6288 */

/* localdecomp:start func_L01_003C6318 */

/* Writes the flat unit vector pointing out of the transport's back (the opposite of its forward
   row). */
void transport_back_direction(struct Moby *moby, f32 *direction) {
    vec_neg(direction, moby->matrix);
    direction[2] = 0.0f;
    vec_set_length(direction, direction, 1.0f);
}
/* localdecomp:end func_L01_003C6318 */

/* localdecomp:start func_L01_003C6350 */

/* Writes the angles facing the opposite way to the transport. */
void transport_back_angles(struct Moby *moby, struct NitroAcidArcRecord *angles) {
    qzero(angles);
    angles->unk_00.z = angle_add(moby->rotation.z, DEG_TO_RAD(180.0f));
}
/* localdecomp:end func_L01_003C6350 */

/* localdecomp:start func_L01_003C6390 */
#include "vu0.h"
extern u8 D_L01_001DEDE0[8];
__asm__(".extern D_L01_001DEDE0, 8");
/* Writes the world position of the point at offset D_L01_001DEDE0 in the transport's frame. */
void transport_offset_point_get(struct Moby *moby, void *point) {
    extern void vec_rotate_by_matrix(void *, void *, void *);
    vec_rotate_by_matrix(point, D_L01_001DEDE0, moby->matrix);
    vec_add_ba(point,point,&moby->position);
}
/* localdecomp:end func_L01_003C6390 */

/* localdecomp:start func_L01_003C63E0 */
#include "vu0.h"
extern u8 transport_exit_offset_back[8];
extern u8 transport_exit_offset_front[8];
extern f32 D_L01_001DEE20;
extern u8 hero_intended_velocity[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ u8 pad_40[0x30];
    /* 0x70 */ vu0_q unk_70;
} CollisionMaterialIsHazardBox;

__asm__(".extern D_L01_001E0100, 4");
__asm__(".extern D_L01_001DEE10, 8");
__asm__(".extern D_L01_001DEDF0, 8");
__asm__(".extern D_L01_001DEE20, 4");
/* Shows the transport at its current stop and teleports the hero to it: to a set cuboid in the
   alternate chunk, otherwise to an offset beside the moby chosen by the flag. */
void transport_teleport_hero_beside(struct Moby *moby,s32 face_back) {
    extern void transport_show_at_stop(struct Moby *, struct TransportShowVars *);
    extern void vec_rotate_by_matrix(void *,void *,void *);
    extern f32 angle_add(f32,f32);
    extern void zero_qwords(void *,s32);
    extern void hero_teleport(void *,void *,s32,s32);
    vu0_v4 position,angles;
    struct AgentOnGravitySurfaceVars *vars=(struct AgentOnGravitySurfaceVars *)moby->pvar;
    transport_show_at_stop(moby,vars);
    if(level_chunk_current[0]==vars->unk_E0 && vars->cuboid_index!=-1) {
        CollisionMaterialIsHazardBox *box=level_cuboids_l01+(vars->cuboid_index<<7);
        *(vu0_q *)&position=box->unk_30;
        *(vu0_q *)&angles=box->unk_70;
    } else {
        if(face_back)vec_rotate_by_matrix(&position,transport_exit_offset_back,moby->matrix);
        else vec_rotate_by_matrix(&position,transport_exit_offset_front,moby->matrix);
        vec_add_ab(&position,&position,&moby->position);
        qzero(&angles);
        if(face_back)angles.z=angle_add(moby->rotation.z,D_L01_001DEE20);
        else angles.z=moby->rotation.z;
    }
    zero_qwords(hero_intended_velocity,0xA0);
    hero_teleport(&position,&angles,0x74,1);
}
/* localdecomp:end func_L01_003C63E0 */
