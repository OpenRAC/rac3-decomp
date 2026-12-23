#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d6740.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/collision/collision_material_is_hazard.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x68];
    u8 *w68;
} Moby_003BD218;
typedef int s128_3C1AB8 __attribute__((mode(TI)));
typedef union { s128_3C1AB8 q; f32 f[4]; } AgentProbeVector;
typedef struct {
    u8 pad[0x38];
    f32 f38;
    u8 pad3C[0x180 - 0x3C];
    s128_3C1AB8 v180;
    s128_3C1AB8 v190;
    s128_3C1AB8 v1A0;
    u8 pad1B0[0x1D0 - 0x1B0];
    s32 w1D0;
} AgentGoalVars;
typedef struct {
    u8 pad[0x10];
    s128_3C1AB8 pos;
    u8 pad20[0x68 - 0x20];
    AgentGoalVars *p68;
} AgentGoalMoby;
typedef int s128_3C1EE0 __attribute__((mode(TI)));
typedef struct { u8 pad[0x20]; u8 b20; } M_3C1EE0;
typedef struct {
    u8 pad0;
    u8 unk1;
    u8 pad2[106];
    f32 unk6C;
    u8 pad70[128];
} VendorPricedRow;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[88];
    s32 a[6];
    s32 b[4];
    s32 c[4];
    u8 pad1[224];
    u8 d[16];
} TransportParticleVars;
typedef int u128_3C3E90 __attribute__((mode(TI)));
typedef struct { u8 pad[0x25C4]; s32 w25C4; u8 pad25C8[0x283C - 0x25C8]; f32 f283C; } HeroStateView;
typedef struct { u8 pad[0x98]; s32 w98; } TransportBarrierMoby;
typedef struct { u8 pad[0x54]; TransportBarrierMoby *p54; u8 pad58[0x100 - 0x58]; u8 b100; } TransportWalkVars;
typedef struct { u8 pad[0x20]; u8 b20; } TransportWalkMoby;
typedef struct {
    u8 pad0[1724];
    s32 idx;
    s32 arr[1];
} TransportStopChunkList;
typedef struct {
    u8 p0[0x24];
    s32 id;
    u8 p28[0x698];
    s32 a1728[36];
    s32 a1872[4];
} TransportFlightChunks;
typedef struct { u8 p0[0x34]; u16 h52; u8 p36[0xCA]; } TransportGroupMoby;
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
    s32 f98;
    u8 pad9C[256 - 156];
};
typedef struct {
    u8 pad0[258];
    u8 active;
    u8 pad103[264 - 259];
    s32 group;
} TransportSquadOwnerVars;

LINKER_REMNANT("asm/levels", func_L01_003BE598);

/* localdecomp:start func_L01_003BE5A0 */
#include "vu0.h"
extern f32 loose_object_gravity_scale;
extern f32 loose_object_fade_frames;
__asm__(".extern D_L01_001DEB80, 4");
__asm__(".extern D_L01_001DEB84, 4");
extern s32 hero_moby[];
typedef struct { u128_t position, normal; } CollHitPointNormal;
extern CollHitPointNormal coll_resolved_position;
extern vu0_v4 coll_hit_point_l01;
/* Update of a loose object thrown into the world. State 0 flies it under gravity, spinning and
   bouncing, until it is slow enough to rest (state 1) or its timer runs out or it leaves the
   level; state 1 keeps it on the ground or moving platform below; state 2 also fades it out and
   then removes it. */
void loose_object_update(u8 *moby) {
    extern f32 angle_add(f32, f32);
    extern void offset_down_gravity(void *, void *, void *, f32);
    extern s32 coll_sphere_push(void *, s32, s32, f32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, AgentGoalMoby *, s32);
    extern f32 vec_length(void *);
    extern s32 timer_tick(void *);
    extern s32 moby_state_entered(u8 *);
    extern void moby_carry_pose(u8 *, AgentGoalMoby *, void *, void *, void *, void *);
    extern void moby_set_state(u8 *, s32, s32);
    extern s32 lerp_int(s32, s32, f32);
    extern void moby_remove(u8 *);
    AgentProbeVector probe_top, probe_bottom;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 *velocity;
    u8 *position;
    u8 *ground_pos;
    u8 *normal;
    f32 fade;
    s32 one = 1;
    u8 *hit;
    AgentGoalMoby *platform;
    switch (moby[0x20]) {
    case 0:
        position = moby + 0x10;
        probe_top.q = *(u128_t *)position;
        velocity = (f32 *)(vars + 0x20);
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(vars + 8));
        vec_add_ab(position, position, velocity);
        offset_down_gravity(position, velocity, velocity, loose_object_gravity_scale * 0.00040000002f);
        if (coll_sphere_push(position, 4, hero_moby[0], 0.07f)) {
            *(u128_t *)position = coll_resolved_position.position;
            normal = (u8 *)&coll_resolved_position.normal;
            if (vec3_dot(velocity, normal) < 0.0f) {
                vec_reflect(velocity, velocity, normal);
                vec_scale(velocity, velocity, 0.15f);
            }
            goto speed_check;
        } else if (coll_line(&probe_top, position, 2, 0, 0)) {
            *(u128_t *)position = *(u128_t *)&coll_hit_point_l01;
            vec_reflect(velocity, velocity, (u8 *)&coll_hit_point_l01 + 0x20);
            vec_scale(velocity, velocity, 0.15f);
speed_check:
            if (vec_length(velocity) < 0.014f) {
                moby[0x20] = one;
                break;
            }
        }
        if (timer_tick(vars) || *(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
            *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
            *(f32 *)(moby + 0x18) < 2.0f) goto destroy;
        if (!(*(f32 *)(moby + 0x18) > 1021.0f)) break;
        goto destroy;
    case 1:
        if (moby_state_entered(moby)) {
            probe_top.q = *(u128_t *)(moby + 0x10);
            probe_top.f[2] += 1.0f;
            probe_bottom.q = probe_top.q;
            probe_bottom.f[2] = 0.0f;
            if (coll_line(&probe_top, &probe_bottom, 0, (AgentGoalMoby *)moby, 0)) *(f32 *)(moby + 0x18) = coll_hit_point_l01.z + 0.057f;
        } else {
            ground_pos = moby + 0x10;
            probe_top.q = *(u128_t *)ground_pos;
            probe_top.f[2] += 1.0f;
            probe_bottom.q = probe_top.q;
            probe_bottom.f[2] = 0.0f;
            if (coll_line(&probe_top, &probe_bottom, 0, (AgentGoalMoby *)moby, 0)) {
                /* The collision record starts 0x20 bytes before its position vector. */
                hit = (u8 *)&coll_hit_point_l01 - 0x20;
                platform = *(AgentGoalMoby **)(hit + 0x18);
                if (platform != 0) moby_carry_pose(moby, platform, ground_pos, moby + 0xF0, ground_pos, moby + 0xF0);
                else *(f32 *)(moby + 0x18) = *(f32 *)(hit + 0x28) + 0.057f;
            }
        }
        if (moby[0x95] == 1) moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) *(u16 *)(moby + 0x34) |= 0x2800;
        ground_pos = moby + 0x10;
        probe_top.q = *(u128_t *)ground_pos;
        probe_top.f[2] += 1.0f;
        probe_bottom.q = probe_top.q;
        probe_bottom.f[2] = 0.0f;
        if (coll_line(&probe_top, &probe_bottom, 0, (AgentGoalMoby *)moby, 0)) {
            hit = (u8 *)&coll_hit_point_l01 - 0x20;
            platform = *(AgentGoalMoby **)(hit + 0x18);
            if (platform != 0) moby_carry_pose(moby, platform, ground_pos, moby + 0xF0, ground_pos, moby + 0xF0);
            else *(f32 *)(moby + 0x18) = *(f32 *)(hit + 0x28) + 0.057f;
        }
        fade = (f32)*(u16 *)(moby + 0x96) / loose_object_fade_frames;
        fade = 1.0f < fade ? 1.0f : fade;
        moby[0x23] = lerp_int(128, 0, fade);
        if (moby[0x23] < 2) {
destroy:
            moby_remove(moby);
            return;
        }
        break;
    }
    (*(u16 *)(moby + 0x96))++;
}
/* localdecomp:end func_L01_003BE5A0 */

LINKER_REMNANT("asm/levels", func_L01_003BEA58);

/* localdecomp:start func_L01_003BEA60 */

extern s32 gravity_cylinder_mode;
extern s16 hero_on_gravity_boots[];

/* Returns 1 when the moby's pvar word at +0x108 is 2, or `gravity_cylinder_mode` (cylinder gravity) or
   the hero halfword at +0x368 is set; agents then turn with the local up (probably a gravity
   surface). */
s32 agent_on_gravity_surface(Moby_003BD218 *moby) {
    u8 *vars = moby->w68;
    if ((vars != 0 && *(s32 *)(vars + 264) == 2) || gravity_cylinder_mode != 0 || hero_on_gravity_boots[0] != 0) return 1;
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
typedef union { vu0_q q; f32 f[4]; } AgentQuad;
typedef struct { u8 pad0[0x10]; s32 w10; } AgentClassCollision;
struct AgentVars;
typedef struct AgentMoby {
    u8 pad0[0x10];
    AgentQuad pos;
    u8 state;
    u8 pad21[2];
    u8 b23;
    AgentClassCollision *p24;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0xA];
    u8 pad40[2];
    u8 anim;
    u8 b43;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    struct AgentVars *vars;
    u8 pad6C[0xC];
    u32 w78;
    u8 pad7C[0x1C];
    s32 w98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0xC];
    s32 wB8;
    u8 padBC[4];
    vu0_q qC0;
    vu0_q qD0;
    vu0_q qE0;
    AgentQuad rot;
} AgentMoby;
typedef struct AgentVars {
    u8 pad0[0x30];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    u8 pad44[0x18];
    s32 f5C;
    f32 f60;
    f32 f64;
    s32 f68;
    u8 pad6C[0xB4];
    vu0_q q120;
    u8 pad130[4];
    u8 f134[8];
    s32 on_slot;
    AgentMoby *target;
    s32 life_frames;
    u8 pad148[4];
    f32 f14C;
    s32 f150;
    u8 pad154[8];
    s16 h15C;
    u8 pad15E[2];
    AgentQuad wander_point;
    AgentQuad v170;
    AgentQuad destination;
    AgentQuad goal;
    AgentQuad v1A0;
    u8 pad1B0[0x10];
    s32 f1C0;
    u8 pad1C4[4];
    f32 f1C8;
    f32 drop_z;
    AgentMoby *follow;
    f32 f1D4;
    u8 pad1D8[0x128];
    AgentMoby *shot_target;
    u8 f304[4];
    s32 f308;
    u8 pad30C[4];
    f32 f310;
    f32 f314;
    u8 pad318[8];
    AgentQuad v320;
    u8 f330[0xC];
    s32 f33C;
    s32 f340;
    s32 f344;
} AgentVars;
typedef struct {
    u8 pad0[0x80];
    AgentQuad pos;
    u8 pad90[0x368 - 0x90];
    s16 h368;
    u8 pad36A[0x25C0 - 0x36A];
    AgentMoby *moby;
} HeroAgentView;
extern HeroAgentView hero_003BEAE0;
extern s32 agent_slots[2];
extern u8 item_weapon_rows[];
extern VendorPricedRow weapon_table_l01[];
extern vu0_q hero_side_points[] __attribute__((section(".sdata")));
extern vu0_v4 camera_position[];
extern u8 *D_L01_002210B4[];
extern s32 agent_shared_ammo;
extern s32 frame_counter;

extern s32 agent_tick(void *);
extern s32 level_custom_gravity_get_003BEAE0(void);
extern void agent_remove(u8 *);
extern void agent_end(u8 *);
extern void agent_path_find(AgentGoalMoby *, f32);
extern void agent_take_goal_if_clear(AgentGoalMoby *);
extern s32 agent_drop_check_003BEAE0(u8 *);
extern void agent_jets_emit(M_3C1EE0 *);
extern u8 *agent_comet_spawn(void *, s32, void *, void *, s32, s32);
extern s32 coll_line(void *, void *, s32, AgentGoalMoby *, s32);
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
extern u8 *moby_damage_record(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void raycast_to_gravity_center_front(void *, void *, s32, f32, void *);
extern void vec_spring(void *, void *, void *, f32, f32, f32);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void matrix_to_angles(void *, void *);
extern void vec_jitter(s128_3C1EE0 *, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 moby_state_entered(u8 *);
extern void walker_step(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_gravity_move_to(void *, void *);
extern s32 walker_frame_move_to(void *, void *);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void gravity_up(u8 *, u8 *);
extern void vec_copy_unless_flag(void *, void *);
extern void target_mark_draw(void *, void *, s32);
extern s32 hero_ground_carry_check(void);
extern s32 func_0013D3E0(void);

/* Update of an Agents of Doom agent, after its targeting tick. While walking it idles, wanders,
   follows the hero, chases its target and jumps between heights; while on one of the hero's
   slots (from V4) it appears, flies to the slot, hovers there and jumps down. It also counts
   down the agent's lifetime and removes it when it is too far from the hero or on a hazard. */
void agent_update(AgentMoby *moby) {
    AgentVars *vars = moby->vars;
    AgentQuad point;
    AgentQuad offset;
    AgentQuad point2;

    if (agent_tick(moby)) {
        agent_remove((u8 *)moby);
        return;
    }
    if (vars->on_slot == 0) {
        switch (moby->state) {
        case 13:
            if (timer_tick(&vars->f340) || vars->target == 0) {
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state((u8 *)moby, 12, -1);
            } else {
                walker_set_params(moby, 0.00173333345f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                target_mark_draw(&point, vars->target, 0);
                walker_frame_move_to(moby, &point);
            }
            break;
        case 17: {
            s32 hit;
            agent_jets_emit((M_3C1EE0 *)moby);
            hit = 0;
            moby->speed = 1.0f;
            if (moby->anim == 5) {
                if (anim_frame_reached(moby, 59.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->b43 != hit) moby_anim_blend(moby, 1, 0, 3);
                    } else {
                        if (moby->b43 != 4) moby_anim_blend(moby, 4, 0, 3);
                    }
                }
            }
            if (moby->anim == 4) {
                if (anim_frame_reached(moby, 30.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->b43 != hit) moby_anim_blend(moby, 1, 0, 3);
                    } else {
                        if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 3);
                    }
                }
            }
            if (moby->anim == 1) {
                if (anim_frame_reached(moby, 35.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 3);
                    } else {
                        if (moby->b43 != 4) moby_anim_blend(moby, 4, 0, 3);
                    }
                }
            }
            if (hit) {
                if (1.5f < vec_distance(&moby->pos, &hero_003BEAE0.pos)) {
                    if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                    moby_set_state((u8 *)moby, 12, -1);
                    moby->speed = 3.0f;
                }
            }
            break;
        }
        case 12:
            moby->flags |= 0x100;
            vars->f34 = 0.25f;
            vars->f68 |= 4;
            vars->f64 = 0.5f;
            vars->f30 = 0.25f;
            vars->f60 = 2.09439516f;
            vars->f38 = 0.75f;
            vars->f3C = 1.0f;
            vars->f5C = 0;
            vars->f40 = 6.28318548f;
            walker_set_params(moby, 0.00173333345f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            walker_frame_move_to(moby, &hero_003BEAE0.pos);
            if (vec_distance(&moby->pos, &hero_003BEAE0.pos) < 1.75f) {
                if (vars->target == 0) {
                    if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 8);
                    moby_set_state((u8 *)moby, 17, -1);
                    moby->speed = 0.5f;
                }
            }
            break;
        case 15:
            if (timer_tick(&vars->f340) || vars->target == 0) {
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state((u8 *)moby, 14, -1);
            } else {
                walker_set_params(moby, 0.00520000048f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                target_mark_draw(&point, vars->target, 0);
                walker_gravity_move_to(moby, &point);
                raycast_to_gravity_center_front(&moby->pos, &moby->pos, 0, 0.5f, 0);
            }
            break;
        case 14: {
            vu0_q *pp;
            moby->flags |= 0x100;
            pp = &moby->pos.q;
            vars->f68 |= 1;
            walker_set_params(moby, 0.00520000048f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            walker_gravity_move_to(moby, &hero_003BEAE0.pos);
            raycast_to_gravity_center_front(pp, pp, 0, 0.5f, 0);
            if (vec_distance(pp, &hero_003BEAE0.pos) < 1.0f) {
                if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 8);
                moby_set_state((u8 *)moby, 0, -1);
                moby->speed = 0.5f;
            }
            break;
        }
        case 3: {
            s32 mode;
            f32 ang;
            f32 *yp;
            AgentQuad *vp;
            if (hero_003BEAE0.h368 != 0) {
                moby_set_state((u8 *)moby, 12, -1);
                break;
            }
            if (level_custom_gravity_get_003BEAE0()) {
                moby_set_state((u8 *)moby, 14, -1);
                break;
            }
            if (moby_state_entered((u8 *)moby)) {
                AgentMoby *p = hero_003BEAE0.moby;
                vars->follow = p;
                vars->goal.q = p->pos.q;
                vars->destination.q = p->pos.q;
                vars->v1A0.q = p->pos.q;
                agent_path_find((AgentGoalMoby *)moby, 12.0f);
                vars->v170.q = moby->pos.q;
                walker_set_params(moby, 0.00520000048f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            }
            mode = agent_drop_check_003BEAE0((u8 *)moby);
            if (mode == 0) {
                agent_take_goal_if_clear((AgentGoalMoby *)moby);
                point.q = hero_003BEAE0.pos.q;
                if (vec_distance_xy(&vars->v1A0, &point) > 1.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    agent_path_find((AgentGoalMoby *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                vp = &vars->destination;
                if (vec_distance_xy(&moby->pos, vp) < 0.75f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    agent_path_find((AgentGoalMoby *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                if (vec_distance_xy(&moby->pos, &vars->v170) > 4.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    agent_path_find((AgentGoalMoby *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                vars->goal.q = vars->follow->pos.q;
                yp = &moby->rot.f[2];
                walker_step(moby, vp, moby->rot.f[2]);
                ang = fast_atan2(vars->destination.f[0] - moby->pos.f[0], vars->destination.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->f134, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (vec_distance_xy(&moby->pos, &hero_003BEAE0.pos) < rand_range(1.0f, 4.0f)) {
                if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 8);
                moby_set_state((u8 *)moby, 0, -1);
                moby->speed = 0.5f;
            }
            if (mode == 1) {
                if (vars->drop_z <= moby->pos.f[2] || fabs_asm(moby->pos.f[2] - vars->drop_z) < 0.5f) {
                    moby_set_state((u8 *)moby, 9, -1);
                } else {
                    moby_set_state((u8 *)moby, 10, -1);
                }
                if (moby->b43 != 8) moby_anim_blend(moby, 8, 0, 7);
            } else if (mode == 2) {
                u8 x;
                if (vars->h15C != -1) agent_slots[vars->h15C] = 0;
                x = weapon_table_l01[item_weapon_rows[87]].unk1;
                if (x != 0) if (x < 4) {
                    u8 *e = agent_comet_spawn(moby, vars->f308, &moby->pos, (u8 *)hero_003BEAE0.moby + 0xC0, 1, 0);
                    if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                }
                agent_end((u8 *)moby);
            }
            break;
        }
        case 9: {
            f32 d;
            u8 *s;
            vu0_q *pp;
            agent_jets_emit((M_3C1EE0 *)moby);
            pp = &moby->pos.q;
            point.q = moby->pos.q;
            if (moby_state_entered((u8 *)moby)) {
                vars->f1C8 = 0;
                vars->f1D4 = moby->pos.f[2];
                vars->wander_point.f[2] = vars->drop_z;
                vars->f150 = 0;
            }
            if (vars->target) {
                s = moby_damage_record(vars->target);
                if (vec_distance_xy(pp, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                    vars->target->state != 0xFD && s && *(f32 *)s > 0.0f && !(vars->target->flags & 2) &&
                    vars->target->oclass != 0x1AE6) {
                    u8 x;
                    if (vars->h15C != -1) agent_slots[vars->h15C] = 0;
                    x = weapon_table_l01[item_weapon_rows[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = agent_comet_spawn(moby, vars->f308, pp, (u8 *)hero_003BEAE0.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                    }
                    agent_end((u8 *)moby);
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
            if (moby->b43 == 6) {
                if (fabs_asm(vars->drop_z - moby->pos.f[2]) <= 1.35000002f) {
                    if (moby->anim == 6) moby_anim_blend(moby, 7, 0, 0);
                    else moby_anim_blend(moby, 7, 0, 7);
                } else if (moby->anim != 6) {
                    approach_eased(&point.f[2], &vars->f1C8, vars->drop_z, 0.00200000009f, 0.00400000019f, 0.0800000057f);
                } else {
                    approach_eased(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
            }
            if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= moby_anim_frame_number(moby) && moby->anim == moby->b43) {
                    approach_eased(&point.f[2], &vars->f1C8, vars->f1D4 + 1.35000002f, 0.0280000009f, 0.00800000038f, 0.600000024f);
                }
                if (moby->b60 & 2) {
                    vars->f1C8 = 0;
                    if (moby->b43 != 6) moby_anim_blend(moby, 6, 0, 12);
                }
            }
            if (moby->anim == 7) {
                if (moby_anim_frame_number(moby) <= 28.0f) {
                    approach_eased(&point.f[2], &vars->f1C8, vars->drop_z, 0.0120000001f, 0.0400000028f, 0.150000006f);
                }
                if (moby->b60 & 2) {
                    if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                    moby_set_state((u8 *)moby, 3, -1);
                }
            }
            if (moby->b43 == 7 && moby->anim != moby->b43 && moby->anim != 6) {
                approach_eased(&point.f[2], &vars->f1C8, vars->drop_z, 0.00200000009f, 0.0120000001f, 0.0800000057f);
            }
            vec_sub_ab(&offset, &point, &moby->pos);
            walker_move_by(moby, &offset);
            break;
        }
        case 10: {
            f32 d;
            u8 *s;
            vu0_q *pp;
            agent_jets_emit((M_3C1EE0 *)moby);
            pp = &moby->pos.q;
            point.q = moby->pos.q;
            if (moby_state_entered((u8 *)moby)) {
                vars->f1C8 = 0;
                vars->f1D4 = moby->pos.f[2];
                vars->wander_point.f[2] = vars->drop_z;
                vars->f150 = 0;
            }
            if (vars->target) {
                s = moby_damage_record(vars->target);
                if (vec_distance_xy(pp, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                    vars->target->state != 0xFD && s && *(f32 *)s > 0.0f && !(vars->target->flags & 2) &&
                    vars->target->oclass != 0x1AE6) {
                    u8 x;
                    if (vars->h15C != -1) agent_slots[vars->h15C] = 0;
                    x = weapon_table_l01[item_weapon_rows[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = agent_comet_spawn(moby, vars->f308, pp, (u8 *)hero_003BEAE0.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                    }
                    agent_end((u8 *)moby);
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
            if (moby->b43 == 6) {
                if (fabs_asm(vars->drop_z - moby->pos.f[2]) <= 1.0f && vars->f1C8 <= 0.0f) {
                    if (moby->anim == 6) moby_anim_blend(moby, 7, 0, 0);
                    else moby_anim_blend(moby, 7, 0, 7);
                } else {
                    u8 a = moby->anim;
                    if (a != 6) approach_eased(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                    if (a == 6) approach_eased(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
            }
            if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= moby_anim_frame_number(moby) && moby->anim == moby->b43) {
                    approach_eased(&point.f[2], &vars->f1C8, vars->drop_z + 4.0f, 0.0280000009f, 0.00800000038f, 1.20000005f);
                }
                if (moby->b60 & 2) {
                    if (moby->b43 != 6) moby_anim_blend(moby, 6, 0, 12);
                }
            }
            if (moby->anim == 7) {
                if (moby_anim_frame_number(moby) <= 28.0f) {
                    approach_eased(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
                if (moby->b60 & 2) {
                    if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                    moby_set_state((u8 *)moby, 3, -1);
                }
            }
            if (moby->b43 == 7 && moby->anim != moby->b43 && moby->anim != 6) {
                approach_eased(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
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
            if (agent_on_gravity_surface((Moby_003BD218 *)moby)) {
                AgentQuad mtx[4];
                AgentQuad *rot;
                point.q = moby->qE0;
                rot = &moby->rot;
                vec_set_length(&point, &point, -1.0f);
                vec_sub_ba(&offset, camera_position, &moby->pos);
                vec_set_length(&offset, &offset, 1.0f);
                vec3_cross(&offset, &offset, &point);
                vec3_cross(&point2, &offset, &point);
                moby->qC0 = point2.q;
                moby->qD0 = offset.q;
                moby->qE0 = point.q;
                moby->rot.q = moby->pos.q;
                mat4_from_mat3(mtx, &moby->qC0);
                matrix_to_angles(mtx, rot);
            }
            agent_jets_emit((M_3C1EE0 *)moby);
            if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                yp = &moby->rot.f[2];
                ang = fast_atan2(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            hit = 0;
            if (moby->anim == 5) {
                if (anim_frame_reached(moby, 59.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->b43 != hit) moby_anim_blend(moby, 1, 0, 3);
                    } else {
                        if (moby->b43 != 4) moby_anim_blend(moby, 4, 0, 3);
                    }
                }
            }
            if (moby->anim == 4) {
                if (anim_frame_reached(moby, 30.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->b43 != hit) moby_anim_blend(moby, 1, 0, 3);
                    } else {
                        if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 3);
                    }
                }
            }
            if (moby->anim == 1) {
                if (anim_frame_reached(moby, 35.0f)) {
                    hit = 1;
                    if (rand_below(2)) {
                        if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 3);
                    } else {
                        if (moby->b43 != 4) moby_anim_blend(moby, 4, 0, 3);
                    }
                }
            }
            if (hit) {
                if (!rand_below(3) &&
                    (vars->shot_target == 0 || vars->shot_target->state == 0xFE || vars->shot_target->state == 0xFD) &&
                    !agent_on_gravity_surface((Moby_003BD218 *)moby) && !level_custom_gravity_get_003BEAE0()) {
                    if (moby->b43 != 2) moby_anim_blend(moby, 2, 0, 14);
                    moby_set_state((u8 *)moby, 1, -1);
                }
                if (4.0f < vec_distance_xy(&moby->pos, &hero_003BEAE0.pos) &&
                    !agent_on_gravity_surface((Moby_003BD218 *)moby) && !level_custom_gravity_get_003BEAE0()) {
                    if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                    moby_set_state((u8 *)moby, 3, -1);
                    break;
                }
                if (agent_on_gravity_surface((Moby_003BD218 *)moby) || level_custom_gravity_get_003BEAE0()) {
                    if (2.0f < vec_distance_xy(&moby->pos, &hero_003BEAE0.pos)) {
                        if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                        moby_set_state((u8 *)moby, 3, -1);
                    }
                }
            }
            break;
        }
        case 1: {
            f32 ang;
            f32 *yp;
            if (moby_state_entered((u8 *)moby)) {
                f32 a;
                f32 b;
                vars->f64 = 0.400000006f;
                walker_set_params(moby, 0.000400000019f, 0.00500000035f, 0.00251327432f, 0.0209439527f);
                a = rand_angle();
                b = rand_range(2.0f, 6.0f);
                qzero(&vars->wander_point);
                vars->wander_point.f[0] = fast_cos(a) * b;
                vars->wander_point.f[1] = fast_sin(a) * b;
                vec_add_ba(&vars->wander_point, &vars->wander_point, &hero_003BEAE0.pos);
                vars->f68 |= 3;
            }
            walker_step(moby, &vars->wander_point, moby->rot.f[2]);
            yp = &moby->rot.f[2];
            ang = fast_atan2(vars->wander_point.f[0] - moby->pos.f[0], vars->wander_point.f[1] - moby->pos.f[1]);
            angle_approach(yp, ang, vars->f134, 0.00181514258f, 0.00181514258f, 0.0209439527f, 0);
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
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state((u8 *)moby, 3, -1);
            }
            break;
        }
        case 5: {
            s32 mode;
            f32 ang;
            f32 *yp;
            AgentQuad *vp;
            vu0_q *pp;
            u8 *s;
            if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                yp = &moby->rot.f[2];
                ang = fast_atan2(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (moby_state_entered((u8 *)moby) && vars->target) {
                AgentMoby *p;
                walker_set_params(moby, 0.00520000048f, vars->f314 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                p = vars->target;
                vars->follow = p;
                vars->goal.q = p->pos.q;
                vars->destination.q = p->pos.q;
                vars->v1A0.q = p->pos.q;
                agent_path_find((AgentGoalMoby *)moby, 12.0f);
                vars->v170.q = moby->pos.q;
                moby->w78 = 0x80202080;
            }
            mode = agent_drop_check_003BEAE0((u8 *)moby);
            if (mode == 0) {
                agent_take_goal_if_clear((AgentGoalMoby *)moby);
                point.q = vars->follow->pos.q;
                if (vec_distance_xy(&vars->v1A0, &point) > 1.0f ||
                    (vars->target && frame_counter % 5 == 0 && vars->target->oclass == 0x1AB8)) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    agent_path_find((AgentGoalMoby *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                pp = &moby->pos.q;
                vp = &vars->destination;
                if (vec_distance_xy(pp, vp) < 0.75f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    agent_path_find((AgentGoalMoby *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                if (vec_distance_xy(pp, &vars->v170) > 4.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    agent_path_find((AgentGoalMoby *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                yp = &moby->rot.f[2];
                walker_step(moby, vp, moby->rot.f[2]);
                ang = fast_atan2(vars->destination.f[0] - moby->pos.f[0], vars->destination.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->f134, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            vars->goal.q = vars->follow->pos.q;
            if (mode == 1) {
                if (vars->drop_z <= moby->pos.f[2] || fabs_asm(moby->pos.f[2] - vars->drop_z) < 0.5f) {
                    moby_set_state((u8 *)moby, 9, -1);
                } else {
                    moby_set_state((u8 *)moby, 10, -1);
                }
                if (moby->b43 != 8) moby_anim_blend(moby, 8, 0, 7);
            } else if (mode == 2) {
                if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 8);
                moby_set_state((u8 *)moby, 0, -1);
                moby->speed = 0.5f;
                yp = &moby->rot.f[2];
                ang = fast_atan2(vars->goal.f[0] - moby->pos.f[0], vars->goal.f[1] - moby->pos.f[1]);
                angle_approach(yp, ang, vars->f134, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (vars->target) {
                s = moby_damage_record(vars->target);
                if (vars->target == 0 || vars->target->state == 0xFE || vars->target->state == 0xFD || (s && *(f32 *)s <= 0.0f)) {
                    moby_set_state((u8 *)moby, 3, -1);
                    if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                }
                walker_step(moby, &vars->goal, moby->rot.f[2]);
                if (timer_tick(&vars->f344) ||
                    (vec_distance_xy(&moby->pos, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                     vars->target->state != 0xFD && !(vars->target->flags & 2) && vars->target->oclass != 0x1AE6)) {
                    u8 x;
                    if (vars->h15C != -1) agent_slots[vars->h15C] = 0;
                    x = weapon_table_l01[item_weapon_rows[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = agent_comet_spawn(moby, vars->f308, &moby->pos, (u8 *)hero_003BEAE0.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                    }
                    agent_end((u8 *)moby);
                }
            } else {
                moby_set_state((u8 *)moby, 3, -1);
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
            }
            break;
        }
        case 11:
            agent_jets_emit((M_3C1EE0 *)moby);
            if (fabs_asm(vars->v320.f[2] - moby->pos.f[2]) > 0.200000003f) {
                vec_spring(&moby->pos, &vars->v320, vars->f330, 0.000800000038f, 0.000800000038f, 0.0800000057f);
                vars->f68 |= 4;
            } else {
                moby_set_state((u8 *)moby, 5, -1);
                vars->f344 = 350;
                moby_anim_blend(moby, 3, 0, 0);
                vars->f68 |= 1;
            }
            break;
        }
    } else if (vars->on_slot == 1) {
        switch (moby->state) {
        case 16:
            if (timer_tick(&vars->f33C) == 0) {
                u32 c;
                s32 r;
                s32 n;
                u8 *e;
                point.q = moby->pos.q;
                offset.q = 0;
                vec_jitter(&point.q, 0.300000012f);
                c = func_0013D3E0() & 0x2F;
                c |= ((func_0013D3E0() + 0x10) & 0x3F) << 8;
                c |= 0x7F0000;
                c |= 0xFF000000;
                r = func_0013D3E0() % 2;
                n = rand_int(20, 40);
                e = particle_spawn_sparkle(&point, n, rand_range(0.349999994f, 0.600000024f), 0.00100000005f, c, 2, r, &offset, -0.00180000009f, 0);
                if (e) {
                    e[3] = 0x48;
                    e[2] = D_L01_002210B4[0x61][rand_below(4)];
                }
                moby->flags |= 0x200;
                moby->b23 += 4;
                moby->rot.f[2] = angle_add(moby->rot.f[2], rand_range(100.0f, 1440.0f) * 0.0174532924f * 0.0200000014f);
            } else {
                moby->b23 = 0x80;
                moby->flags &= ~0x200;
                moby_set_state((u8 *)moby, 7, -1);
            }
            break;
        case 6: {
            f32 ang;
            f32 *yp;
            moby->w98 = 0;
            yp = &moby->rot.f[2];
            vec_spring(&moby->pos, &hero_side_points[vars->h15C], &vars->f14C, rand_range(2.0f, 3.0f) * 0.000400000019f,
                              rand_range(1.0f, 2.0f) * 0.000400000019f, rand_range(3.5f, 5.0f) * 0.0200000014f);
            ang = fast_atan2(hero_003BEAE0.pos.f[0] - moby->pos.f[0], hero_003BEAE0.pos.f[1] - moby->pos.f[1]);
            angle_approach(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            if (vec_distance_xy(&moby->pos, &hero_side_points[vars->h15C]) < 0.100000001f || agent_shared_ammo <= 0) {
                moby_set_state((u8 *)moby, 7, -1);
            }
            break;
        }
        case 7: {
            f32 d;
            f32 ang;
            f32 *yp;
            moby->w98 = 0;
            if (level_custom_gravity_get_003BEAE0() || agent_on_gravity_surface((Moby_003BD218 *)moby)) {
                moby->flags |= 0x100;
                moby->qC0 = hero_003BEAE0.moby->qC0;
                moby->qD0 = hero_003BEAE0.moby->qD0;
                moby->qE0 = hero_003BEAE0.moby->qE0;
            }
            d = vec_distance_squared(&moby->pos, &hero_003BEAE0.pos);
            if (100.0f < d) {
                vec_spring(&moby->pos, &hero_side_points[vars->h15C], &vars->f14C, 0.00160000008f, 0.00160000008f, 0.200000018f);
            } else if (40.0f < d && d < 100.0f) {
                f32 saved;
                point.q = moby->pos.q;
                saved = vars->f14C;
                vec_spring(&point, &hero_side_points[vars->h15C], &vars->f14C, 0.00160000008f, 0.00160000008f, 0.200000018f);
                vec_sub_ba(&offset, &point, &moby->pos);
                vec_set_length(&offset, &offset, 0.200000003f);
                vec_add_ab(&point2, &offset, &moby->pos);
                if (coll_line(&moby->pos, &point2, 0, (AgentGoalMoby *)moby, 0)) {
                    vars->f14C = saved;
                } else {
                    moby->pos.q = point.q;
                }
            } else {
                f32 saved;
                point.q = moby->pos.q;
                saved = vars->f14C;
                vec_spring(&point, &hero_side_points[vars->h15C], &vars->f14C, rand_range(0.5f, 1.0f) * 0.000400000019f,
                                  rand_range(0.5f, 1.0f) * 0.000400000019f, rand_range(3.0f, 6.0f) * 0.0200000014f);
                vec_sub_ba(&offset, &point, &moby->pos);
                vec_set_length(&offset, &offset, 0.200000003f);
                vec_add_ab(&point2, &offset, &moby->pos);
                if (coll_line(&moby->pos, &point2, 0, (AgentGoalMoby *)moby, 0)) {
                    vars->f14C = saved;
                } else {
                    moby->pos.q = point.q;
                }
            }
            if (!level_custom_gravity_get_003BEAE0() && !agent_on_gravity_surface((Moby_003BD218 *)moby)) {
                if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                    yp = &moby->rot.f[2];
                    ang = fast_atan2(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                    angle_approach(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
                } else if (vec_distance(&moby->pos, &hero_side_points[vars->h15C]) < 0.100000001f) {
                    yp = &moby->rot.f[2];
                    vec_add_ab(&point, &moby->pos, &hero_003BEAE0.moby->qC0);
                    ang = fast_atan2(point.f[0] - moby->pos.f[0], point.f[1] - moby->pos.f[1]);
                    angle_approach(yp, ang, vars->f304, 0.00558505394f, 0.00558505394f, 0.279252708f, 0);
                } else {
                    yp = &moby->rot.f[2];
                    ang = fast_atan2(((AgentQuad *)hero_side_points)[vars->h15C].f[0] - moby->pos.f[0],
                                        ((AgentQuad *)hero_side_points)[vars->h15C].f[1] - moby->pos.f[1]);
                    angle_approach(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
                }
            }
            if (agent_shared_ammo > 0) break;
            gravity_up((u8 *)&moby->pos, (u8 *)&point);
            vec_set_length(&point, &point, -10.0f);
            vec_add_ab(&point2, &moby->pos, &hero_003BEAE0.moby->qC0);
            vec_set_length(&point2, &point2, 5.0f);
            vec_add_ba(&point2, &moby->pos, &point2);
            vec_add_ab(&offset, &point, &point2);
            hero_003BEAE0.moby->w98 = 0;
            if (coll_line(&moby->pos, &offset, 0, (AgentGoalMoby *)moby, 0)) {
                vars->q120 = *(vu0_q *)&coll_hit_point_l01;
            } else {
                vars->q120 = hero_003BEAE0.pos.q;
            }
            hero_003BEAE0.moby->w98 = hero_003BEAE0.moby->p24->w10;
            if (level_custom_gravity_get_003BEAE0() || agent_on_gravity_surface((Moby_003BD218 *)moby)) {
                moby->flags &= ~0x100;
            }
            moby_set_state((u8 *)moby, 8, -1);
            agent_slots[vars->h15C] = 0;
            break;
        }
        case 8: {
            f32 a;
            f32 b;
            moby->w98 = moby->p24->w10;
            if (hero_ground_carry_check()) vec_copy_unless_flag(&vars->q120, &vars->q120);
            a = rand_range(1.0f, 2.0f) * 0.000400000019f;
            b = rand_range(1.0f, 2.0f) * 0.000400000019f;
            vec_spring(&moby->pos, &vars->q120, &vars->f14C, a, b, rand_range(3.0f, 4.0f) * 0.0200000014f);
            if (vec_distance(&moby->pos, &vars->q120) < 0.100000001f) {
                vars->on_slot = 0;
                vars->f68 |= 1;
                if (hero_003BEAE0.h368) moby_set_state((u8 *)moby, 12, -1);
                else moby_set_state((u8 *)moby, 3, -1);
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 0);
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
        u8 *e;
        point.q = moby->pos.q;
        offset.q = 0;
        vec_jitter(&point.q, 0.300000012f);
        c = func_0013D3E0() & 0x2F;
        c |= ((func_0013D3E0() + 0x10) & 0x3F) << 8;
        c |= 0x7F0000;
        c |= 0xFF000000;
        r = func_0013D3E0() % 2;
        n = rand_int(20, 40);
        e = particle_spawn_sparkle(&point, n, rand_range(0.5f, 0.75f), 0.00100000005f, c, 2, r, &offset, -0.00180000009f, 0);
        if (e) {
            e[3] = rand_below(4) ? 0x48 : 0x44;
            e[2] = D_L01_002210B4[0x61][rand_below(4)];
        }
        moby->flags |= 0x200;
        moby->b23 -= 4;
        moby->rot.f[2] = angle_add(moby->rot.f[2], rand_range(100.0f, 1440.0f) * 0.0174532924f * 0.0200000014f);
        if (vars->life_frames <= 0) agent_remove((u8 *)moby);
    }
    {
        f32 d = 0.0f;
        if (frame_counter % 60 == 0) {
            d = vec_distance_squared(&moby->pos, &hero_003BEAE0.pos);
            if (625.0f < d) {
                u8 x;
                if (vars->h15C != -1) agent_slots[vars->h15C] = 0;
                x = weapon_table_l01[item_weapon_rows[87]].unk1;
                if (x != 0) if (x < 4) {
                    u8 *e = agent_comet_spawn(moby, vars->f308, &moby->pos, (u8 *)hero_003BEAE0.moby + 0xC0, 1, 0);
                    if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                }
                agent_end((u8 *)moby);
            }
            if (coll_sphere_push(&moby->pos, 0, (s32)moby, 0.100000001f)) {
                if (collision_material_is_hazard(collision_hit_material())) {
                    u8 x;
                    if (vars->h15C != -1) agent_slots[vars->h15C] = 0;
                    x = weapon_table_l01[item_weapon_rows[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = agent_comet_spawn(moby, vars->f308, &moby->pos, (u8 *)hero_003BEAE0.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                    }
                    agent_end((u8 *)moby);
                }
            }
        }
        if (vars->on_slot) return;
        if (400.0f < d || 4.0f < fabs_asm(hero_003BEAE0.pos.f[2] - moby->pos.f[2])) {
            if (agent_on_gravity_surface((Moby_003BD218 *)moby)) return;
            if (level_custom_gravity_get_003BEAE0()) return;
            point.q = moby->pos.q;
            point.f[3] = 0.25f;
            if (sphere_frustum_classify(&point, 64.0f) > 0) return;
            gravity_up((u8 *)camera_position, (u8 *)&offset);
            vec_scale(&offset, &offset, -10.0f);
            vec_add_ba(&point2, camera_position, &offset);
            if (coll_line(camera_position, &point2, 16, (AgentGoalMoby *)moby, 0)) {
                if (collision_material_is_hazard(collision_hit_material())) {
                    agent_remove((u8 *)moby);
                } else {
                    AgentQuad t3;
                    AgentQuad t4;
                    t3.q = *(vu0_q *)&coll_hit_point_l01;
                    vec_scale(&t4, &camera_position[2], -1.0f);
                    vec_add_ab(&moby->pos, &t3, &t4);
                }
            }
            if (!agent_on_gravity_surface((Moby_003BD218 *)moby) && !level_custom_gravity_get_003BEAE0()) {
                if (moby->b43 != 2) moby_anim_blend(moby, 2, 0, 14);
                moby_set_state((u8 *)moby, 1, -1);
            } else {
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state((u8 *)moby, 3, -1);
            }
        }
    }
}
/* localdecomp:end func_L01_003BEAE0 */

/* localdecomp:start func_L01_003C1978 */
extern s32 frame_counter;
extern s32 agents_out_count;
extern s32 agent_slots[];
extern s32 agent_shared_ammo;

extern u8 *coll_hit_moby_003C1978[];
extern u8 item_weapon_rows[];
extern VendorPricedRow weapon_table_l01[];
extern u8 sound_slots_base[];
typedef struct { u8 pad[0x25C0]; u8 *moby; } HeroMobyRef;
extern HeroMobyRef hero_003C1978;
typedef struct { s32 w[5]; } Blob20_003C1978;
extern u8 D_L01_001DEBF8[];
extern s32 level_custom_gravity_get(void);
extern void agent_lists_reset(void);
extern void blob_shadow_add(void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern void ReleaseDeadOrExpiredSlots(void *);
extern void agent_end(u8 *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern u8 *target_search_level(void *, s32, f32, f32, f32, f32);
extern s32 target_claimed_free(void *, void *);
extern void target_claim(void *, void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void sound_stop(s32);
extern void draw_callback2_add(void *, void *);
extern void agent_glows_draw(M_3C1EE0 *);
extern s32 timer_tick(void *);
extern void moby_point_position(M_3C1EE0 *, s32, s128_3C1EE0 *);
extern void target_mark_draw(void *, void *, s32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 moby_play_sound_003C1978(s32, s32, u8 *);
extern void *enemy_bullet_spawn(void *, void *, void *, s32, f32);
extern u8 *small_missile_spawn(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 sound_slot_active_for_moby(s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
/* Per-frame upkeep of an agent: drops a dead or unsuitable target, searches for a new one and
   starts chasing it, fires at the nearest enemy (bullets at V2 to V4, missiles at V5) and poses
   its gun joints. Returns 1 when the agent was ended or has no pvars, so its update should stop. */
s32 agent_tick(void *self) {
    u8 *moby = self;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *target;
    u8 *missile;
    u8 *nearest;
    u8 *nearest_v5;
    u8 *target_class;
    u8 *shot;
    s32 weapon_level, state, anim, idx, slot;
    u8 *item_rows;
    VendorPricedRow *weapons;
    vu0_v4 point, probe[2], velocity, missile_velocity, aim_point;
    f32 ang;
    if (vars == 0) {
        return 1;
    }
    if (frame_counter < 6) {
        agent_lists_reset();
    }
    if (!agent_on_gravity_surface((Moby_003BD218 *)moby) && !level_custom_gravity_get()) {
        blob_shadow_add(moby, 0.3f);
    }
    if (hero_ground_carry_check()) {
        agents_out_count = 0;
        vec_copy_unless_flag(moby + 0x10, moby + 0x10);
    }
    ReleaseDeadOrExpiredSlots(hero_003C1978.moby);
    /* revalidate the stored target and, when it is the shared target, finish it */
    if (*(u8 **)(vars + 0x140) != 0) {
        {
        u8 *tr = *(u8 **)(vars + 0x140);
        if ((*(u16 *)(tr + 0x34) & 2) || tr[0x20] == 0xFE || tr[0x20] == 0xFD || tr[0x31] == 0 || *(u8 **)(tr + 0x24) == 0 || (*(u8 **)(tr + 0x24))[0x46] != 5 || *(s16 *)(tr + 0xAA) == 0x1A17 || *(s16 *)(tr + 0xAA) == 0x1B27 || *(s16 *)(tr + 0xAA) == 0x1AE6 || *(s16 *)(tr + 0xAA) == 0x107E || *(s16 *)(tr + 0xAA) == 0x1D87) {
            *(u8 **)(vars + 0x140) = 0;
        }
        }
        if (*(u8 **)(vars + 0x140) != 0) {
            u8 *pos = moby + 0x10;
            point = *(vu0_v4 *)pos;
            point.z += 0.3f;
            if (coll_sphere_push(&point, 1, (s32)moby, 1.0f) && coll_hit_moby_003C1978[0] == *(u8 **)(vars + 0x140) &&
                *(s16 *)(coll_hit_moby_003C1978[0] + 0xAA) != 0x1A17) {
                slot = *(s16 *)(vars + 0x15C);
                if (slot != -1) {
                    agent_slots[slot] = 0;
                }
                if (weapon_table_l01[item_weapon_rows[0x57]].unk1 != 0) {
                    if (weapon_table_l01[item_weapon_rows[0x57]].unk1 < 4) {
                        shot = agent_comet_spawn(moby, *(s32 *)(vars + 0x308), pos, hero_003C1978.moby + 0xC0, 1, 0);
                        if (shot != 0) {
                            *(s32 *)(shot + 0xB8) = *(s32 *)(moby + 0xB8);
                        }
                    }
                }
                agent_end(moby);
                return 1;
            }
        }
    }
    state = moby[0x20];
    if (state == 5 || state == 0xF || state == 0xD) {
        goto blockD;
    }
    if (state == 0xB || *(s32 *)(vars + 0x13C) != 0) {
        goto blockD;
    }
    /* look for a new target */
    if (level_custom_gravity_get() || agent_on_gravity_surface((Moby_003BD218 *)moby)) {
        *(Blob20_003C1978 *)probe = *(Blob20_003C1978 *)D_L01_001DEBF8;
        *(u8 **)(vars + 0x140) = gun_aim_target(moby + 0x10, moby + 0xC0, 6.2831855f, 6.2831855f, 20.0f, &aim_point, 0, 0, 0, 0.0f, 0.0f, 0, probe, 1, -1, 0);
    } else {
        point = *(vu0_v4 *)(moby + 0x10);
        *(u8 **)(vars + 0x140) = target_search_level(&point, 1, 0.34906584f, 30.0f, -1.0f, 0.0872664601f);
    }
    target = *(u8 **)(vars + 0x140);
    if (target == 0) {
        goto blockE;
    }
    target_class = *(u8 **)(target + 0x24);
    if (target_class == 0 || target_class[0x46] != 5) {
        goto blockD;
    }
    if (!target_claimed_free(hero_003C1978.moby, target)) {
        goto blockD;
    }
    target = *(u8 **)(vars + 0x140);
    if (*(u16 *)(target + 0x34) & 2) {
        goto blockD;
    }
    if (target == 0) {
        goto blockE;
    }
    if (target[0x20] == 0xFE) {
        goto blockD;
    }
    if (target[0x20] == 0xFD || moby[0x20] == 0xA || moby[0x20] == 9 || moby[0x20] == 0xB) {
        goto blockD;
    }
    if (*(s16 *)(target + 0xAA) == 0x18AD) {
        goto blockD;
    }
    target_claim(hero_003C1978.moby, target, 60);
    *(u8 **)(vars + 0x1D0) = *(u8 **)(vars + 0x140);
    if (level_custom_gravity_get()) {
        moby_set_state(moby, 0xF, -1);
        *(s32 *)(vars + 0x340) = 0xFA;
    } else if (agent_on_gravity_surface((Moby_003BD218 *)moby)) {
        moby_set_state(moby, 0xD, -1);
        *(s32 *)(vars + 0x340) = 0xFA;
    } else {
        moby_set_state(moby, 5, -1);
        *(s32 *)(vars + 0x344) = 0x15E;
    }
    moby_anim_blend(moby, 3, 0, 8);
    *(f32 *)(moby + 0x48) = 3.0f;
blockD:
    {
    u8 *tt = *(u8 **)(vars + 0x140);
    if (tt != 0 && ((*(u16 *)(tt + 0x34) & 2) || tt[0x20] == 0xFE || tt[0x20] == 0xFD || tt[0x31] == 0 || *(u8 **)(tt + 0x24) == 0 || (*(u8 **)(tt + 0x24))[0x46] != 5 || *(s16 *)(tt + 0xAA) == 0x1A17 || *(s16 *)(tt + 0xAA) == 0x1B27 || *(s16 *)(tt + 0xAA) == 0x1AE6 || *(s16 *)(tt + 0xAA) == 0x107E || *(s16 *)(tt + 0xAA) == 0x1D87)) {
        *(u8 **)(vars + 0x140) = 0;
    }
    }
blockE:
    if (*(s32 *)(vars + 0x13C) == 0) {
        if (moby[0x42] == 2 || moby[0x20] == 0) {
            *(f32 *)(moby + 0x48) = 1.0f;
        } else {
            *(f32 *)(moby + 0x48) = 2.0f;
        }
        idx = *(s32 *)(vars + 0x318);
        if (idx != -1) {
            u8 *e = sound_slots_base + idx * 128;
            if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                sound_stop(idx);
            }
        }
        *(s32 *)(vars + 0x318) = -1;
    }
    draw_callback2_add(agent_glows_draw, moby);
    item_rows = item_weapon_rows;
    weapons = weapon_table_l01;
    weapon_level = weapons[item_rows[0x57]].unk1;
    if ((u32)(weapon_level - 1) < 3 && (*(s16 *)(vars + 0x15E) > 0 || agent_shared_ammo > 0)) {
        point = *(vu0_v4 *)(moby + 0x10);
        *(u8 **)(vars + 0x300) = target_search_level(&point, 1, 1.5707964f, 25.0f, -1.0f, -1.0f);
        nearest = *(u8 **)(vars + 0x300);
        if (nearest == 0 || !timer_tick(vars + 0x158)) {
            goto blockF;
        }
        nearest = *(u8 **)(vars + 0x300);
        if (nearest == 0 || *(u8 **)(nearest + 0x24) == 0 || (*(u8 **)(nearest + 0x24))[0x46] != 5 || (*(u16 *)(nearest + 0x34) & 2) || nearest[0x20] == 0xFE || nearest[0x20] == 0xFD || moby[0x20] == 6 || *(s16 *)(nearest + 0xAA) == 0x1A17 || *(s16 *)(nearest + 0xAA) == 0x1AE6 || *(s16 *)(nearest + 0xAA) == 0x107E || *(s16 *)(nearest + 0xAA) == 0x1D87) {
            goto blockF;
        }
        moby_point_position((M_3C1EE0 *)moby, 8, (s128_3C1EE0 *)&point);
        probe[0] = *(vu0_v4 *)(*(u8 **)(vars + 0x300) + 0x10);
        target_mark_draw(&probe[0], *(u8 **)(vars + 0x300), 0);
        probe[0].x += rand_range(-0.05f, 0.05f);
        probe[0].y += rand_range(-0.05f, 0.05f);
        probe[0].z += rand_range(-0.05f, 0.05f);
        *(s32 *)(moby + 0x98) = 0;
        if (coll_line(&point, &probe[0], 0, (AgentGoalMoby *)*(u8 **)(vars + 0x300), 0) == 0) {
            vec_sub_ab(&velocity, &probe[0], &point);
            vec_set_length(&velocity, &velocity, 0.50000006f);
            moby_play_sound_003C1978(7, 0, moby);
            shot = enemy_bullet_spawn(moby, &point, &velocity, 0x10000, weapons[item_rows[0x57]].unk6C * 0.0299999993f);
            if (shot != 0) {
                *(s32 *)(shot + 0xB8) = *(s32 *)(moby + 0xB8);
            }
            if (weapon_level >= 3) {
                agent_shared_ammo = agent_shared_ammo - 1;
            } else {
                *(u16 *)(vars + 0x15E) = *(u16 *)(vars + 0x15E) - 1;
            }
            if (weapon_level == 1) {
                *(s32 *)(vars + 0x158) = 0x19;
            } else if (weapon_level == 2) {
                *(s32 *)(vars + 0x158) = 0xC;
            } else if (weapon_level == 3) {
                *(s32 *)(vars + 0x158) = 0xC;
            }
        }
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    } else if (weapon_level >= 4 && agent_shared_ammo > 0 && moby[0x20] == 7) {
        f32 r1, r2, r3;
        point = *(vu0_v4 *)(moby + 0x10);
        *(u8 **)(vars + 0x300) = target_search_level(&point, 1, 1.5707964f, 25.0f, -1.0f, -1.0f);
        nearest_v5 = *(u8 **)(vars + 0x300);
        if (nearest_v5 == 0 || !timer_tick(vars + 0x158)) {
            goto blockF;
        }
        nearest_v5 = *(u8 **)(vars + 0x300);
        if (nearest_v5 == 0 || *(u8 **)(nearest_v5 + 0x24) == 0 || (*(u8 **)(nearest_v5 + 0x24))[0x46] != 5 || (*(u16 *)(nearest_v5 + 0x34) & 2) || nearest_v5[0x20] == 0xFE || nearest_v5[0x20] == 0xFD || moby[0x20] == 6 || *(s16 *)(nearest_v5 + 0xAA) == 0x1A17 || *(s16 *)(nearest_v5 + 0xAA) == 0x1AE6 || *(s16 *)(nearest_v5 + 0xAA) == 0x107E || *(s16 *)(nearest_v5 + 0xAA) == 0x1D87) {
            goto blockF;
        }
        moby_point_position((M_3C1EE0 *)moby, 6, (s128_3C1EE0 *)&point);
        moby_point_position((M_3C1EE0 *)moby, 7, (s128_3C1EE0 *)&probe[0]);
        probe[1] = *(vu0_v4 *)(*(u8 **)(vars + 0x300) + 0x10);
        target_mark_draw(&probe[1], *(u8 **)(vars + 0x300), 0);
        *(s32 *)(moby + 0x98) = 0;
        if (coll_line(&point, &probe[1], 0, (AgentGoalMoby *)*(u8 **)(vars + 0x300), 0) == 0) {
            vec_sub_ab(&missile_velocity, &probe[1], &point);
            vec_set_length(&missile_velocity, &missile_velocity, 0.50000006f);
            moby_play_sound_003C1978(8, 0, moby);
            if (rand_below(2)) {
                vu0_v4 *base = &point;
                r1 = rand_range(1.0f, 3.0f);
                r2 = rand_range(12.0f, 17.0f);
                r3 = rand_range(0.5f, 0.9f);
                missile = small_missile_spawn(base, &missile_velocity, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (weapon_table_l01 + item_weapon_rows[0x57])->unk6C * 0.25f, *(u8 **)(vars + 0x300), 0, 1);
                if (missile != 0) {
                    *(u8 **)(missile + 0xB8) = moby;
                }
            } else {
                r1 = rand_range(1.0f, 3.0f);
                r2 = rand_range(12.0f, 17.0f);
                r3 = rand_range(0.5f, 0.9f);
                missile = small_missile_spawn(&probe[0], &missile_velocity, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (weapon_table_l01 + item_weapon_rows[0x57])->unk6C * 0.25f, *(u8 **)(vars + 0x300), 0, 1);
                if (missile != 0) {
                    *(u8 **)(missile + 0xB8) = moby;
                }
            }
            agent_shared_ammo = agent_shared_ammo - 1;
            *(s32 *)(vars + 0x158) = (rand_int(0x50, 0x78) * 5 + 2) / 6;
        }
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
blockF:
    if (*(s32 *)(vars + 0x13C) == 1) {
        f32 f;
        *(f32 *)(vars + 0x154) = angle_add(*(f32 *)(vars + 0x154), *(f32 *)(vars + 0x150));
        f = fast_sin(*(f32 *)(vars + 0x154));
        f = f * rand_range(0.00249999994f, 0.00749999983f);
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + f;
        point = *(vu0_v4 *)(moby + 0x10);
        point.w = 1.0f;
        if (sphere_frustum_classify(&point, 100.0f) != -1) {
            agent_jets_emit((M_3C1EE0 *)moby);
        }
        if (sound_slot_active_for_moby((s32)moby, *(s32 *)(vars + 0x318)) == 0) {
            *(s32 *)(vars + 0x318) = moby_play_sound_003C1978(9, 4, moby);
        }
    }
    if (weapon_level >= 4) {
        anim = moby[0x43];
        if (anim == 2) {
            point = *(vu0_v4 *)(moby + 0xC0);
            *(s32 *)(vars + 0x260) = 0;
            *(f32 *)(vars + 0x264) = -fast_atan2(vec_length_xy(&point), point.z) + -1.39626336f;
            *(s32 *)(vars + 0x268) = 0;
            *(s32 *)(vars + 0x26C) = 0;
            *(vu0_v4 *)(vars + 0x2E0) = *(vu0_v4 *)(vars + 0x260);
        } else if (anim == 3) {
            point = *(vu0_v4 *)(moby + 0xC0);
            *(s32 *)(vars + 0x260) = 0;
            *(f32 *)(vars + 0x264) = -fast_atan2(vec_length_xy(&point), point.z) + -0.959931076f;
            *(s32 *)(vars + 0x268) = 0;
            *(s32 *)(vars + 0x26C) = 0;
            *(vu0_v4 *)(vars + 0x2E0) = *(vu0_v4 *)(vars + 0x260);
        }
        {
            f32 k1 = 0.0144000007f, k2 = 0.0288000014f;
            *(f32 *)(vars + 0x270) = 0.45f;
            *(f32 *)(vars + 0x2F0) = 0.45f;
            joint_layer_drive(moby, vars + 0x200, 4, k1, k2);
            joint_layer_drive(moby, vars + 0x280, 5, k1, k2);
        }
        return 0;
    }
    if ((u32)(weapon_level - 1) < 3) {
        anim = moby[0x43];
        if (anim == 2) {
            point = *(vu0_v4 *)(moby + 0xC0);
            *(s32 *)(vars + 0x260) = 0;
            *(f32 *)(vars + 0x264) = -fast_atan2(vec_length_xy(&point), point.z) + -1.39626336f;
            *(s32 *)(vars + 0x268) = 0;
            *(s32 *)(vars + 0x26C) = 0;
        } else if (anim == 3) {
            point = *(vu0_v4 *)(moby + 0xC0);
            *(s32 *)(vars + 0x260) = 0;
            *(f32 *)(vars + 0x264) = -fast_atan2(vec_length_xy(&point), point.z) + -0.959931076f;
            *(s32 *)(vars + 0x268) = 0;
            *(s32 *)(vars + 0x26C) = 0;
        }
        *(f32 *)(vars + 0x270) = 1.0f;
        joint_layer_drive(moby, vars + 0x200, 9, 0.0144000007f, 0.0288000014f);
    }
    return 0;
}
/* localdecomp:end func_L01_003C1978 */

/* localdecomp:start func_L01_003C27E0 */
#include "vu0.h"
typedef struct { u8 pad[0x30]; u8 b30,b31; s16 h32; } AgentSpawnMobyInit;
typedef struct { u8 pad[0x80]; f32 x,y; } HeroSpawnPosition;
typedef struct {
    u8 pad0[0x1C]; void *settings; u8 pad20[0x10];
    f32 scale,f34,f38,f3C,f40; u8 pad44[0x18];
    f32 f5C,f60,f64; s32 flags,f6C; u8 pad70[0xCC];
    s32 mode; u8 *target; s32 f144; f32 f148; u8 pad14C[4];
    f32 f150; u8 pad154[4]; s32 f158; s16 f15C,f15E;
    u8 pad160[0x10]; u128_t v170,v180,v190,v1A0;
    u8 pad1B0[0x20]; u8 *attacked; u8 pad1D4[0x134];
    s32 f308,f30C; f32 f310,f314; s32 f318;
    u8 pad31C[0x20]; s32 f33C; u8 pad340[4]; s32 f344;
} AgentSpawnVars;
extern u8 item_weapon_rows[];
extern VendorPricedRow weapon_table_l01[];
extern s32 agent_shared_ammo;
extern vu0_v4 camera_position[];
extern u8 hero[];
extern vu0_q hero_side_points[] __attribute__((section(".sdata")));
/* Spawns an Agent of Doom at a position and sets it up from the weapon's level: ammunition,
   speeds, and either walking (following the hero or going straight after a nearby target) or
   flying to one of the hero's free slots (V4 and up). Returns the moby, or 0 if none was free. */
u8 *agent_spawn(s32 unused, u128_t *position) {
    extern u8 *moby_spawn(s32,s32);
    extern void func_L01_003F5E88(u8 *);
    extern void moby_play_sound(s32,s32,u8 *);
    extern f32 rand_range(f32,f32);
    extern void agent_list_add(u8 *);
    extern s32 agent_slot_free(void);
    extern s32 AcquireEntitySlot(u8 *,s32,s32 *);
    extern s32 entity_slot_data(s32,s32);
    extern s32 agent_on_gravity_surface(Moby_003BD218 *);
    extern s32 level_custom_gravity_get(void);
    extern void gravity_up(u8 *,u8 *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void mat4_from_mat3(void *,void *);
    extern void matrix_to_angles(void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern u8 *target_search_level(void *,s32,f32,f32,f32,f32);
    extern void moby_set_state(u8 *,s32,s32);
    extern void agent_path_find(AgentGoalMoby *,f32);
    extern s32 agent_slot_claim(s32);
    extern void moby_update_bounds(u8 *);
    vu0_v4 basis[3];
    u128_t matrix[4];
    s32 extra;
    u8 *moby=moby_spawn(0x1ADA,0x380);
    AgentSpawnVars *vars;
    s32 weapon_level;
    if(moby) {
        ((AgentSpawnMobyInit *)moby)->b30=127;
        ((AgentSpawnMobyInit *)moby)->h32=127;
        ((AgentSpawnMobyInit *)moby)->b31=1;
        vars=*(AgentSpawnVars **)(moby+0x68);
        *(u128_t *)(moby+0x10)=*position;
        func_L01_003F5E88(moby);
        moby_play_sound(3,0,moby);
        vars->f148=rand_range(-50.0f,50.0f)*0.01745329238474369f;
        vars->f158=22;
        vars->settings=&vars->scale;
        agent_list_add(moby);
        if(weapon_table_l01[item_weapon_rows[0x57]].unk1>=3) {
            if(agent_slot_free()) vars->mode=1;
        } else {
            *(u16 *)(moby+0x34)&=~0x100;
            vars->mode=0;
        }
        vars->f15C=-1;
        vars->f64=0.5f;
        vars->f34=0.25f;
        vars->scale=0.45f;
        vars->f60=2.094395160675049f;
        vars->f5C=0.003920000046491623f;
        vars->f38=0.75f;
        vars->f3C=1.0f;
        vars->f40=1.57079637f;
        vars->f310=rand_range(6.5f,8.0f);
        vars->f314=rand_range(5.5f,6.5f);
        vars->f6C=-1;
        weapon_level=weapon_table_l01[item_weapon_rows[0x57]].unk1;
        if(weapon_level>0) {
            vars->f308=AcquireEntitySlot(moby,0,&extra);
            vars->f30C=entity_slot_data(*(s16 *)(moby+0xAA),vars->f308);
        }
        if(weapon_level>=4) *(s16 *)(moby+0x7C)=5;
        if((u32)(weapon_level-1)<3) *(s16 *)(moby+0x7C)=9;
        else if(weapon_level==0) *(s16 *)(moby+0x7C)=1;
        agent_shared_ammo=0;
        vars->f15E=0;
        if(weapon_level==1) vars->f15E=50;
        else if(weapon_level==2) vars->f15E=50;
        else if(weapon_level==3) agent_shared_ammo=120;
        else if(weapon_level>=4) agent_shared_ammo=40;
        if(vars->mode==1) vars->flags|=4;
        else vars->flags|=1;
        walker_set_params(moby,0.0028000001329928637f,0.06000000238418579f,0.005026548635214567f,0.25132742524147034f);
        *(u32 *)(moby+0x78)=0x80808080;
        vars->f150=rand_range(0.02617993950843811f,0.06981317698955536f);
        vars->f318=-1;
        if(agent_on_gravity_surface((Moby_003BD218 *)moby) || level_custom_gravity_get()) {
            u8 *rotation;
            gravity_up(moby+0x10,(u8 *)&basis[0]);
            rotation=moby+0xF0;
            vec_set_length(&basis[0],&basis[0],-1.0f);
            vec_sub_ba(&basis[1],camera_position,moby+0x10);
            vec_set_length(&basis[1],&basis[1],1.0f);
            vec3_cross(&basis[1],&basis[1],&basis[0]);
            vec3_cross(&basis[2],&basis[1],&basis[0]);
            *(u128_t *)(moby+0xC0)=*(u128_t *)&basis[2];
            *(u128_t *)(moby+0xD0)=*(u128_t *)&basis[1];
            *(u128_t *)(moby+0xE0)=*(u128_t *)&basis[0];
            *(u128_t *)(moby+0xF0)=*(u128_t *)(moby+0x10);
            mat4_from_mat3(matrix,moby+0xC0);
            matrix_to_angles(matrix,rotation);
        } else {
            u8 *target;
            qzero(moby+0xF0);
            *(f32 *)(moby+0xF8)=fast_atan2(((HeroSpawnPosition *)hero)->x-*(f32 *)(moby+0x10),((HeroSpawnPosition *)hero)->y-*(f32 *)(moby+0x14));
            *(u128_t *)&basis[0]=*(u128_t *)(moby+0x10);
            target=target_search_level(&basis[0],0,0.3490658402442932f,25.0f,-1.0f,0.0872664600610733f);
            vars->target=target;
            if(target && vars->mode==0 && !(*(u16 *)(target+0x34)&2) && target[0x20]!=254 && target[0x20]!=253 && moby[0x20]!=11 && *(s16 *)(target+0xAA)!=0x18AD) {
                vars->attacked=target;
                moby_set_state(moby,5,-1);
                vars->f344=350;
                moby_anim_blend(moby,3,0,8);
                *(f32 *)(moby+0x48)=3.0f;
                vars->attacked=vars->target;
                vars->v190=*(u128_t *)(vars->target+0x10);
                vars->v180=*(u128_t *)(vars->target+0x10);
                vars->v1A0=*(u128_t *)(vars->target+0x10);
                agent_path_find((AgentGoalMoby *)moby,12.0f);
                vars->v170=*(u128_t *)(moby+0x10);
                *(f32 *)(moby+0xF8)=fast_atan2(*(f32 *)&vars->v180-*(f32 *)(moby+0x10),*((f32 *)&vars->v180+1)-*(f32 *)(moby+0x14));
            }
        }
        vars->target=0;
        vars->f144=0x683;
        *(s32 *)(moby+0x98)=*(s32 *)(*(u8 **)(moby+0x24)+0x10);
        if(vars->mode==1) {
            if(moby[0x43]!=9) moby_anim_blend(moby,9,0,0);
            *(f32 *)(moby+0x48)=rand_range(0.75f,1.25f);
            vars->f15C=agent_slot_claim((s32)moby);
            moby_set_state(moby,16,-1);
            vars->f33C=25;
            moby[0x23]=0;
            *(u128_t *)(moby+0x10)=hero_side_points[vars->f15C];
        } else {
            moby_set_state(moby,3,-1);
            if(moby[0x43]!=3) moby_anim_blend(moby,3,0,0);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_003C27E0 */

/* localdecomp:start func_L01_003C2E10 */
/* The hero's four agent slots (the agent on each, 0 when free); declared small so the
   address is one la, as retail builds it. */
extern s32 agent_slots[2];

/* agent_slot_free: whether one of the hero's four agent slots has no agent hovering on it */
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
typedef struct { u8 pad[0x18]; void *object; } CollResultObject;
typedef struct { u8 pad[0xD0]; vu0_q position; u8 padE0[0x25C0 - 0xE0]; void *moby; } HeroPathTarget;
extern u8 hero[];
extern CollResultObject coll_result;
extern vu0_v4 coll_hit_point_l01;
/* An agent finds its way towards what it follows: if the straight line is blocked, it casts rays
   fanned out in 10 degree steps to either side and takes the first clear one, falling back to
   the best blocked point seen. */
void agent_path_find(AgentGoalMoby *moby, f32 min_distance) {
    extern u8 *moby_damage_record(void *);
    extern f32 vec_distance_squared(void *, void *);
    extern s32 coll_line(void *, void *, s32, AgentGoalMoby *, s32);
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
    AgentPathVars *path = (AgentPathVars *)moby->p68;
    u8 *target_record;
    f32 angle;
    f32 distance;
    f32 spread_degrees;
    f32 step;
    f32 collision_distance;
    f32 score;
    path->destination = path->desired;
    *(vu0_q *)&start = moby->pos;
    *(vu0_q *)&end = path->desired;
    start.z += path->height;
    end.z += path->height;
    target_record = moby_damage_record(path->target);
    if (path->target == ((HeroPathTarget *)hero)->moby) {
        *(vu0_q *)&end = ((HeroPathTarget *)hero)->position;
    } else if (target_record != 0) {
        end.z += *(f32 *)(target_record + 0x10);
    }
    if (vec_distance_squared(&start, &end) >= 3600.0f) return;
    if (!coll_line(&start, &end, 16, moby, 0)) return;
    if (coll_result.object != 0 && coll_result.object == path->target) return;
    for (spread_degrees = 10.0f; spread_degrees <= 160.0f; spread_degrees += 10.0f) {
        vec_sub_ab(&direction, &end, &start);
        angle = fast_atan2(direction.x, direction.y);
        distance = vec_length_xy(&direction);
        if (distance < min_distance) distance = min_distance;
        step = spread_degrees * 0.01745329238474369f;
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
        if (coll_result.object != 0 && coll_result.object == path->target) {
            path->destination = *(vu0_q *)&candidate;
        }
        vec_sub_ab(&displacement, &moby->pos, &coll_hit_point_l01);
        collision_distance = vec_length_xy(&displacement);
        if (path->best_distance < collision_distance && spread_degrees < 60.0f) {
            score = vec_distance_xy(&coll_hit_point_l01, &path->desired);
            if (score < vec_distance_xy(&path->best, &path->desired)) {
                path->best_distance = collision_distance;
                path->best = *(vu0_q *)&coll_hit_point_l01;
            }
        }
        step = -(spread_degrees * 0.01745329238474369f);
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
        if (coll_result.object != 0 && coll_result.object == path->target) {
            path->destination = *(vu0_q *)&candidate;
        }
        vec_sub_ab(&displacement, &moby->pos, &coll_hit_point_l01);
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
extern f32 vec_distance_squared(void *, void *);
extern s32 coll_line(void *, void *, s32, AgentGoalMoby *, s32);
/* If the line from the agent to its goal is within 60 units and clear, or blocked only by what
   it follows, takes the goal as its destination. */
void agent_take_goal_if_clear(AgentGoalMoby *moby) {
    AgentProbeVector from;
    AgentProbeVector to;
    AgentGoalVars *vars;
    from.q = moby->pos;
    vars = moby->p68;
    from.f[2] += 0.1f;
    to.q = vars->v190;
    from.f[2] += vars->f38;
    to.f[2] += vars->f38;
    if (3600.0f <= vec_distance_squared(&from, &to)) {
        return;
    }
    if (coll_line(&from, &to, 16, moby, 0) != 0) {
        if (coll_hit_moby[0] == 0) {
            return;
        }
        if (coll_hit_moby[0] != vars->w1D0) {
            return;
        }
    }
    vars->v180 = vars->v190;
    vars->v1A0 = vars->v190;
}
/* localdecomp:end func_L01_003C3320 */

LINKER_REMNANT("asm/levels", func_L01_003C3408);

/* localdecomp:start func_L01_003C3410 */
#include "vu0.h"
extern u128_t coll_hit_normal;
/* Checks the ground one unit ahead of an agent. Returns 0 to walk on, 1 when there is a lower,
   flat enough place to jump down to (stored in its pvars), or 2 when there is no way. */
s32 agent_drop_check(u8 *moby) {
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 raycast_down_height_front(void *,s32,s32,f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32,f32);
    AgentProbeVector probe,step,normal;
    u8 *vars;
    f32 ground_z, lowest_z, slope;
    probe.q=*(u128_t *)(moby+0x10);
    vars=*(u8 **)(moby+0x68);
    step.f[0]=fast_cos(*(f32 *)(moby+0xF8));
    step.f[1]=fast_sin(*(f32 *)(moby+0xF8));
    step.f[2]=0;
    vec_add_ab(&probe,&probe,&step);
    ground_z=raycast_down_height_front(&probe,34,0,0.5f);
    if(ground_z<*(f32 *)(moby+0x18) && *(f32 *)(vars+0x3C)<fabs_asm(ground_z-*(f32 *)(moby+0x18))) {
        step.f[0]=fast_cos(*(f32 *)(moby+0xF8))*9.0f;
        step.f[1]=fast_sin(*(f32 *)(moby+0xF8))*9.0f;
        step.f[2]=0;
        vec_add_ab(&probe,moby+0x10,&step);
        *(u128_t *)(vars+0x160)=probe.q;
        ground_z=raycast_down_height_front(&probe,34,0,6.0f);
        lowest_z=*(f32 *)(moby+0x18)-2.0f;
        normal.q=coll_hit_normal;
        slope=vec_length_xy(&normal);
        slope=fast_atan2(normal.f[2],slope);
        if(lowest_z<ground_z && slope<0.1745329201221466f) {
            *(f32 *)(vars+0x1CC)=ground_z;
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
extern void moby_point_position(M_3C1EE0 *, s32, s128_3C1EE0 *);
extern void vec_jitter(s128_3C1EE0 *, f32);
extern f32 rand_range(f32 a, f32 b);
extern void particle_spawn_jet(M_3C1EE0 *, s128_3C1EE0 *, s128_3C1EE0 *, s32 *, s32);

/* agent_jets_emit: an agent's jets (V4 and up) while it hovers and lands: three type 0x4A
   particles a frame at its point 0 */
void agent_jets_emit(M_3C1EE0 *agent)
{
    s128_3C1EE0 q[5];

    if (game_mode_current == 2)
        return;
    q[0] = 0;
    moby_point_position(agent, 0, &q[1]);
    ((f32 *)&q[1])[3] = 0.0f;
    q[2] = q[1];
    q[3] = q[1];
    q[4] = q[1];
    vec_jitter(&q[1], 0.025f);
    vec_jitter(&q[2], 0.025f);
    vec_jitter(&q[3], 0.025f);
    vec_jitter(&q[4], 0.025f);
    ((f32 *)&q[0])[2] = -(rand_range(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    particle_spawn_jet(agent, &q[2], &q[0], &D_L01_001DEBC8, 1);
    ((f32 *)&q[0])[2] = -(rand_range(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    particle_spawn_jet(agent, &q[3], &q[0], &D_L01_001DEBD8, 1);
    ((f32 *)&q[0])[2] = -(rand_range(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    particle_spawn_jet(agent, &q[4], &q[0], &D_L01_001DEBE8, 1);
}
/* localdecomp:end func_L01_003C35A0 */

/* localdecomp:start func_L01_003C3748 */
extern void moby_point_position(M_3C1EE0 *, s32, s128_3C1EE0 *);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
/* Draw callback for an agent: a small glow at its points 2 and 3, red while it is chasing (state
   5) and blue otherwise. Does nothing for a dead moby. */
void agent_glows_draw(M_3C1EE0 *moby) {
    s128_3C1EE0 point;
    u32 colour;
    if (moby == 0) {
        return;
    }
    if (moby->b20 == 254) {
        return;
    }
    if (moby->b20 == 253) {
        return;
    }
    colour = (moby->b20 == 5) ? 0x40202080 : 0x40802020;
    moby_point_position(moby, 2, &point);
    fx_billboard(&point, 11, colour, 1, 0.1f, 0.08f, 0.0f);
    moby_point_position(moby, 3, &point);
    fx_billboard(&point, 11, colour, 1, 0.1f, 0.08f, 0.0f);
}
/* localdecomp:end func_L01_003C3748 */

/* localdecomp:start func_L01_003C3830 */
#include "vu0.h"
extern s32 agent_live_list[1];
extern s32 agents_out_count;
extern vu0_q hero_side_points[] __attribute__((section(".sdata")));
extern s32 agent_slots[2];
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
extern s32 agent_live_list[1];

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
extern s32 hero_moby[];
extern s32 agent_slots[2];
extern s32 agent_live_list[1];
extern s32 agents_out_count;
/* Removes an agent: releases its sounds or claims, frees its hero slot and list entry, lowers
   the agent count and deletes the moby. */
void agent_remove(u8 *moby) {
    extern void target_claims_release(s32);
    extern void func_L01_003F5EE0(u8 *);
    extern void moby_remove(u8 *);
    u8 *vars;
    s32 i;
    target_claims_release(hero_moby[0]);
    vars = *(u8 **)(moby + 0x68);
    func_L01_003F5EE0(moby);
    if (vars != 0 && *(s16 *)(vars + 0x15C) != -1) {
        agent_slots[*(s16 *)(vars + 0x15C)] = 0;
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

extern u8 item_weapon_rows[];
extern VendorPricedRow weapon_table_l01[];

extern void gravity_up(u8 *, u8 *);
extern u8 *dread_blast_spawn(u8 *, u8 *);
extern void moby_play_sound(s32, s32, u8 *);
extern s32 level_custom_gravity_get_003C39A8(void);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern s32 hero_ground_carry_check(void);
extern void agent_remove(u8 *);

/* Ends an agent with its final effect for the weapon's level (an explosion that damages at V1, a
   comet at V2 to V3, the Dread blast from V4) and removes it. */
void agent_end(u8 *moby) {
    u8 up[16];
    u8 *effect;
    u8 weapon_level;
    s32 below_v4;

    weapon_level = weapon_table_l01[item_weapon_rows[87]].unk1;
    below_v4 = weapon_level < 4;
    if (!below_v4) {
        gravity_up(moby + 16, up);
        effect = dread_blast_spawn(moby + 16, up);
        if (effect != 0) {
            *(s32 *)(effect + 184) = *(s32 *)(moby + 184);
        }
    } else if (weapon_level == 0 || !below_v4) {
        moby_play_sound(0, 0, moby);
        explosion_spawn(moby + 16, 0, 20, 20, 20, 20, 0, 2, 0.5f, 0.0f, 0.0f, 2.0f,
                      level_custom_gravity_get_003C39A8() == 0, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        ball_damage_pushed(moby, moby + 16, 0x1010000, 0, 1, 0, 2.0f, weapon_table_l01[item_weapon_rows[87]].unk6C, 0.0f);
    }
    if (hero_ground_carry_check() != 0) {
        explosion_spawn(moby + 16, 0, 3, 3, 3, 6, 3, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    agent_remove(moby);
}
/* localdecomp:end func_L01_003C39A8 */

/* localdecomp:start func_L01_003C3C50 */
extern s32 agent_list_full(void);
extern s32 rand_below(s32);
extern void agent_end(u8 *);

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
extern void transport_boarding_check(u8 *, u8 *);
extern void transport_hero_walk_end(TransportWalkMoby *, TransportWalkVars *);
extern s32 transport_called_stop(s32, u8 *);
extern void transport_set_stop(u8 *, s32, s32);
extern void transport_teleport_to_cuboid(void *, void *, int);
extern void transport_show(u8 *, u8 *);
extern void transport_ramp_snap_open(void *, s32);
extern s32 point_in_cuboid(u8 *, s32, s32);
extern s32 ship_flight_step(u8 *, u8 *);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void transport_ramp_open(u8 *, u8 *);
extern s32 transport_hero_aboard(TransportWalkMoby *);
extern void transport_barrier_off(void *, u8 *);
extern void transport_barrier_on(s32, u8 *);
extern void transport_ramp_close(u8 *, u8 *);
extern void ship_flight_start(u8 *, u8 *, s32, s32, s32);
extern void transport_hide(void *, TransportParticleVars *);
extern void transport_camera_update(u8 *, u8 *);
extern void transport_ride_end(s32, s32);
extern f32 ship_path_distance_left(u8 *, u8 *, f32);
void transport_seat_hero(s32, s32, s32);
extern void class_sounds_stop(s32, s32);
extern s32 transport_scenery_shown(void *, u8 *);
extern s32 sound_slot_active_for_moby(s32, s32);
extern void moby_play_sound(s32, s32, u8 *);
extern void sound_stop(s32);
extern void transport_store_base_pose(u8 *, u128_t *, u128_t *);
extern s32 game_mode_in_cutscene(void);
extern void transport_bob(u8 *, u8 *, f32 *, f32 *, f32 *);
extern f32 angle_add(f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 angle_between(f32, f32);
extern void transport_update_parts(u8 *, u8 *);
extern s32 ship_ramp_open(u8 *, u8 *);
extern s32 ship_ramp_close(u8 *, u8 *);
extern void transport_squad_show(void *, TransportSquadOwnerVars *);
extern void transport_squad_hide(void *, TransportSquadOwnerVars *);
extern s32 transport_in_alt_chunk(u8 *);
extern void draw_callback_add(void *, void *);
extern void ship_effects_draw(u8 *);
extern s32 timer_tick(void *);
extern s32 moby_state_entered(u8 *);
extern void moby_set_state(u8 *, s32, s32);

extern u8 hero_position[];
extern u8 hero[];
extern u8 sound_slots_base[];
extern u8 progress_flags[][16];
extern s16 D_001A4DC0[];
extern u8 *hero_pad;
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
    u128_t base_position;
    u128_t base_angles;
    u8 pad20[0x4C - 0x20];
    s32 w4C;
    u8 pad50[0xA0 - 0x50];
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 wAC;
    s32 ramp_state;
    u8 padB4[0xC8 - 0xB4];
    s32 wC8;
    u8 padCC[0xD8 - 0xCC];
    s32 wD8;
    u8 padDC[4];
    s32 wE0;
    u8 padE4[0xF0 - 0xE4];
    s32 wF0;
    f32 bob_weight;
    f32 fF8;
    f32 fFC;
    u8 b100;
    u8 b101;
    u8 pad102[2];
    s32 w104;
    s32 w108;
    s32 w10C;
    u128_t q110;
    f32 f120;
    f32 f124;
    f32 f128;
    u8 pad12C[0x674 - 0x12C];
    f32 ramp_angle;
    u8 pad678[0x6A8 - 0x678];
    f32 ramp_extension;
    u8 pad6AC[0x6BC - 0x6AC];
    s32 stop;
    s32 a6C0[4];
    s32 a6D0[4];
    s32 a6E0[4];
    u8 pad6F0[0x10];
    s32 a700[4];
    s32 a710[4];
    u8 pad720[0x750 - 0x720];
    s32 a750[4];
} TransportFlightVars;

typedef struct { u8 pad[0x96]; u16 h96; } TransportTimerMoby;

static __inline__ s32 stop_003C3D08(s32 id, s32 owner)
{
    if (id != -1) {
        u8 *e = sound_slots_base + id * 128;
        if (*(s32 *)(e + 0xDC) == owner && e[0xD0] != 0) {
            sound_stop(id);
        }
    }
    return -1;
}

/* Update of a transport that flies between up to four stops in a level (probably a troop
   dropship). It comes when the hero enters a stop's call area, lands, lowers its ramp while
   boarded, leaves, or carries the hero through a flight with a scripted camera and screen fade.
   It also bobs, keeps its sounds, parts and passengers in step with the loaded level chunk. */
void transport_flight_update(u8 *moby)
{
    u8 *vars_bytes = *(u8 **)(moby + 0x68);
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

    if (moby[0x20] == 0) {
        transport_init(moby, vars_bytes);
    }
    previous_position = *(vu0_v4 *)(moby + 0x10);
    previous_angles = *(vu0_v4 *)(moby + 0xF0);
    *(u128_t *)(moby + 0x10) = vars->base_position;
    *(u128_t *)(moby + 0xF0) = vars->base_angles;
    transport_boarding_check(moby, vars_bytes);
    transport_hero_walk_end((TransportWalkMoby *)moby, (TransportWalkVars *)vars_bytes);
    /* States: 1-2 away, 3 arriving, 4 landed, 5 waiting to leave, 6 leaving, 7 gone, 8-10
       departure with the hero, 11-12 arrival with the hero. */
    switch (moby[0x20]) {
    case 1:
        i = transport_called_stop((s32)moby, vars_bytes);
        if (i >= 0) {
            if (i != vars->stop) {
                transport_set_stop(moby, i, 0);
            }
            transport_teleport_to_cuboid(moby, vars_bytes, vars->a6D0[i]);
            transport_show(moby, vars_bytes);
            transport_ramp_snap_open(moby, (s32)vars_bytes);
            moby_set_state(moby, 4, -1);
        } else {
            s32 t = vars->a710[vars->stop];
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
            transport_teleport_to_cuboid(moby, vars_bytes, vars->a6D0[i]);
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
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        if (result == 2) {
            vars->wC8 = 0;
            transport_ramp_open(moby, vars_bytes);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        i = transport_called_stop((s32)moby, vars_bytes);
        if (i >= 0 && i != vars->stop) {
            transport_set_stop(moby, i, 0);
            transport_teleport_to_cuboid(moby, vars_bytes, vars->a6D0[i]);
            transport_show(moby, vars_bytes);
            transport_ramp_snap_open(moby, (s32)vars_bytes);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 5:
        if (transport_hero_aboard((TransportWalkMoby *)moby)) {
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
            ship_flight_start(moby, vars_bytes, vars->a700[vars->stop], -1, 0);
        }
        result = ship_flight_step(moby, vars_bytes);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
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
            vars->wF0 = 0;
        }
        D_001A4DC0[0] = 2;
        transport_camera_update(moby, vars_bytes);
        if (vars->wF0 != 0) {
            if (timer_tick(&vars->wF0)) {
                screen_fade_level = 2.0f;
                transport_ride_end((s32)moby, (s32)vars_bytes);
                moby_set_state(moby, 10, -1);
            } else {
                screen_fade_level = (1.0f - (f32)vars->wF0 / (f32)transport_skip_fade_frames) * 1.1f;
            }
        } else if (*(s32 *)(hero_pad + 0x1C4) & 0x40) {
            vars->wF0 = transport_skip_fade_frames;
        }
        ((TransportTimerMoby *)moby)->h96++;
        if (((TransportTimerMoby *)moby)->h96 > (transport_depart_frames * 5 + 2) / 6) {
            transport_ramp_close(moby, vars_bytes);
            moby_set_state(moby, 9, -1);
        } else {
            transport_seat_hero((s32)moby, (s32)vars_bytes, 1);
        }
        break;
    case 9:
        D_001A4DC0[0] = 2;
        if (vars->wF0 != 0) {
            if (timer_tick(&vars->wF0)) {
                screen_fade_level = 2.0f;
                transport_ride_end((s32)moby, (s32)vars_bytes);
                moby_set_state(moby, 10, -1);
            } else {
                screen_fade_level = (1.0f - (f32)vars->wF0 / (f32)transport_skip_fade_frames) * 1.1f;
            }
        } else if (*(s32 *)(hero_pad + 0x1C4) & 0x40) {
            vars->wF0 = transport_skip_fade_frames;
        }
        result = ship_flight_step(moby, vars_bytes);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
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
            vars->wF0 = 0;
        }
        D_001A4DC0[0] = 2;
        if (vars->wF0 != 0) {
            if (timer_tick(&vars->wF0)) {
                screen_fade_level = 2.0f;
                transport_ride_end((s32)moby, (s32)vars_bytes);
                moby_set_state(moby, 12, -1);
            } else {
                screen_fade_level = (1.0f - (f32)vars->wF0 / (f32)transport_skip_fade_frames) * 1.1f;
            }
        } else if (*(s32 *)(hero_pad + 0x1C4) & 0x40) {
            vars->wF0 = transport_skip_fade_frames;
        }
        result = ship_flight_step(moby, vars_bytes);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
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
            vars->wC8 = 0;
        }
    case 10:
        screen_fade_level = 2.0f;
        D_001A4DC0[0] = 2;
        break;
    }

    if (vars->wAC != level_chunk_current[0]) {
        class_sounds_stop(0, vars->w4C);
        if (vars->wD8 != 0) {
            class_sounds_stop(0, vars->wD8);
        }
        vars->wA0 = -1;
        class_sounds_stop(1, vars->w4C);
        if (vars->wD8 != 0) {
            class_sounds_stop(1, vars->wD8);
        }
        vars->wA8 = -1;
        vars->wAC = level_chunk_current[0];
    }
    if (level_chunk_current[0] == vars->wE0) {
        sound_owner = vars->wD8;
    } else {
        sound_owner = vars->w4C;
    }
    if (transport_scenery_shown(moby, vars_bytes)) {
        parts_updated = 0;
        if (!sound_slot_active_for_moby(sound_owner, vars->wA8)) {
            if ((*(HeroStateView *)&hero).w25C4 != 0x74) {
                if (vars->a6E0[vars->stop] != 0 ||
                    moby[0x20] == 8 || moby[0x20] == 9 || moby[0x20] == 10 || moby[0x20] == 11 || moby[0x20] == 12) {
                    vars->wA8 = ((s32 (*)(s32, s32, s32))moby_play_sound)(1, 4, sound_owner);
                } else {
                    vars->wA8 = stop_003C3D08(vars->wA8, sound_owner);
                }
            } else {
                vars->wA8 = stop_003C3D08(vars->wA8, sound_owner);
            }
        } else if ((*(HeroStateView *)&hero).w25C4 == 0x74) {
            vars->wA8 = stop_003C3D08(vars->wA8, sound_owner);
        }
        transport_store_base_pose(vars_bytes, (u128_t *)(moby + 0x10), (u128_t *)(moby + 0xF0));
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
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + bob_height * vars->bob_weight;
            *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), bob_tilt_x * vars->bob_weight);
            *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), bob_tilt_y * vars->bob_weight);
        }
        if (vec_distance_squared(moby + 0x10, &vars->q110) > 9.9999994e-11f ||
            angle_between(*(f32 *)(moby + 0xF0), vars->f120) > 1.7453292e-06f ||
            angle_between(*(f32 *)(moby + 0xF4), vars->f124) > 1.7453292e-06f ||
            angle_between(*(f32 *)(moby + 0xF8), vars->f128) > 1.7453292e-06f) {
            transport_update_parts(moby, vars_bytes);
            parts_updated = 1;
        }
        switch (vars->ramp_state) {
        case 0:
            vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
            break;
        case 1:
            if (ship_ramp_open(moby, vars_bytes)) {
                vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
                vars->ramp_state = 2;
            } else if (!sound_slot_active_for_moby(sound_owner, vars->wA0) &&
                       (*(HeroStateView *)&hero).w25C4 != 0x74) {
                vars->wA0 = ((s32 (*)(s32, s32, s32))moby_play_sound)(0, 4, sound_owner);
            }
            break;
        case 2:
            vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
            ship_ramp_open(moby, vars_bytes);
            break;
        case 3:
            if (ship_ramp_close(moby, vars_bytes)) {
                vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
                vars->ramp_state = 0;
            } else if (!sound_slot_active_for_moby(sound_owner, vars->wA0) &&
                       (*(HeroStateView *)&hero).w25C4 != 0x74) {
                vars->wA0 = ((s32 (*)(s32, s32, s32))moby_play_sound)(0, 4, sound_owner);
            }
            break;
        }
        if (!parts_updated) {
            if (fabs_asm(vars->ramp_angle - vars->fF8) > 1.7453292e-06f ||
                fabs_asm(vars->ramp_extension - vars->fFC) > 9.9999997e-06f) {
                transport_update_parts(moby, vars_bytes);
            }
        }
    } else {
        vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
        vars->wA8 = stop_003C3D08(vars->wA8, sound_owner);
    }
    if (transport_scenery_shown(moby, vars_bytes)) {
        switch (moby[0x20]) {
        case 8:
        case 9:
        case 10:
            t = vars->a750[vars->stop];
            if (t < 0) {
                stop_chunk = vars->a6C0[vars->stop];
            } else {
                stop_chunk = t;
            }
            break;
        case 11:
        case 12:
            t = vars->a750[vars->w104];
            if (t < 0) {
                stop_chunk = vars->a6C0[vars->w104];
            } else {
                stop_chunk = t;
            }
            break;
        default:
            stop_chunk = vars->a6C0[vars->stop];
            break;
        }
    } else {
        stop_chunk = -1;
    }
    if (vars->w108 != -1) {
        if (level_current == 9 && level_chunk_current[0] == vars->wE0) {
            transport_squad_show(moby, (TransportSquadOwnerVars *)vars_bytes);
        } else if (vars->b101 != 0 || stop_chunk != level_chunk_current[0] ||
                   (vars->w10C != -1 && !(progress_flags[level_current][vars->w10C] & 0x80))) {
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
    u8 pad0[0x32];
    s16 h32;
    u16 h34;
    u8 pad36[0x98 - 0x36];
    s32 w98;
    u8 pad9C[0xAA - 0x9C];
    s16 hAA;
    u8 padAC[0x100 - 0xAC];
} TransportPartMoby;
typedef struct {
    u8 pad0[0x10];
    s16 h10;
    u8 pad12[0x1C - 0x12];
    u8 b1C;
    u8 pad1D[0x20 - 0x1D];
} TransportSceneryTie;
typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad3C[4];
    TransportPartMoby *m40;
    TransportPartMoby *m44;
    TransportPartMoby *m48;
    TransportPartMoby *m4C;
    TransportPartMoby *m50;
    TransportPartMoby *m54;
    s32 a[6];
    s32 b[4];
    s32 c[4];
    s32 w90;
    s32 w94;
    f32 f98;
    f32 f9C;
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 wAC;
    s32 wB0;
    f32 fB4;
    f32 fB8;
    f32 fBC;
    u8 padC0[0x10];
    s32 wD0;
    s32 wD4;
    TransportPartMoby *mD8;
    TransportPartMoby *mDC;
    u8 padE0[0x14];
    f32 fF4;
    f32 fF8;
    f32 fFC;
    u8 b100;
    u8 b101;
    u8 b102;
    u8 b103;
    u8 pad104[4];
    s32 w108;
    u8 pad10C[4];
    u128_t q110;
    u128_t q120;
    u8 pad130[0x40];
    u8 s170[0x4D];
    u8 b1BD;
    u8 pad1BE[0x670 - 0x1BE];
    u8 s670[0x20];
    u8 s690[0x2C];
    s32 w6BC;
    u8 pad6C0[0x40];
    s32 x700[4];
    u8 pad710[0x10];
    s32 x720[4];
    u8 pad730[0x50];
    s32 x780[4];
    s32 x790[4];
} TransportVars;
extern u16 *moby_groups[];
extern TransportPartMoby *moby_array_003C4C40;
extern s32 moby_group_total;
extern u16 **tie_groups;
extern u8 *tie_bounds;
extern f32 transport_bob_height;
__asm__(".extern D_L01_001DEC54, 4");
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void fill_words(void *, s32, s32);
extern void attachment_set_extra(void *, s32, s32, void *, s32);
extern void ship_set_destination(void *, void *, s32);
extern void transport_store_base_pose(u8 *, u128_t *, u128_t *);
extern void transport_squad_hide(void *, TransportSquadOwnerVars *);
extern void spline_measure_segments(s32, s32);

static __inline__ TransportPartMoby *moby_003C4C40(u16 id)
{
    return moby_array_003C4C40 + (id & 0x7FFF);
}

static __inline__ s32 index_003C4C40(TransportPartMoby *e)
{
    return e - moby_array_003C4C40;
}

/* Initializes the transport: links the mobys of its group by class (hull, parts, ramp, barrier),
   switches on its scenery group, resets the ramp, bob, particles and sounds, and places it at
   its starting stop. */
void transport_init(u8 *moby, TransportVars *vars)
{
    u16 *members;
    s32 i;
    s32 j;

    moby_build_attachment_transforms(moby, vars->s170, 16, vars->w24, vars->w20, -1, 7, 0);
    vars->b1BD = 1;
    fill_words(&vars->m40, 0, 24);
    members = moby_groups[vars->w24];
    while ((vars->w24 & 0xFF) != 0xFF && vars->w24 <= moby_group_total && members != 0 &&
           ((s16)members[-1] >= 0 || members == moby_groups[vars->w24])) {
        TransportPartMoby *member = moby_003C4C40(*members);
        s16 oclass;

        if (member == 0) {
            break;
        }
        member->h32 = 0x80;
        oclass = member->hAA;
        if (oclass == vars->w34) {
            vars->m48 = member;
        } else if (oclass == vars->w90) {
            vars->m40 = member;
        } else if (oclass == vars->w94) {
            vars->m44 = member;
        } else if (oclass != vars->w30) {
            if (oclass == vars->w28) {
                vars->m4C = member;
                attachment_set_extra(vars->s170, 0, index_003C4C40(member), vars->s670, 0x60);
            } else if (oclass == vars->w2C) {
                vars->m50 = member;
                attachment_set_extra(vars->s170, 0, index_003C4C40(member), vars->s690, 0x60);
            } else if (oclass == vars->w38) {
                vars->m54 = member;
                attachment_set_extra(vars->s170, 0, index_003C4C40(member), vars->s690, 0x60);
                member->w98 = 0;
            }
        }
        members++;
    }
    vars->m40->h34 |= 0x41;
    vars->m44->h34 |= 0x41;
    vars->m48->h34 |= 0x41;
    {
        u16 *scenery;

        for (scenery = tie_groups[vars->w20];
             scenery != 0 && ((s16)scenery[-1] >= 0 || scenery == tie_groups[vars->w20]);
             scenery++) {
            TransportSceneryTie *piece = (TransportSceneryTie *)tie_bounds + (*scenery & 0x7FFF);

            if (piece == 0) {
                break;
            }
            piece->b1C = 0x80;
            piece->h10 = 0x7F80;
        }
    }
    if (vars->wD0 != -1) {
        vars->mD8 = moby_array_003C4C40 + vars->wD0;
    }
    if (vars->wD4 != -1) {
        vars->mDC = moby_array_003C4C40 + vars->wD4;
    }
    moby[0x30] = 0xFF;
    vars->b100 = 0;
    vars->wB0 = 0;
    vars->f98 = 0.0f;
    vars->f9C = 0.0f;
    vars->fF8 = 0.0f;
    vars->fFC = 0.0f;
    vars->wA4 = 0;
    vars->wA0 = -1;
    vars->wA8 = -1;
    vars->wAC = -1;
    vars->fB4 = rand_range(-transport_bob_height, transport_bob_height);
    vars->fB8 = rand_range(0.0f, 3.1415927f);
    vars->fBC = rand_range(0.0f, 3.1415927f);
    vars->fF4 = 1.0f;
    for (j = 0; j < 6; j++) {
        vars->a[j] = 0;
    }
    for (j = 0; j < 4; j++) {
        vars->b[j] = 0;
        vars->c[j] = 0;
    }
    qzero(&vars->q110);
    qzero(&vars->q120);
    vars->w6BC = transport_start_stop(moby, (u8 *)vars);
    ship_set_destination(moby, vars, 1);
    transport_store_base_pose((u8 *)vars, (u128_t *)(moby + 0x10), (u128_t *)(moby + 0xF0));
    vars->b102 = 1;
    if (vars->w108 != -1) {
        transport_squad_hide(moby, (TransportSquadOwnerVars *)vars);
    }
    vars->b103 = 0;
    for (i = 0; i < 4; i++) {
        if (vars->x700[i] != -1) {
            spline_measure_segments(vars->x700[i], 0);
        }
        if (vars->x720[i] != -1) {
            spline_measure_segments(vars->x720[i], 0);
        }
        if (vars->x780[i] != -1) {
            spline_measure_segments(vars->x780[i], 0);
        }
        if (vars->x790[i] != -1) {
            spline_measure_segments(vars->x790[i], 0);
        }
    }
}
/* localdecomp:end func_L01_003C4C40 */

/* localdecomp:start func_L01_003C5110 */

extern void moby_update_bounds(u8 *a0);

/* Refreshes each of the transport's five part mobys and saves its position and angles, so the
   next move is measured from here. */
void transport_parts_save_pose(void *moby, u8 *vars) {
    s32 i;
    u8 **parts = (u8 **)(vars + 64);
    for (i = 4; i >= 0; i--) {
        u8 *part = *parts++;
        if (part != 0) {
            u8 *part_vars = *(u8 **)(part + 104);
            moby_update_bounds(part);
            *(u128_t *)(part_vars + 112) = *(u128_t *)(part + 16);
            *(u128_t *)(part_vars + 128) = *(u128_t *)(part + 240);
        }
    }
}
/* localdecomp:end func_L01_003C5110 */

/* localdecomp:start func_L01_003C5188 */
extern void moby_record_motion(void *, void *, void *, void *);

/* Refreshes each of the five part mobys and records its movement since the saved pose in its
   pvars (probably so it carries whoever stands on it), then saves the new pose. */
void transport_parts_track_motion(u8 *moby, u8 *vars) {
    u8 **parts = (u8 **)(vars + 0x40);
    s32 i;

    for (i = 0; i < 5; i++) {
        u8 *part = parts[i];

        if (part != 0) {
            u8 *part_vars = *(u8 **)(part + 0x68);
            u128_t delta;

            moby_update_bounds(part);
            vec_sub_ab(&delta, part + 0x10, part_vars + 0x70);
            moby_record_motion(part_vars + 0x30, &delta, part_vars + 0x80, part + 0xF0);
            *(u128_t *)(part_vars + 0x70) = *(u128_t *)(part + 0x10);
            *(u128_t *)(part_vars + 0x80) = *(u128_t *)(part + 0xF0);
        }
    }
}
/* localdecomp:end func_L01_003C5188 */

/* localdecomp:start func_L01_003C5220 */

extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void moby_attachments_place(u8 *, u8 *);
extern void transport_parts_track_motion(u8 *, u8 *);

/* Rebuilds the transport's matrix, places its attached parts, records the pose and ramp values
   they were built from and updates the parts' motion. */
void transport_update_parts(u8 *moby, u8 *vars) {
    mat3_from_euler_vu0(moby + 192, moby + 240);
    moby_attachments_place(moby, vars + 368);
    *(u128_t *)(vars + 272) = *(u128_t *)(moby + 16);
    *(u128_t *)(vars + 288) = *(u128_t *)(moby + 240);
    *(f32 *)(vars + 248) = *(f32 *)(vars + 1652);
    *(f32 *)(vars + 252) = *(f32 *)(vars + 1704);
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
extern void transport_barrier_off(void *, u8 *);
extern u8 *particle_spawn_on_moby(void *, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

/* Brings the transport out: shows its attachments, sets mode bits 0x41 on its part mobys, turns
   the barrier off, places the parts and spawns any missing engine particles. */
void transport_show(u8 *moby, u8 *vars)
{
    TransportParticleVars *parts_vars = (TransportParticleVars *)vars;
    s32 i;
    u8 *particle;

    attachments_show(vars + 0x170, 128, 1);
    *(u16 *)(*(u8 **)(vars + 0x40) + 0x34) |= 0x41;
    *(u16 *)(*(u8 **)(vars + 0x44) + 0x34) |= 0x41;
    *(u16 *)(*(u8 **)(vars + 0x48) + 0x34) |= 0x41;
    if (*(u8 **)(vars + 0x54)) {
        *(u16 *)(*(u8 **)(vars + 0x54) + 0x34) |= 0x41;
        transport_barrier_off(moby, vars);
    }
    transport_update_parts(moby, vars);
    for (i = 0; i < 6; i++) {
        if (parts_vars->a[i] == 0) {
            particle = particle_spawn_on_moby(&transport_engine_offsets[i], moby, D_L01_001DECFC, -1, 1, -1, 0, -1,
                                  D_L01_001DED00 * 210000.0f, D_L01_001DED04, 1.0f, 0, 0);
            parts_vars->a[i] = (s32)particle;
            if (particle) particle[3] = 0x44;
        }
    }
    for (i = 0; i < 4; i++) {
        if (parts_vars->b[i] == 0) {
            particle = particle_spawn_on_moby(&transport_jet_offsets[i], moby, D_L01_001DED10, -1, 1, -1, 3, -1,
                                  D_L01_001DEDB8[i] * 210000.0f, D_L01_001DED18, 1.0f, 0, 0);
            parts_vars->b[i] = (s32)particle;
            if (particle) particle[3] = 0x44;
        }
        if (parts_vars->c[i] == 0) {
            particle = particle_spawn_on_moby(&transport_jet_offsets[i], moby, D_L01_001DED14, -1, 1, -1, 0, -1,
                                  D_L01_001DEDB8[i] * 210000.0f, D_L01_001DED1C, 1.0f, 0, 0);
            parts_vars->c[i] = (s32)particle;
            if (particle) particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L01_003C5290 */

/* localdecomp:start func_L01_003C54E8 */
extern void transport_barrier_off(void *self, u8 *obj);

extern void attachments_release(void *, s32);
extern void particle_free(s32);

/* Puts the transport away: hides its attachments, turns the barrier off and frees all its
   particles. */
void transport_hide(void *moby, TransportParticleVars *vars) {
    s32 i;

    attachments_release(vars->d, 0);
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
extern u16 **tie_groups;
extern u8 *tie_bounds;
/* Returns whether the first piece of the transport's scenery group has a non-zero byte at +0x1C,
   which is read as the transport being present. */
s32 transport_scenery_shown(void *moby, u8 *vars) {
    u16 *group = tie_groups[*(s32 *)(vars + 0x20)];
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
u8 transport_is_boarded(u8 *moby) {
    return *(*(u8 **)(moby + 0x68) + 0x103);
}
/* localdecomp:end func_L01_003C5600 */

/* localdecomp:start func_L01_003C5610 */
extern void transport_ramp_snap_open(void *, s32);
/* Snaps the transport's ramp fully open. */
void transport_ramp_open_now(void *moby) {
    transport_ramp_snap_open(moby, *(s32 *)((u8 *)moby + 0x68));
}
/* localdecomp:end func_L01_003C5610 */

/* localdecomp:start func_L01_003C5630 */
extern void transport_ramp_reset_shut(void *, s32);
/* Snaps the transport's ramp shut and stops its ramp sound. */
void transport_ramp_shut_now(void *moby) {
    transport_ramp_reset_shut(moby, *(s32 *)((u8 *)moby + 0x68));
}
/* localdecomp:end func_L01_003C5630 */

/* localdecomp:start func_L01_003C5650 */
extern void moby_set_triggered(u8 *o, s32 a);

/* Marks the transport as triggered and as boarded. */
void transport_trigger_board(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    moby_set_triggered(moby, 1);
    vars[259] = 1;
}
/* localdecomp:end func_L01_003C5650 */

/* localdecomp:start func_L01_003C5688 */
/* Sets the transport's boarded flag (pvar +0x103). */
void transport_set_boarded(u8 *moby) {
    (*(u8 **)(moby + 104))[259] = 1;
}
/* localdecomp:end func_L01_003C5688 */

/* localdecomp:start func_L01_003C5698 */
extern s32 level_current;
extern u8 progress_flags[][16];
extern u8 level_progress_flags_copy[1];

/* Returns the stop the transport starts at: the alternate one once the moby's progress flag or
   the level flag at pvar +0x6B4 is set, else the default. */
s32 transport_start_stop(u8 *moby, u8 *vars) {
    s32 flag;
    if ((moby[0xB0] != 0xFF && (progress_flags[level_current][moby[0xB0]] & 0x80)) ||
        ((flag = *(s32 *)(vars + 0x6B4)) != -1 && (level_progress_flags_copy[flag] & 0x80))) {
        return *(s32 *)(vars + 0x6B8);
    }
    return *(s32 *)(vars + 0x6B0);
}
/* localdecomp:end func_L01_003C5698 */

/* localdecomp:start func_L01_003C5710 */

/* Stores the transport's base position and angles, before bobbing, in its pvars. */
void transport_store_base_pose(u8 *vars, u128_3C3E90 *position, u128_3C3E90 *angles) {
    *(u128_3C3E90 *)(vars + 0x00) = *position;
    *(u128_3C3E90 *)(vars + 0x10) = *angles;
}
/* localdecomp:end func_L01_003C5710 */

/* localdecomp:start func_L01_003C5728 */
extern void transport_parts_save_pose(void *a0, u8 *a1);

extern void transport_store_base_pose(u8 *, u128_t *, u128_t *);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void moby_attachments_place(u8 *, u8 *);

/* Moves the transport at once to a position and angles: stores them as its base pose, rebuilds
   its matrix and attached parts and resets the parts' saved poses. */
void transport_teleport(u8 *moby, u8 *vars, u128_t *position, u128_t *angles) {
    transport_store_base_pose(vars, position, angles);
    *(u128_t *)(moby + 16) = *position;
    *(u128_t *)(moby + 240) = *angles;
    mat3_from_euler_vu0(moby + 192, moby + 240);
    moby_attachments_place(moby, vars + 368);
    ((void (*)(u8 *, u8 *))transport_parts_save_pose)(moby, vars);
}
/* localdecomp:end func_L01_003C5728 */

/* localdecomp:start func_L01_003C57B0 */
extern void transport_teleport(u8 *m, u8 *b, u128_t *pos, u128_t *dir);
extern char *level_cuboids_l01;
/* Moves the transport at once to the position and angles of level cuboid i. */
void transport_teleport_to_cuboid(void *moby, void *vars, int cuboid) {
    char *box = level_cuboids_l01 + cuboid * 128;
    ((void (*)(void *, void *, char *, char *))transport_teleport)(moby, vars, box + 48, box + 112);
}
/* localdecomp:end func_L01_003C57B0 */

/* localdecomp:start func_L01_003C57E0 */
extern u8 hero[];
extern s32 point_in_cuboid(u8 *, s32, s32);
extern void moby_set_triggered(u8 *o, s32 a);

/* Marks the transport triggered and boarded while the hero stands on it or is inside its
   boarding cuboid, and clears the trigger otherwise. Skipped while the hero is in states 49, 101
   or 116. */
void transport_boarding_check(u8 *moby, u8 *vars) {
    u8 *ratchet = hero;
    s32 state = *(s32 *)(ratchet + 9668);
    if (state == 116 || state == 49 || state == 101) {
        return;
    }
    if (*(s32 *)(ratchet + 860) == *(s32 *)(vars + 72) ||
        (*(s32 *)(vars + 204) != -1 && point_in_cuboid(ratchet + 128, *(s32 *)(vars + 204), 0) != 0)) {
        moby_set_triggered(moby, 1);
        vars[259] = 1;
    } else {
        moby_set_triggered(moby, 0);
    }
}
/* localdecomp:end func_L01_003C57E0 */

/* localdecomp:start func_L01_003C5888 */
extern u8 hero[];
extern s32 hero_move_to_status(void);
extern void hero_state_stop_or_run(void);
extern s32 transport_hero_aboard(TransportWalkMoby *);
extern s32 moby_is_triggered(TransportWalkMoby *);
/* Ends a scripted hero walk started on the transport once it may: not for walk mode 2, not while
   the hero is still aboard with the barrier on, and only when the float at hero +0x283C is above
   0.9. Clears the walk mode when no walk is running. */
void transport_hero_walk_end(TransportWalkMoby *moby, TransportWalkVars *vars) {
    if (vars->b100 == 0) {
        return;
    }
    if (hero_move_to_status() != 0) {
        if (vars->b100 == 2) {
            return;
        }
        if ((*(HeroStateView *)&hero).w25C4 == 105) {
            return;
        }
        if (moby->b20 == 5 && transport_hero_aboard(moby) != 0) {
            if (vars->p54 == 0) {
                return;
            }
            if (vars->p54->w98 == 0) {
                return;
            }
        }
        if (moby_is_triggered(moby) != 0) {
            return;
        }
        if (!(0.9f < (*(HeroStateView *)&hero).f283C)) {
            return;
        }
        hero_state_stop_or_run();
        vars->b100 = 0;
    } else {
        vars->b100 = 0;
    }
}
/* localdecomp:end func_L01_003C5888 */

/* localdecomp:start func_L01_003C5970 */
extern struct U_3C41F8 moby_array __attribute__((section(".sdata")));
extern s32 level_chunk_current[];
extern u16 *moby_groups[];
extern s32 moby_group_total;
extern void level_chunk_load(s32, s32);
extern void transport_show(u8 *, u8 *);


/* Loads the level chunk of the transport's current stop, brings the transport out and clears
   mode bit 0x80 on every moby of its group. */
void transport_show_at_stop(u8 *moby, u8 *vars) {
    s32 chunk = ((TransportStopChunkList *)vars)->arr[((TransportStopChunkList *)vars)->idx];
    u16 *members;
    u8 *member;

    if (chunk != -1 && chunk != level_chunk_current[0]) {
        level_chunk_load(chunk, 0);
    }
    transport_show(moby, vars);
    members = moby_groups[*(s32 *)(vars + 36)];
    while ((*(s32 *)(vars + 36) & 0xFF) != 255 && *(s32 *)(vars + 36) <= moby_group_total && members != 0 &&
           ((s16)members[-1] >= 0 || members == moby_groups[*(s32 *)(vars + 36)])) {
        member = (*(u8 * *)&moby_array) + ((*members & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        members++;
        *(u16 *)(member + 52) &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_003C5970 */

/* localdecomp:start func_L01_003C5A78 */
extern void transport_show(u8 *, u8 *);

extern u16 *moby_groups[];
extern s32 moby_group_total;
extern struct U_3C41F8 moby_array __attribute__((section(".sdata")));
extern s32 level_chunk_current[];
extern void level_chunk_load(s32 a, s32 b);

/* Loads the level chunk used for flying at stop i (the override if set, else the stop's own),
   brings the transport out and clears mode bit 0x80 on its group. */
void transport_show_for_flight(void *moby, TransportFlightChunks *vars, s32 stop) {
    u16 *members;
    TransportGroupMoby *member;
    s32 flight_chunk = vars->a1872[stop];

    if (flight_chunk == -1) {
        s32 stop_chunk = vars->a1728[stop];
        if (stop_chunk != flight_chunk && stop_chunk != level_chunk_current[0]) {
            level_chunk_load(stop_chunk, 0);
        }
    } else if (flight_chunk != level_chunk_current[0]) {
        level_chunk_load(flight_chunk, 0);
    }
    ((void (*)(void *moby, TransportFlightChunks *vars))transport_show)(moby, vars);
    for (members = moby_groups[vars->id];
         (vars->id & 0xFF) != 0xFF && vars->id <= moby_group_total && members != 0 &&
         ((s16)members[-1] >= 0 || members == moby_groups[vars->id]);
         members++) {
        member = *(TransportGroupMoby **)&moby_array + (members[0] & 0x7FFF);
        if (member == 0) {
            break;
        }
        member->h52 &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_003C5A78 */

/* localdecomp:start func_L01_003C5BA8 */
extern s32 point_in_cuboid(u8 *, s32, s32);
extern s32 level_current;
extern u8 progress_flags[][16];
extern u8 hero_position[];


/* Returns the first stop whose call cuboid holds the hero and whose unlock flag, if any, is set,
   or -1. */
s32 transport_called_stop(s32 unused, u8 *vars) {
    s32 i;
    s32 *flags = (s32 *)(vars + 1856);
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
extern void func_L01_003F5E88(u8 *);
/* Turns the collision of the transport's barrier moby back on. */
void transport_barrier_on(s32 moby, u8 *vars) {
    u8 *barrier = *(u8 **)(vars + 84);
    if (barrier != 0 && *(s32 *)(barrier + 152) == 0) {
        func_L01_003F5E88(barrier);
        *(s32 *)(barrier + 152) = *(s32 *)(*(u8 **)(barrier + 36) + 16);
    }
}
/* localdecomp:end func_L01_003C5C60 */

/* localdecomp:start func_L01_003C5CA8 */
extern void func_L01_003F5EE0(u8 *);

/* Turns the collision of the transport's barrier moby off. */
void transport_barrier_off(void *moby, u8 *vars) {
    u8 *barrier = *(u8 **)(vars + 84);
    if (barrier != 0 && *(s32 *)(barrier + 152) != 0) {
        func_L01_003F5EE0(barrier);
        *(s32 *)(barrier + 152) = 0;
    }
}
/* localdecomp:end func_L01_003C5CA8 */

#include "vu0.h"
/* localdecomp:start func_L01_003C5CE8 */

typedef struct { vu0_q q; } vu0_s_003C5CE8;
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
extern char *level_cuboids_l01;
extern f32 fe_func_0038CED8(void *);
extern f32 fe_func_0038D160(f32, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);

/* Aims the scripted camera during a flight: it stays at the current stop's camera cuboid and
   looks at a point ahead of the transport. */
void transport_camera_update(u8 *moby, u8 *vars) {
    vu0_v4 target;
    vu0_v4 to_target;
    vu0_v4 angles;
    vu0_v4 camera;
    s32 i;
    f32 z;
    char *box;

    fe_func_0038CE20(&target, moby + 0xC0, transport_camera_look_ahead + D_L01_001DECF0 * *(f32 *)(vars + 0xC8));
    z = target.z + transport_camera_look_height;
    vec_add_copy_003C5CE8(&target, moby + 0x10, &camera, camera_transform, &target.z, z);
    vec_sub_ab(&to_target, &target, &camera);
    qzero(&angles);
    angles.y = -fe_func_0038D160(fe_func_0038CED8(&to_target), to_target.z);
    angles.z = fe_func_0038D160(to_target.x, to_target.y);
    camera_scripted_set_angles(0, &angles);
    if ((u8)(moby[0x20] - 11) < 2) {
        box = level_cuboids_l01 + *(s32 *)((*(s32 *)(vars + 0x104) << 2) + vars + 0x760) * 128;
    } else {
        box = level_cuboids_l01 + *(s32 *)((*(s32 *)(vars + 0x6BC) << 2) + vars + 0x760) * 128;
    }
    camera_scripted_set_position(0, box + 0x30);
}
/* localdecomp:end func_L01_003C5CE8 */

/* localdecomp:start func_L01_003C5DF0 */
#include "vu0.h"
__asm__(".extern D_L01_001DEDD0, 8");
extern u8 transport_seat_offset[8];
extern u8 hero_position[];
extern u8 hero[];
/* Holds the hero in the transport's seat: sets his position and facing from the moby, then puts
   him in state 0x31 when the flag is set and 0x74 otherwise. */
void transport_seat_hero(s32 moby_addr, s32 unused, s32 riding) {
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 angle_add(f32, f32);
    extern void hero_change_state(s32, s32);
    vu0_v4 seat, angles;
    u8 *moby = (u8 *)moby_addr;
    u8 *ratchet;
    f32 yaw;
    vec_rotate_by_matrix(&seat, transport_seat_offset, moby + 0xC0);
    {
        vu0_q qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(seat));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
        yaw = *(f32 *)(moby + 0xF8);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(seat) : "j"(qr));
    }
    qzero(&angles);
    angles.z = angle_add(yaw, 3.1415927f);
    *(vu0_q *)hero_position = *(vu0_q *)&seat;
    ratchet = hero_position - 0x80;
    *(vu0_q *)(*(u8 **)(ratchet + 0x25C0) + 0x10) = *(vu0_q *)&seat;
    *(vu0_q *)(ratchet + 0x90) = *(vu0_q *)&angles;
    if (riding) {
        if (*(s32 *)(ratchet + 0x25C4) != 0x31) hero_change_state(0x31, 1);
    } else {
        if (*(s32 *)(ratchet + 0x25C4) != 0x74) hero_change_state(0x74, 1);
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
extern u16 *moby_groups[];
extern s32 moby_group_total;
/* Brings the transport's squad aboard (probably Galactic Rangers): places each living member in
   its slot and makes it, its linked moby and that moby's attachment visible and solid again. */
void transport_squad_show(void *moby, TransportSquadOwnerVars *vars) {
    extern void transport_passenger_slot(void *, s32, u128_t *, f32 *);
    extern void mat3_from_euler_vu0(u8 *, u8 *);
    extern void moby_attach_to_joint(u8 *, u8 *, s32, s32);
    u128_t pos;
    f32 yaw;
    u16 *members;
    u8 *member, *member_vars, *body, *attachment;
    s32 i = 0;
    s32 group;
    members = moby_groups[vars->group];
    while (group = vars->group, (group & 255) != 255 && group <= moby_group_total && members != 0 &&
           ((s16)members[-1] >= 0 || members == moby_groups[group])) {
        member = moby_array_003C5F10 + ((*members & 0x7FFF) << 8);
        if (member == 0) break;
        if (member[0x20] == 254) goto next;
        if (member[0x20] == 253) goto next;
        member_vars = *(u8 **)(member + 0x68);
        *(u16 *)(member + 0x34) &= 0xFFFD;
        transport_passenger_slot(moby, i, &pos, &yaw);
        *(u128_t *)(member + 0x10) = pos;
        *(f32 *)(member + 0xF8) = yaw;
        if (*(s32 *)(member_vars + 0x50) == -1) goto next;
        body = moby_array_003C5F10 + (*(s32 *)(member_vars + 0x50) << 8);
        *(u128_t *)(body + 0x10) = pos;
        *(f32 *)(body + 0xF8) = yaw;
        if (!(*(u16 *)(body + 0x34) & 2) && body[0x31] && !(*(u16 *)(body + 0x34) & 0x80)) goto next;
        attachment = *(u8 **)(*(u8 **)(body + 0x68) + 0x550);
        *(u16 *)(body + 0x34) &= 0xFFBC;
        *(u16 *)(body + 0x34) |= *(u16 *)(*(u8 **)(body + 0x24) + 0x44) & 0x1000;
        { s32 data = *(s32 *)(*(u8 **)(body + 0x24) + 0x10);
        *(u16 *)(body + 0x34) &= 0xFF7F;
        *(s32 *)(body + 0x98) = data; }
        mat3_from_euler_vu0(member + 0xC0, member + 0xF0);
        mat3_from_euler_vu0(body + 0xC0, body + 0xF0);
        if (attachment != 0) {
            *(u16 *)(attachment + 0x34) &= 0xFFBE;
            *(u16 *)(attachment + 0x34) |= *(u16 *)(*(u8 **)(attachment + 0x24) + 0x44) & 0x1000;
            { s32 data = *(s32 *)(*(u8 **)(attachment + 0x24) + 0x10);
            *(u16 *)(attachment + 0x34) &= 0xFF7F;
            *(s32 *)(attachment + 0x98) = data; }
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
extern struct U_3C41F8 moby_array __attribute__((section(".sdata")));
extern u16 *moby_groups[];
extern s32 moby_group_total;
extern void moby_sounds_stop(TransportSquadMoby *m, s32 a1);
/* Takes the transport's squad away: flags each living member, hides its linked moby and
   attachment without collision, and stops their sounds. */
void transport_squad_hide(void *moby, TransportSquadOwnerVars *vars) {
    s16 *members;
    TransportSquadMoby *member;
    TransportSquadMoby *body;
    TransportSquadMoby *attachment;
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
        if (member->flags & 2) {
            goto next;
        }
        if (member->vars->link == -1) {
            goto next;
        }
        body = &(*(TransportSquadMoby * *)&moby_array)[member->vars->link];
        attachment = body->vars->child;
        member->flags |= 2;
        body->f98 = 0;
        body->flags = (body->flags | 0x43) & ~0x1000;
        moby_sounds_stop(body, 1);
        if (attachment != 0) {
            attachment->f98 = 0;
            attachment->flags = (attachment->flags | 0x41) & ~0x1000;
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
    u8 p0[0x170];
    s32 x170;
    s32 x174;
    u8 p178[8];
    s32 x180;
} V_003C6288;

extern f32 angle_add(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_teleport(void *, void *, s32, s32);
__asm__(".extern D_L01_001DEDD0, 8");
extern u8 transport_seat_offset[8];
extern u8 hero[];

/* Shows the transport at its current stop and teleports the hero to its seat, facing back, in
   state 0x74. */
void transport_teleport_hero_to_seat(u8 *moby) {
    vu0_v4 seat;
    vu0_v4 angles;

    transport_show_at_stop(moby, *(u8 **)(moby + 0x68));
    vec_rotate_by_matrix(&seat, transport_seat_offset, moby + 0xC0);
    vec_add_ba(&seat, &seat, moby + 0x10);
    qzero(&angles);
    angles.z = angle_add(*(f32 *)(moby + 0xF8), 3.1415927f);
    (*(V_003C6288 *)&hero).x170 = 0;
    (*(V_003C6288 *)&hero).x174 = 0;
    (*(V_003C6288 *)&hero).x180 = 0;
    hero_teleport(&seat, &angles, 0x74, 1);
}
/* localdecomp:end func_L01_003C6288 */

/* localdecomp:start func_L01_003C6318 */
extern void vec_set_length(void *, void *, f32);

/* Writes the flat unit vector pointing out of the transport's back (the opposite of its forward
   row). */
void transport_back_direction(u8 *moby, f32 *direction) {
    vec_neg(direction, moby + 0xC0);
    direction[2] = 0.0f;
    vec_set_length(direction, direction, 1.0f);
}
/* localdecomp:end func_L01_003C6318 */

/* localdecomp:start func_L01_003C6350 */
extern f32 angle_add(f32, f32);

/* Writes the angles facing the opposite way to the transport. */
void transport_back_angles(u8 *moby, u8 *angles) {
    qzero(angles);
    *(f32 *)(angles + 8) = angle_add(*(f32 *)(moby + 0xF8), 3.1415927f);
}
/* localdecomp:end func_L01_003C6350 */

/* localdecomp:start func_L01_003C6390 */
#include "vu0.h"
extern u8 D_L01_001DEDE0[8];
__asm__(".extern D_L01_001DEDE0, 8");
/* Writes the world position of the point at offset D_L01_001DEDE0 in the transport's frame. */
void func_L01_003C6390(u8 *moby, void *point) {
    extern void vec_rotate_by_matrix(void *, void *, void *);
    vec_rotate_by_matrix(point, D_L01_001DEDE0, moby+0xC0);
    vec_add_ba(point,point,moby+0x10);
}
/* localdecomp:end func_L01_003C6390 */

/* localdecomp:start func_L01_003C63E0 */
#include "vu0.h"
extern s32 level_chunk_current[];
extern char *level_cuboids_l01;
extern u8 transport_exit_offset_back[8];
extern u8 transport_exit_offset_front[8];
extern f32 D_L01_001DEE20;
extern u8 hero_intended_velocity[];
__asm__(".extern D_L01_001E0100, 4");
__asm__(".extern D_L01_001DEE10, 8");
__asm__(".extern D_L01_001DEDF0, 8");
__asm__(".extern D_L01_001DEE20, 4");
/* Shows the transport at its current stop and teleports the hero to it: to a set cuboid in the
   alternate chunk, otherwise to an offset beside the moby chosen by the flag. */
void transport_teleport_hero_beside(u8 *moby,s32 face_back) {
    extern void transport_show_at_stop(u8 *,u8 *);
    extern void vec_rotate_by_matrix(void *,void *,void *);
    extern f32 angle_add(f32,f32);
    extern void zero_qwords(void *,s32);
    extern void hero_teleport(void *,void *,s32,s32);
    vu0_v4 position,angles;
    u8 *vars=*(u8 **)(moby+0x68);
    transport_show_at_stop(moby,vars);
    if(level_chunk_current[0]==*(s32 *)(vars+0xE0) && *(s32 *)(vars+0xE4)!=-1) {
        char *box=level_cuboids_l01+(*(s32 *)(vars+0xE4)<<7);
        *(vu0_q *)&position=*(vu0_q *)(box+0x30);
        *(vu0_q *)&angles=*(vu0_q *)(box+0x70);
    } else {
        if(face_back)vec_rotate_by_matrix(&position,transport_exit_offset_back,moby+0xC0);
        else vec_rotate_by_matrix(&position,transport_exit_offset_front,moby+0xC0);
        vec_add_ab(&position,&position,moby+0x10);
        qzero(&angles);
        if(face_back)angles.z=angle_add(*(f32 *)(moby+0xF8),D_L01_001DEE20);
        else angles.z=*(f32 *)(moby+0xF8);
    }
    zero_qwords(hero_intended_velocity,0xA0);
    hero_teleport(&position,&angles,0x74,1);
}
/* localdecomp:end func_L01_003C63E0 */
