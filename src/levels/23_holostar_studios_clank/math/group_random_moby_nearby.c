#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/math/group_random_moby_nearby.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_system.h"
#include "structs/effects_types.h"
#include "structs/math_types.h"
#include "structs/cuboid.h"
#include "structs/enemy.h"
typedef struct {
    /* 0x00 */ s32 tie_group;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 path[0x10];
} Vars;
typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ s16 count;
    /* 0x14 */ u8 pad14[0xC];
    /* 0x20 */ s32 *ids;
    /* 0x24 */ u8 pad24[0xC];
} HolostarBossArea;
typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x318];
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ u8 pad38C[4];
    /* 0x390 */ u32 state;
    /* 0x394 */ u8 pad394[4];
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ u8 pad39C[4];
    /* 0x3A0 */ s32 unk_3A0[12];
} Vars_3B44F8;
typedef struct {
    /* 0x000 */ u8 pad0[0x2B0];
    /* 0x2B0 */ s32 unk_2B0;
} HolostarWaveEnemyVars;
typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ vu0_v4 home;
    /* 0x20 */ u8 path[0x10];
} ArcPropVars;
typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 pad34[0x160 - 0x34];
    /* 0x160 */ u8 hit_block[0xC0];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 pad236[0x2C0 - 0x236];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad2C8[4];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 pad2D0[0x2E0 - 0x2D0];
    /* 0x2E0 */ s32 path_index;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ s32 counter;
    /* 0x2EC */ f32 unk_2EC;
    /* 0x2F0 */ u8 pad2F0[0x300 - 0x2F0];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ u8 pad308[0x320 - 0x308];
    /* 0x320 */ vu0_v4 pos;
    /* 0x330 */ vu0_v4 unk_330;
} Vars_3B57B8;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ Enemy1be3Class *cls;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 pad36[0xC];
    /* 0x42 */ u8 prev_seq;
    /* 0x43 */ u8 cur_seq;
    /* 0x44 */ u8 pad44[4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 pad4C[0x14];
    /* 0x60 */ u8 anim_flags;
    /* 0x61 */ u8 pad61[7];
    /* 0x68 */ Vars_3B57B8 *vars;
    /* 0x6C */ u8 pad6C[0x29];
    /* 0x95 */ u8 state2;
    /* 0x96 */ u8 pad96[2];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 pad9C[0x20];
    /* 0xBC */ u8 class_byte;
    /* 0xBD */ u8 padBD[0x3B];
    /* 0xF8 */ f32 angle;
} Enemy1be3Moby;

/* localdecomp:start func_L23_003B3BB8 */
extern f32 holostar_boss_max_speeds[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE2E8, 4");
extern f32 holostar_boss_accelerations[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE2F8, 4");
extern f32 holostar_boss_turn_speeds[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE308, 4");
extern f32 holostar_boss_turn_accelerations[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE318, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 approach_eased(f32 *, void *, f32, f32, f32, f32);
extern s32 holostar_boss_pick_path_goal(struct Moby *, s32, f32 *, void *, void *, s32);
extern void walker_step(void *, void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 dist2_xy(void *a, void *b);
extern void walker_step_in_place_yaw(void *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 vec_length(f32 *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_approach(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);

/* Moves the boss towards target in one of four movement modes, facing yaw. Mode 3 flies with a
   slowly changing height and routes around obstacles along a path; the other modes walk on the
   ground. Mode 0 turns in place. */
void holostar_boss_move(struct Moby *moby, vu0_v4 *target, s32 move_mode, f32 yaw)
{
    HolostarBossMoveVars *pvars = moby->pvar;
    vu0_v4 goal;
    f32 speed_xy;

    pvars->unk_300 = move_mode;
    walker_set_params(moby, holostar_boss_accelerations[move_mode], holostar_boss_max_speeds[move_mode], holostar_boss_turn_accelerations[move_mode], holostar_boss_turn_speeds[move_mode]);
    if (pvars->unk_300 == 3) {
        pvars->walker.flags |= 0x514;
        pvars->walker.step_up = 20.0f;
        pvars->walker.gravity = 0.0f;
        pvars->walker.step_down = 20.0f;
        pvars->walker.max_slope = 1.5707964f;
        pvars->vel_x -= 0.00392f;
        approach_eased(&pvars->pos_x, &pvars->vel_x, pvars->target, 0.008f, 0.008f, 0.40000004f);
        target->z = pvars->unk_378 + pvars->pos_x;
    } else {
        pvars->walker.flags &= ~0x514;
        pvars->walker.gravity = 0.00392f;
        pvars->walker.step_up = 1.5f;
        pvars->walker.step_down = 1.5f;
        pvars->walker.max_slope = 1.3962634f;
    }
    goal = *target;
    if (pvars->unk_300 == 3) {
        holostar_boss_pick_path_goal(moby, pvars->path_index, &goal, pvars->saved_goal, pvars->saved_node, 0);
        walker_step(moby, &goal, yaw);
        walker_turn_towards(moby, yaw);
    } else {
        if (move_mode == 0 || dist2_xy(&moby->position, target) < pvars->walker.stop_distance * pvars->walker.stop_distance) {
            walker_step_in_place_yaw(moby, yaw);
        } else {
            walker_step_facing_point(moby, &goal);
        }
        if (0.0f < pvars->walker.velocity.z) {
            pvars->walker.velocity.z = 0.0f;
        }
        moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        speed_xy = vec_length(&pvars->walker.velocity.x);
        if (holostar_boss_max_speeds[pvars->unk_300] < speed_xy) {
            vec_scale(&pvars->walker.velocity.x, &pvars->walker.velocity.x, holostar_boss_max_speeds[pvars->unk_300] / speed_xy);
        }
    }
    if (move_mode == 3) {
        if (pvars->unk_334 != 0) {
            angle_approach((u8 *)&*(s32 *)&moby->rotation.y, (u8 *)&pvars->rate, pvars->goal, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        } else {
            angle_approach((u8 *)&*(s32 *)&moby->rotation.y, (u8 *)&pvars->rate, 0.0f, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
    } else {
        pvars->rate = 0;
        *(s32 *)&moby->rotation.y = 0;
    }
}
/* localdecomp:end func_L23_003B3BB8 */

/* localdecomp:start func_L23_003B3EA8 */
#include "common.h"
#include "vu0.h"
extern struct AreaTable *area_table;
__asm__(".extern D_L23_001DED4C, 16");
extern Cuboid *cuboid_array_holostar;
__asm__(".extern D_L23_001DF240, 16");
extern f32 dist2_xy(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern int point_in_cuboid(void *, int, int);

/* Picks where to head on the way to goal. If the straight line is clear (not tested when flag is
   set), keeps it and remembers it; otherwise replaces it with the reachable node of the path
   closest to it. Returns 0 only when there is no such node and the remembered point is within 1
   unit. */
s32 holostar_boss_pick_path_goal(struct Moby *moby, s32 path_index, f32 *goal, void *saved_goal, void *saved_node, s32 flag)
{
    vu0_v4 *last_goal = saved_goal;
    s32 *current_node = saved_node;
    HolostarBossArea *path;
    vu0_v4 pos;
    vu0_v4 tgt;
    vu0_v4 dir;
    f32 dist_sq;
    f32 node_dist_sq;
    f32 best_dist_sq;
    s32 best;
    s32 i;
    s32 node_id;
    Cuboid *node;

    if (path_index >= 0 && path_index < area_table->count) {
    path = &((HolostarBossArea *)&area_table->paths)[path_index];
    pos = *(vu0_v4 *)&moby->position;
    tgt = *(vu0_v4 *)goal;
    dist_sq = dist2_xy(&pos, &tgt);
    vec_sub_ab(&dir, &tgt, &pos);
    vec_scale(&dir, &dir, sqrt_asm(dist_sq));
    if (flag == 0 && coll_line(&pos, &tgt, 2, moby, 0) == 0) {
        *current_node = -1;
        *last_goal = *(vu0_v4 *)goal;
        return 1;
    }
    best_dist_sq = dist_sq * 10.0f;
    best = -1;
    for (i = 0; i < path->count; i++) {
        node_id = path->ids[i];
        node = &cuboid_array_holostar[node_id];
        if (node_id == *current_node)
            continue;
        if (point_in_cuboid(&pos, node_id, 0) != 0) {
            *current_node = path->ids[i];
            continue;
        }
        node_dist_sq = dist2_xy(&tgt, &node->position);
        if (best_dist_sq < node_dist_sq)
            continue;
        if (coll_line(&pos, &node->position, 0, moby, 0) != 0)
            continue;
        best_dist_sq = node_dist_sq;
        best = i;
    }
    if (best < 0) {
        if (dist2_xy(goal, last_goal) > 1.0f)
            *(vu0_v4 *)goal = *last_goal;
        else
            return 0;
    } else {
        *(vu0_v4 *)goal = cuboid_array_holostar[path->ids[best]].position;
    }
    }
    return 1;
}
/* localdecomp:end func_L23_003B3EA8 */

/* localdecomp:start func_L23_003B4108 */
__asm__(".extern D_L23_001DED4C, 16");
extern struct CollResult coll_hit_result;
__asm__(".extern D_L23_001E8780, 16");
#include "structs/hero.h"
extern struct Hero hero_3B4108;
__asm__(".extern D_001A4BE0_3B4108, 16");
extern vu0_v4 hero_position;
__asm__(".extern D_001A4C60, 16");

typedef struct {
    /* 0x000 */ u8 pad_00[0x390];
    /* 0x390 */ s32 unk_390;
} HolostarBossResetStageVarsView;


/* Chooses a point to move to: the path node within max_dist of from, more than min_hero_dist
   from the hero and visible from the hero, nearest to from. If none qualifies, tries the ground
   at and around the moby instead. Writes the result to out, leaving it unchanged if everything
   fails. */
void holostar_boss_pick_point_off_hero(vu0_v4 *out, struct Moby *moby, s32 path_index, vu0_v4 from, f32 min_hero_dist, f32 max_dist)
{
    struct HolostarBossPickPointOffHeroVars *pvars = moby->pvar;
    HolostarBossArea *path = &((HolostarBossArea *)&area_table->paths)[path_index];
    Cuboid *node;
    vu0_v4 a;
    vu0_v4 b;
    f32 min_hero_dist_sq = min_hero_dist * min_hero_dist;
    f32 max_dist_sq = max_dist * max_dist;
    f32 best_dist_sq = max_dist_sq * 4.0f;
    f32 dist_sq;
    f32 hero_dist_sq;
    s32 best = -1;
    s32 i;

    for (i = 0; i < path->count; i++) {
        node = &cuboid_array_holostar[path->ids[i]];
        dist_sq = dist2_xy(&from, &node->position);
        hero_dist_sq = dist2_xy(&hero_position, &node->position);
        if (dist_sq < max_dist_sq && min_hero_dist_sq < hero_dist_sq && dist_sq < best_dist_sq) {
            a = hero_position;
            a.z = pvars->unk_378 + 2.0f;
            b = node->position;
            b.z = pvars->unk_378 + 2.0f;
            if (coll_line(&a, &b, 0, hero_3B4108.body_moby, 0) == 0) {
                best_dist_sq = dist_sq;
                best = path->ids[i];
            }
        }
    }
    if (best >= 0) {
        *out = cuboid_array_holostar[best].position;
        return;
    }
    a = *(vu0_v4 *)&moby->position;
    a.z = 0.0f;
    if (coll_line(&moby->position, &a, 0, moby, 0) != 0 && fabsf(coll_hit_result.pos.z - pvars->unk_378) < 0.5f) {
        *out = coll_hit_result.pos;
        return;
    }
    a.x += 10.0f;
    if (coll_line(&moby->position, &a, 0, moby, 0) != 0 && fabsf(coll_hit_result.pos.z - pvars->unk_378) < 0.5f) {
        *out = coll_hit_result.pos;
        return;
    }
    a.x -= 20.0f;
    if (coll_line(&moby->position, &a, 0, moby, 0) != 0 && fabsf(coll_hit_result.pos.z - pvars->unk_378) < 0.5f) {
        *out = coll_hit_result.pos;
        return;
    }
    a.x += 10.0f;
    a.y += 10.0f;
    if (coll_line(&moby->position, &a, 0, moby, 0) != 0 && fabsf(coll_hit_result.pos.z - pvars->unk_378) < 0.5f) {
        *out = coll_hit_result.pos;
        return;
    }
    a.y -= 20.0f;
    if (coll_line(&moby->position, &a, 0, moby, 0) != 0 && fabsf(coll_hit_result.pos.z - pvars->unk_378) < 0.5f)
        *out = coll_hit_result.pos;
}
/* localdecomp:end func_L23_003B4108 */

/* localdecomp:start func_L23_003B44E8 */
/* Resets the moby's fight stage (pvars+0x390) to 0. */
void holostar_boss_reset_stage(struct Moby *moby) {
    ((HolostarBossResetStageVarsView *)moby->pvar)->unk_390 = 0;
}
/* localdecomp:end func_L23_003B44E8 */

/* localdecomp:start func_L23_003B44F8 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L23_001DF15C, 16");
extern s32 moby_group_count_holostar;
__asm__(".extern D_L23_001DF198, 16");
extern s32 holostar_boss_forced_stage;
__asm__(".extern D_L23_001DE2DC, 4");
extern s32 holostar_boss_skip_stage_request;
__asm__(".extern D_L23_001DE2E0, 4");
extern void moby_set_state(void *, s32, s32);
extern void enemy_wave_set(s32, s32, f32);
extern void moby_group_wake(s32);

/* Advances the boss fight by one stage when the current stage's condition is met: health falling
   below a fraction of the maximum, or the stage's enemy group being wiped out. Each new stage
   changes the boss's state and wakes another group. */
void holostar_boss_advance_stage(struct Moby *moby)
{
    Vars_3B44F8 *pvars = moby->pvar;
    u8 advance = 0;
    u16 *entry;
    struct Moby *enemy;
    f32 health_fraction;
    s32 stage;

    if (pvars->state < 12) {
        pvars->unk_388 = 0;
        if (pvars->unk_3A0[pvars->state] >= 0) {
            entry = moby_groups[pvars->unk_3A0[pvars->state]];
            while ((pvars->unk_3A0[pvars->state] & 0xFF) != 0xFF && pvars->unk_3A0[pvars->state] <= moby_group_count_holostar && entry != 0 &&
                   ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->unk_3A0[pvars->state]])) {
                enemy = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
                if (enemy == 0) {
                    break;
                }
                if (enemy->state != 0xFE) {
                    if (enemy->state != 0xFD) {
                        pvars->unk_388 += 1 + (*(HolostarWaveEnemyVars **)&enemy->pvar)->unk_2B0;
                    }
                }
                entry++;
            }
        }
        health_fraction = pvars->damage.health / (f32)pvars->damage.max_health;
        switch (pvars->state) {
        case 0:
            advance = 1;
            break;
        case 1:
            advance = health_fraction < 0.85f;
            break;
        case 2:
            advance = health_fraction < 0.65f;
            break;
        case 3:
        case 4:
            advance = pvars->unk_388 < 1;
            break;
        case 5:
            advance = health_fraction < 0.6f;
            break;
        case 6:
            advance = health_fraction < 0.35f;
            break;
        case 7:
            advance = health_fraction <= 0.0f;
            break;
        }
    }
    if (holostar_boss_skip_stage_request != 0) {
        holostar_boss_skip_stage_request = 0;
        holostar_boss_forced_stage = pvars->state + 1;
    }
    if (holostar_boss_forced_stage > 0) {
        pvars->state = holostar_boss_forced_stage - 1;
        advance = 1;
        holostar_boss_forced_stage = -1;
    }
    if (advance != 0) {
        stage = pvars->state;
        pvars->state = stage + 1;
        switch (stage) {
        case 0:
            moby_set_state(moby, 7, 3);
            enemy_wave_set(0, 0, 1.0f);
            moby_group_wake(pvars->unk_3A0[pvars->state]);
            break;
        case 1:
            moby_set_state(moby, 7, 3);
            enemy_wave_set(-1, 6, 1.0f);
            moby_group_wake(pvars->unk_3A0[pvars->state]);
            break;
        case 2:
            moby_set_state(moby, 2, 2);
            enemy_wave_set(-1, 6, 1.0f);
            moby_group_wake(pvars->unk_3A0[pvars->state]);
            break;
        case 3:
            moby_set_state(moby, 2, 2);
            enemy_wave_set(-1, 6, 1.5f);
            moby_group_wake(pvars->unk_3A0[pvars->state]);
            break;
        case 4:
            moby_set_state(moby, 7, 3);
            enemy_wave_set(0, 0, 1.0f);
            moby_group_wake(pvars->unk_3A0[pvars->state]);
            pvars->unk_398 = 1;
            break;
        case 5:
            moby_set_state(moby, 7, 3);
            enemy_wave_set(0, 0, 1.0f);
            moby_group_wake(pvars->unk_3A0[pvars->state]);
            pvars->unk_398 = 1;
            break;
        case 6:
            moby_set_state(moby, 7, 3);
            enemy_wave_set(-1, 8, 1.5f);
            moby_group_wake(pvars->unk_3A0[pvars->state]);
            pvars->unk_398 = 1;
            break;
        case 7:
            break;
        }
    }
}
/* localdecomp:end func_L23_003B44F8 */

/* localdecomp:start func_L23_003B48D0 */
#include "vu0.h"
extern f32 holostar_boss_sight_height;
__asm__(".extern D_L23_001DE32C, 4");
extern u8 hero_pickup_point[];
extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Draws debug lines from the boss: to the hero (colored by whether it has line of sight), to its
   movement goal, to its aim point, and along its knockback direction. */
void holostar_boss_debug_lines_draw(struct Moby *moby)
{
    struct HolostarBossDebugLinesVars *pvars = moby->pvar;
    vu0_v4 from;
    vu0_v4 to;
    u32 sight_color;
    u32 clear_color;

    from = moby->position;
    *(vu0_q *)&to = *(vu0_q *)hero_pickup_point;
    from.z += holostar_boss_sight_height;
    clear_color = 0x60008000;
    sight_color = (pvars->unk_184 == 1) ? clear_color : 0x60000080;
    fx_beam(&from, &to, 0x16, 1, clear_color, clear_color,
                      sight_color, sight_color, 0.1f, 1.0f, 0.0f);
    from = moby->position;
    to = pvars->unk_360;
    fx_beam(&from, &to, 0x16, 1, 0x60006060, 0x60006060, 0x60006060, 0x60006060, 0.1f, 1.0f, 0.0f);
    from = moby->position;
    to = pvars->unk_170;
    fx_beam(&from, &to, 0x16, 1, 0x60800000, 0x60800000, 0x60800000, 0x60800000, 0.1f, 1.0f, 0.0f);
    from = moby->position;
    from.z += 1.0f;
    to.x = fast_cos(pvars->angle) * pvars->unk_380;
    to.y = fast_sin(pvars->angle) * pvars->unk_380;
    to.z = 0.0f;
    vec_add_ab(&to, &to, &from);
    fx_beam(&from, &to, 0x16, 1, 0x60000080, 0x60000080, 0x60000080, 0x60000080, 0.1f, 1.0f, 0.0f);
}
/* localdecomp:end func_L23_003B48D0 */

/* localdecomp:start func_L23_003B4AD0 */
#include "vu0.h"
extern struct Moby *arc_prop_arc_controller;
__asm__(".extern D_L23_001DE410, 4");
extern s32 shake_duration_holostar;
extern s32 arc_prop_center_offset;
__asm__(".extern D_L23_001DE400, 4");
extern s32 arc_prop_smoke_offset;
__asm__(".extern D_L23_001DE3F0, 4");
extern u16 **scenery_groups_holostar;
extern u8 *scenery_instances_holostar;
void arc_prop_arc_update(void);
void arc_prop_init(struct Moby *o);
void arc_prop_diamond_draw(struct Moby *obj);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_attachments_place(void *, void *);
extern void particle_spawn_three_phase(void *, void *, void *, u32, u32, s32, s32, s32, s32);
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void *, void *);

/* Updates a destructible object (class 0x1D21) tied to a scenery instance. State 1 takes damage;
   state 2 shakes and sheds particles; state 3 explodes and sets flag 4 on the group's instances.
   The first such object also drives the electric arcs between them. */
void arc_prop_update(struct Moby *self)
{
    ArcPropVars *pvars = self->pvar;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    struct MobyHit *hit;
    f32 damage;
    f32 shake_angle;
    f32 shake_amount;
    s32 i;
    u16 *p;
    u8 *e;

    if (pvars->id < 0)
        return;
    if (arc_prop_arc_controller == self)
        arc_prop_arc_update();
    switch (self->state) {
    case 0:
        arc_prop_init(self);
        break;
    case 1:
        hit = damage_queue_get(self, -1, 0);
        if (hit != 0) {
            damage = hit->damage;
            if (3.0f < damage) {
                if (40.0f < damage)
                    moby_set_state(self, 3, -1);
                else
                    moby_set_state(self, 2, -1);
            }
            self->hit = 0xFF;
        }
        break;
    case 2:
        shake_angle = rand_range(-3.1415927f, 3.1415927f);
        shake_amount = (f32)self->state_time / (f32)shake_duration_holostar;
        d.x = (pvars->home.x - self->position.x) + shake_amount * 0.120000005f * fast_cos(shake_angle);
        d.y = (pvars->home.y - self->position.y) + shake_amount * 0.120000005f * fast_sin(shake_angle);
        d.z = 0.0f;
        d.w = 1.0f;
        vec_add_ab(&self->position, &self->position, &d);
        moby_attachments_place(self, pvars->path);
        for (i = 4; i >= 0; i--) {
            f32 th;
            vec_scale(&a, &arc_prop_smoke_offset, self->scale / ((ArcPropClass *)self->pclass)->unk_24);
            vec_add_ab(&a, &a, &self->position);
            th = rand_range(-3.1415927f, 3.1415927f);
            b.x = fast_cos(th) * 0.32000002f;
            b.y = fast_sin(th) * 0.32000002f;
            b.z = 0.040000003f;
            vec_add_ab(&b, &b, &d);
            b.w = 1.0f;
            vec_scale(&c, &b, 0.25f);
            c.w = 2.0f;
            particle_spawn_three_phase(&a, &b, &c, 0x60807070, 0x40706060, 0xC, 8, 8, -1);
        }
        if (self->state_time >= 0x33)
            moby_set_state(self, 3, -1);
        break;
    case 3:
        if (moby_state_entered((u8 *)self) != 0) {
            self->mode_flags |= 0x41;
            self->collision = 0;
            self->rotation.z = rand_range(-3.1415927f, 3.1415927f);
            self->position.z = raycast_down_height_front(&self->position, 0, 0, 0.5f);
            moby_play_sound(0, 0, self);
            p = scenery_groups_holostar[pvars->id];
            while (p != 0 && ((s16)p[-1] >= 0 || p == scenery_groups_holostar[pvars->id])) {
                e = scenery_instances_holostar + ((*p & 0x7FFF) << 5);
                if (e == 0)
                    break;
                e[0x1E] |= 4;
                p++;
            }
            vec_scale(&d, &arc_prop_center_offset, self->scale * 0.5f / ((ArcPropClass *)self->pclass)->unk_24);
            vec_add_ab(&d, &d, &self->position);
            explosion_spawn((u8 *)&d, 1, 0xE, 0x14, 0xC, 0xA, 0x14, 8, 7.0f, 10.0f, 1.5f, 5.0f,
                              1, 1, 1, 1, 1, 1, 0x1130007, 0, 0x688EF7, 0x6363F7, 0x7000FFFF, 0x7000FFFF, 0x8FAF, 0x70303280, 0x7F004020, 0x2800FFFF, 0x3064FF, 0);
        }
        draw_callback2_add(arc_prop_diamond_draw, self);
        break;
    }
    self->state_time++;
}
/* localdecomp:end func_L23_003B4AD0 */

/* localdecomp:start func_L23_003B5068 */
extern u8 *scenery_matrices_holostar;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *scenery_instances_holostar_3B5068;
__asm__(".extern D_L23_001E0014_3B5068, 4");
extern s16 scenery_class_ids_holostar[];
__asm__(".extern D_L23_001DE410, 4");
extern s32 falling_scenery_next_hit_frame;
__asm__(".extern D_L23_001DE134, 4");
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} GroupRandomMobyNearbyInstanceMatrix;


/* Sets up the destructible object: moves it onto the class 0x1D21 scenery instance of its group,
   takes its size, attaches its parts and enters state 1. The first one to run becomes the arc
   controller. */
void arc_prop_init(struct Moby *moby)
{
    Vars *pvars = moby->pvar;
    u16 *entry;
    u8 *matrix;
    u8 *instance_matrix = 0;

    entry = scenery_groups_holostar[pvars->tie_group];
    while (entry != 0 && ((s16)entry[-1] >= 0 || entry == scenery_groups_holostar[pvars->tie_group])) {
        matrix = scenery_matrices_holostar + ((*entry & 0x7FFF) << 6);
        if (matrix == 0)
            break;
        if (scenery_class_ids_holostar[(scenery_instances_holostar_3B5068 + ((*entry & 0x7FFF) << 5))[0x1D]] == 0x1D21) {
            instance_matrix = matrix;
            break;
        }
        entry++;
    }
    *(vu0_q *)&moby->position = ((GroupRandomMobyNearbyInstanceMatrix *)instance_matrix)->unk_30;
    moby->scale *= vec_length((f32 *)(instance_matrix + 0x20));
    moby->mode_flags |= 0x41;
    if (arc_prop_arc_controller == 0)
        arc_prop_arc_controller = moby;
    pvars->pos = *(vu0_q *)&moby->position;
    falling_scenery_next_hit_frame = 0;
    moby_build_attachment_transforms(moby, pvars->path, 0x10, -1, pvars->tie_group, -1, 7, 0);
    moby->mode_flags |= 0x41;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L23_003B5068 */

/* localdecomp:start func_L23_003B51C0 */
__asm__(".extern D_L23_001DF15C, 16");
extern s32 rand_int(s32 a, s32 b);

/* Returns a random moby from the given moby's group that is in a state below 3, is not skip and
   whose squared horizontal distance from it is under max_dist_sq; 0 if there is none. */
u8 *group_random_moby_nearby(struct Moby *moby, u8 *skip, f32 max_dist_sq) {
    u8 *candidates[64];
    s32 count = 0;
    u16 *entry;
    u8 *other;
    if (moby == 0)
        return 0;
    {
        entry = moby_groups[moby->group];
        while (moby->group != 0xFF && moby->group <= moby_group_count_holostar && entry != 0 &&
               ((s16)entry[-1] >= 0 || entry == moby_groups[moby->group])) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (count < 0x40 && other != skip && other[0x20] < 3 && dist2_xy(&moby->position, other + 0x10) < max_dist_sq) {
                candidates[count++] = other;
            }
            entry++;
        }
    }
    if (count > 0)
        return candidates[rand_int(0, count - 1)];
    return 0;
}
/* localdecomp:end func_L23_003B51C0 */

/* localdecomp:start func_L23_003B5318 */
__asm__(".extern D_L23_001DE3B0, 4");
__asm__(".extern D_L23_001DE400, 4");
__asm__(".extern D_L23_001DE414, 4");
__asm__(".extern D_L23_001DE418, 8");
extern s32 arc_prop_arc_settings;
extern s32 arc_prop_arc_timer;
extern u8 *arc_prop_arc_targets[2];
extern struct ArcPropArcCurve arc_prop_arc_curve;
extern s32 timer_tick(void *);
extern s32 rand_below(s32);
extern void fx_curve_wobble_init(void *, void *);


void arc_prop_arc_draw(void);

/* Every 8 frames picks a new pair of nearby objects for the electric arc (usually continuing
   from the last end point) and sets up its curve and colors. While there is a pair, queues the
   arc's draw callback. */
void arc_prop_arc_update(void)
{
    timer_tick(&arc_prop_arc_timer);
    if (arc_prop_arc_timer <= 0) {
        arc_prop_arc_targets[0] = arc_prop_arc_targets[1];
        if (arc_prop_arc_targets[1] == 0 || rand_below(10) == 0)
            arc_prop_arc_targets[0] = group_random_moby_nearby(arc_prop_arc_controller, 0, 1000000.0f);
        arc_prop_arc_targets[1] = group_random_moby_nearby(arc_prop_arc_targets[0], arc_prop_arc_targets[0], 16.0f);
        if (arc_prop_arc_targets[0] != 0 && arc_prop_arc_targets[1] != 0) {
            fx_curve_wobble_init(&arc_prop_arc_curve, &arc_prop_arc_settings);
            arc_prop_arc_curve.color0 = 0x606060;
            arc_prop_arc_curve.unk_24 = 0x7070;
            arc_prop_arc_curve.color1 = 0x6060;
            arc_prop_arc_curve.unk_2C = 0x204040;
            vec_scale(&arc_prop_arc_curve.pos, &arc_prop_center_offset,
                          ((struct ArcPropArcArcPropArcTargets *)arc_prop_arc_targets[0])->unk_2C / ((ArcPropArcArcPropArcTargetsUnk24 *)((struct ArcPropArcArcPropArcTargets *)arc_prop_arc_targets[0])->unk_24)->unk_24);
            vec_add_ab(&arc_prop_arc_curve.pos, &arc_prop_arc_curve.pos, arc_prop_arc_targets[0] + 0x10);
            vec_scale(&arc_prop_arc_curve.unk_10, &arc_prop_center_offset,
                          ((struct ArcPropArcArcPropArcTargets *)arc_prop_arc_targets[1])->unk_2C / ((ArcPropArcArcPropArcTargetsUnk24 *)((struct ArcPropArcArcPropArcTargets *)arc_prop_arc_targets[1])->unk_24)->unk_24);
            vec_add_ab(&arc_prop_arc_curve.unk_10, &arc_prop_arc_curve.unk_10, arc_prop_arc_targets[1] + 0x10);
        }
        arc_prop_arc_timer = 8;
    }
    if (arc_prop_arc_targets[0] != 0 && arc_prop_arc_targets[1] != 0)
        draw_callback2_add(arc_prop_arc_draw, arc_prop_arc_controller);
}
/* localdecomp:end func_L23_003B5318 */

/* localdecomp:start func_L23_003B54A0 */

/* Returns 1 if the placement group holds a scenery instance of class 0x1D21, else 0. */
s32 group_has_class_1d21(s32 group) {
    u16 *entry;
    u8 *instance;

    entry = scenery_groups_holostar[group];
    while (entry != 0 && ((s16)entry[-1] >= 0 || entry == scenery_groups_holostar[group])) {
        instance = scenery_instances_holostar + ((*entry & 0x7FFF) << 5);
        if (instance == 0) {
            break;
        }
        if (scenery_class_ids_holostar[instance[0x1D]] == 0x1D21) {
            return 1;
        }
        entry++;
    }
    return 0;
}
/* localdecomp:end func_L23_003B54A0 */

/* localdecomp:start func_L23_003B5538 */
__asm__(".extern D_L23_001DE3B0, 4");
__asm__(".extern D_L23_001DE420, 4");
__asm__(".extern D_L23_001DE424, 4");
__asm__(".extern D_L23_001DE428, 4");
extern s32 arc_prop_arc_glow_sprite;
extern f32 D_L23_001DE424;
extern f32 arc_prop_arc_glow_size;
extern void jagged_curve_draw(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for the electric arc: draws the jagged curve and a flickering glow of random
   size and angle at each end. */
void arc_prop_arc_draw(void)
{
    s32 i;
    u32 color;
    f32 size;

    jagged_curve_draw(&arc_prop_arc_curve, &arc_prop_arc_settings);
    for (i = 0; i < 2; i++) {
        color = colour_lerp(arc_prop_arc_curve.color0, arc_prop_arc_curve.color1, rand_range(0.0f, 1.0f)) | 0x60000000;
        size = arc_prop_arc_glow_size * rand_range(0.75f, 1.25f);
        fx_billboard(&((vu0_v4 *)&arc_prop_arc_curve.pos)[i], arc_prop_arc_glow_sprite, color, 1, size, D_L23_001DE424, rand_range(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f)));
    }
}
/* localdecomp:end func_L23_003B5538 */

/* localdecomp:start func_L23_003B5628 */
#include "vu0.h"


extern s32 arc_prop_diamond_textures[2];
__asm__(".extern D_L23_001DE430, 8");
extern f32 arc_prop_diamond_half_size;
__asm__(".extern D_L23_001DE42C, 4");
extern void mat4_from_mat3(void *, void *);
extern long fx_tex0(s32);
extern void fx_quad_draw(ArcPropQuad *, f32 *, s32);

/* Draw callback: draws a textured diamond just above the moby's position, turned with the moby.
   One of two textures is used, chosen by the moby's address. */
void arc_prop_diamond_draw(struct Moby *moby)
{
    f32 matrix[4][4] __attribute__((aligned(16)));
    ArcPropQuad quad __attribute__((aligned(16)));
    f32 half_size;

    mat4_from_mat3(matrix, moby->matrix);
    *(vu0_q *)matrix[3] = *(vu0_q *)&moby->position;
    matrix[3][3] = 1.0f;
    matrix[3][2] += 0.02f;
    quad.tex = fx_tex0(arc_prop_diamond_textures[((s32)moby >> 8) % 2]);
    half_size = arc_prop_diamond_half_size;
    qzero(quad.pos[0]);
    qzero(quad.pos[1]);
    qzero(quad.pos[2]);
    qzero(quad.pos[3]);
    quad.uv[1][1] = 1.0f;
    quad.tex0 = 0xFF9000000379;
    quad.uv[0][0] = 0.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.count = 5;
    quad.uv[3][1] = 1.0f;
    quad.alpha = 0x8000000044;
    quad.uv[1][0] = 0.0f;
    quad.uv[2][1] = 0.0f;
    quad.rgba[3] = 0x50000000;
    quad.rgba[2] = 0x50000000;
    quad.pos[0][3] = 1.0f;
    quad.pos[1][3] = 1.0f;
    quad.rgba[1] = 0x50000000;
    quad.rgba[0] = 0x50000000;
    quad.pos[2][3] = 1.0f;
    quad.pos[0][0] = -half_size;
    quad.pos[2][1] = -half_size;
    quad.pos[1][1] = half_size;
    quad.pos[3][3] = 1.0f;
    quad.pos[3][0] = half_size;
    fx_quad_draw(&quad, matrix[0], 0);
}
/* localdecomp:end func_L23_003B5628 */

/* localdecomp:start func_L23_003B5760 */
extern void enemy_1be3_move(void *owner, void *p, int z, float f, float g);

/* Keeps the enemy standing where it is at its current heading (movement mode 0). */
void enemy_1be3_stand(struct Moby *moby)
{
    enemy_1be3_move(moby, &moby->position, 0, moby->rotation.z, 0.0f);
}
/* localdecomp:end func_L23_003B5760 */

/* localdecomp:start func_L23_003B5788 */
extern void enemy_1be3_move(void *, void *, int, float, float);

/* Moves the enemy along its jump arc towards the goal at pvars+0x320; progress is the fraction
   of the jump done, from 0 to 1. */
void enemy_1be3_jump_step(struct Moby *moby, float progress) {
    enemy_1be3_move(moby, (s8 *)moby->pvar + 0x320, 3, moby->rotation.z, progress);
}
/* localdecomp:end func_L23_003B5788 */

/* localdecomp:start func_L23_003B57B8 */
#include "vu0.h"

extern s32 game_mode_current;
extern f32 enemy_1be3_arrive_radius;
__asm__(".extern D_L23_001DE478, 4");
extern f32 enemy_1be3_keep_distance;
__asm__(".extern D_L23_001DE4B0, 4");
extern s32 enemy_1be3_windup_frames;
__asm__(".extern D_L23_001DE4A4, 4");
extern f32 enemy_1be3_leap_standoff;
__asm__(".extern D_L23_001DE4A8, 4");
extern struct PathTable *path_table[];
extern s32 level_chunk_is_current_at(void *);
extern void moby_sounds_stop(void *, s32);
extern void enemy_1be3_sense(struct Moby *);
extern s32 moby_substate_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void enemy_1be3_stand(struct Moby *);
extern void enemy_1be3_jump_step(struct Moby *, float);
extern void enemy_1be3_attack_damage(struct Moby *);
extern void enemy_1be3_tick_timers(struct Moby *);
extern void enemy_1be3_die(struct Moby *);
extern void enemy_1be3_group_alert(struct Moby *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 rand_angle(void);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);

/* Main update of the class 0x1BE3 enemy: applies orders from its group, then runs its states:
   idle, wandering, keeping its distance, jumping, attacking, knockback and death. */
void enemy_1be3_update(Enemy1be3Moby *moby)
{
    Vars_3B57B8 *pvars;
    f32 angle;
    f32 d;

    if (level_chunk_is_current_at(&moby->pos) == 0)
        return;
    pvars = moby->vars;
    if (game_mode_current == 2) {
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else {
        moby->flags &= 0xFFBE;
        moby->flags |= moby->cls->unk_44 & 0x1000;
        moby->collision = moby->cls->unk_10;
    }
    enemy_1be3_sense(moby);
    switch (moby->state2) {
    case 2:
        if (pvars->unk_234 == 1) {
            moby_set_state(moby, 7, 4);
            enemy_1be3_group_alert(moby);
        }
        break;
    case 3:
        if (moby_substate_entered(moby) != 0)
            pvars->unk_2C4 = 500;
        if (pvars->unk_234 == 1) {
            moby_set_state(moby, 7, 4);
            enemy_1be3_group_alert(moby);
        }
        if (pvars->unk_2C4 <= 0)
            moby_set_state(moby, 4, 2);
        break;
    case 4:
        if (pvars->unk_234 == 0)
            moby_set_state(moby, 6, 3);
        break;
    case 5:
        if (moby_substate_entered(moby) != 0)
            enemy_1be3_group_alert(moby);
        break;
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0 || (moby->cur_seq == 1 && (moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq)) {
            if (moby->cur_seq != 0)
                moby_anim_blend(moby, 0, rand_below(moby->cls->unk_48[0x10]), 8);
            pvars->unk_2C0 = (rand_int(0xB4, 0x168) * 5 + 2) / 6;
        }
        if (pvars->unk_2C0 == 0) {
            pvars->unk_2C0 = -1;
            if (moby->cur_seq != 1)
                moby_anim_blend(moby, 1, 0, 8);
        }
        if (pvars->unk_2E4 != 0)
            moby_set_state(moby, 5, 2);
        enemy_1be3_stand(moby);
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 3)
                moby_anim_blend(moby, 3, rand_below(moby->cls->unk_54[0x10]), 8);
            pvars->unk_2C0 = (rand_int(0x168, 0x1E0) * 5 + 2) / 6;
            pvars->pos = moby->pos;
        }
        if (pvars->unk_2C0 == 0) {
            pvars->unk_2C0 = -1;
            if (moby->cur_seq != 1)
                moby_anim_blend(moby, 1, 0, 8);
        }
        if (moby->cur_seq == 1) {
            if ((moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq) {
                if (moby->prev_seq != 3)
                    moby_anim_blend(moby, 3, rand_below(moby->cls->unk_54[0x10]), 8);
                pvars->unk_2C0 = (rand_int(0x168, 0x1E0) * 5 + 2) / 6;
            }
            enemy_1be3_stand(moby);
        } else {
            angle = fast_atan2(pvars->pos.x - moby->pos.x, pvars->pos.y - moby->pos.y);
            enemy_1be3_move(moby, &pvars->pos, 1, angle, 0.0f);
            d = dist2_xy(&moby->pos, &pvars->pos);
            if (d < enemy_1be3_arrive_radius * enemy_1be3_arrive_radius) {
                if (pvars->path_index >= 0) {
                    struct PathTable *t = path_table[pvars->path_index];
                    pvars->pos = *(t->pts + pvars->counter);
                    pvars->counter++;
                    if (pvars->counter >= t->count)
                        pvars->counter = 0;
                } else {
                    angle = rand_angle();
                    pvars->pos.x = fast_cos(angle) * pvars->unk_2EC;
                    pvars->pos.y = fast_sin(angle) * pvars->unk_2EC;
                    pvars->pos.z = 0.0f;
                    vec_add_ab(&pvars->pos, &pvars->pos, &pvars->unk_330);
                }
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0 || pvars->unk_2C0 <= 0) {
            if (moby->cur_seq != 1)
                moby_anim_blend(moby, 1, 0, 5);
        }
        if (moby->cur_seq == 1) {
            if ((moby->anim_flags & 2) && moby->prev_seq == moby->cur_seq) {
                if (moby->prev_seq != 0)
                    moby_anim_blend(moby, 0, rand_below(moby->cls->unk_48[0x10]), 5);
                pvars->unk_2C0 = (rand_int(0x3C, 0xB4) * 5 + 2) / 6;
            }
        }
        enemy_1be3_stand(moby);
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 4)
                moby_anim_blend(moby, 4, rand_below(moby->cls->unk_58[0x10]), 5);
        }
        angle = fast_atan2(moby->pos.x - pvars->unk_220.x, moby->pos.y - pvars->unk_220.y);
        pvars->pos.x = fast_cos(angle) * enemy_1be3_keep_distance;
        pvars->pos.y = fast_sin(angle) * enemy_1be3_keep_distance;
        pvars->pos.z = 0.0f;
        vec_add_ba(&pvars->pos, &pvars->pos, &pvars->unk_220);
        enemy_1be3_move(moby, &pvars->pos, 2, 0.0f, 0.0f);
        d = dist2_xy(&moby->pos, &pvars->pos);
        if (d < enemy_1be3_arrive_radius * enemy_1be3_arrive_radius)
            moby_set_state(moby, 8, -1);
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_2CC = 3;
            pvars->unk_300 = enemy_1be3_windup_frames;
            pvars->unk_304 = 0;
            if (moby->cur_seq != 0)
                moby_anim_blend(moby, 0, rand_below(moby->cls->unk_48[0x10]), pvars->unk_300 >> 1);
        }
        if (pvars->unk_300 <= 0 && pvars->unk_2CC == 3) {
            pvars->unk_2CC = 1;
            if (moby->cur_seq != 5)
                moby_anim_blend(moby, 5, 0, 5);
        }
        if (moby->cur_seq == 5 && moby->prev_seq == moby->cur_seq) {
            f32 f = moby_anim_frame_number(moby);
            if (anim_frame_reached(moby, 2.0f) != 0) {
                angle = fast_atan2(moby->pos.x - pvars->unk_220.x, moby->pos.y - pvars->unk_220.y);
                pvars->pos.x = fast_cos(angle) * enemy_1be3_leap_standoff;
                pvars->pos.y = fast_sin(angle) * enemy_1be3_leap_standoff;
                pvars->pos.z = 0.0f;
                vec_add_ab(&pvars->pos, &pvars->pos, &pvars->unk_220);
                pvars->pos.z = raycast_down_height_front(&pvars->pos, 0, 0, 0.5f);
                if (fabs_asm(pvars->pos.z - moby->pos.z) > 1.0f)
                    pvars->pos = moby->pos;
            }
            if (2.0f <= f && f <= 9.0f)
                enemy_1be3_jump_step(moby, (f - 2.0f) / 7.0f);
            else
                enemy_1be3_stand(moby);
        } else {
            enemy_1be3_stand(moby);
        }
        if (moby->cur_seq == 5 && anim_frame_reached(moby, 28.0f) != 0)
            moby_set_state(moby, 9, -1);
        enemy_1be3_attack_damage(moby);
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 6)
                moby_anim_blend(moby, 6, 0, 5);
            pvars->pos = moby->pos;
            moby->class_byte = 0;
        }
        if (anim_frame_reached(moby, 35.0f) != 0) {
            angle = angle_add(moby->angle, 3.1415927f);
            pvars->pos.x = fast_cos(angle) * 2.0f;
            pvars->pos.y = fast_sin(angle) * 2.0f;
            pvars->pos.z = 0.0f;
            vec_add_ab(&pvars->pos, &pvars->pos, &moby->pos);
            pvars->pos.z = raycast_down_height_front(&pvars->pos, 0, 0, 0.5f);
            if (fabs_asm(pvars->pos.z - moby->pos.z) > 1.0f)
                pvars->pos = moby->pos;
        }
        d = moby_anim_frame_number(moby);
        if (35.0f <= d && d <= 49.0f)
            enemy_1be3_jump_step(moby, (d - 35.0f) / 14.0f);
        else
            enemy_1be3_stand(moby);
        if (anim_frame_reached(moby, 56.0f) != 0) {
            if (pvars->unk_304 != 0)
                moby_set_state(moby, 10, -1);
            else
                moby_set_state(moby, 7, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 2)
            moby_anim_blend(moby, 2, 0, 5);
        if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2))
            moby_set_state(moby, 7, -1);
        enemy_1be3_move(moby, &moby->pos, 0, fast_atan2(pvars->unk_220.x - moby->pos.x, pvars->unk_220.y - moby->pos.y), 0.0f);
        break;
    case 11: {
        s32 r = enemy_knockback_update(moby, pvars->hit_block);
        if (pvars->unk_30 <= 0.0f || (r & 1) != 0) {
            moby_set_state(moby, 12, 5);
        } else if ((r & 2) != 0) {
            if (moby->state2 == 4)
                moby_set_state(moby, 8, -1);
            else
                moby_set_state(moby, 6, 3);
        }
        break;
    }
    case 12:
        if (moby_state_entered(moby) != 0)
            enemy_1be3_die(moby);
        break;
    }
    enemy_1be3_tick_timers(moby);
}
/* localdecomp:end func_L23_003B57B8 */

/* localdecomp:start func_L23_003B6390 */
#include "vu0.h"
__asm__(".extern D_L23_001E8780, 16");
extern u8 camera_transform_holostar[];
extern u8 zero_vector;
extern void enemy_1be3_init(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 enemy_take_hit_from_pvars(void *, s32, s32, s32);
void enemy_1be3_group_alert(struct Moby *a0);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern struct DamageRecord *moby_damage_record(s32);

/* Per-frame senses and damage for the class 0x1BE3 enemy: initializes it in state 0, handles
   hits, alerts the group, and looks for a target, dropping it again if the first sight line to
   it is blocked. */
void enemy_1be3_sense(struct Moby *moby)
{
    Enemy1be3VarsUs *pvars = *(Enemy1be3VarsUs **)&moby->pvar;
    vu0_v4 eye;
    vu0_v4 target_eye;
    s32 had_target;
    struct DamageRecord *record;

    if (moby->state == 0) {
        enemy_1be3_init(moby);
    }
    if (pvars->cuboid_index != -1 && point_in_cuboid(&moby->position, pvars->cuboid_index, 0) == 0) {
        damage_queue_add(moby, moby, 0x10000, &moby->position, &zero_vector, (f32)(pvars->unk_34 * 2));
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 0, 1, 2.5f);
    if (moby->in_view != 0 && vec_distance_squared(camera_transform_holostar, &moby->position) < 1024.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x1E;
    }
    if (enemy_take_hit_from_pvars(moby, 0, 0, 0) != 0) {
        enemy_1be3_group_alert(moby);
    }
    enemy_roster_add(moby, 3);
    had_target = pvars->unk_234 == 1;
    if (moby->behavior == 2) {
        enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
    } else {
        enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale2, 10.0f, 1.0f);
    }
    if (!had_target && pvars->unk_234 == 1) {
        eye = moby->position;
        eye.z += 0.5f;
        target_eye = pvars->target_eye;
        target_eye.z += 0.5f;
        if (coll_line(&eye, &target_eye, 0, moby, 0) != 0 && (s32)coll_hit_result.moby != pvars->moby) {
            pvars->unk_234 = 0;
        }
    }
    if (pvars->moby != 0) {
        record = moby_damage_record(pvars->moby);
        if (record != 0) {
            record->unk_31[0] = 0xFF;
        }
    }
}
/* localdecomp:end func_L23_003B6390 */

/* localdecomp:start func_L23_003B65F0 */
/* MATCH */
extern f32 D_L23_001DE474;
__asm__(".extern D_L23_001DE474, 4");
__asm__(".extern D_L23_001DE478, 4");

/* Initializes the class 0x1BE3 enemy's pvars (default health 2, movement settings, home
   position) and starts it in state 4. */
void enemy_1be3_init(void *moby_ptr)
{
    struct Moby *moby = moby_ptr;
    Enemy1be3VarsUs *pvars = *(Enemy1be3VarsUs **)&moby->pvar;
    f32 g;
    f32 h;

    pvars->unk_58 = 10;
    pvars->unk_5A = 2;
    pvars->unk_40 = 0.3f;
    pvars->unk_39 = 1;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 2;
        pvars->unk_30 = 2.0f;
    }
    g = D_L23_001DE474;
    h = enemy_1be3_arrive_radius;
    pvars->unk_70 = g;
    pvars->unk_78 = 0.5f;
    pvars->unk_A4 = h;
    pvars->unk_80 = 1.553343f;
    pvars->unk_A0 = 0.17453292f;
    pvars->unk_9C = 0.00392f;
    pvars->unk_74 = g;
    pvars->unk_170 = 11;
    pvars->unk_7C = 1.0f;
    pvars->unk_190 = g;
    pvars->unk_194 = g;
    pvars->unk_19C = 0.15f;
    pvars->unk_1D7 = 1;
    pvars->unk_171 = 7;
    pvars->unk_1CC = 7;
    pvars->unk_1D8 = 0;
    pvars->unk_1B8 = 0.1f;
    pvars->unk_1BC = 1.0f;
    pvars->unk_1CD = 14;
    pvars->unk_1DB = 20;
    pvars->unk_184 = 0.010000001f;
    pvars->unk_17C = 0.3f;
    pvars->unk_180 = 0.030000001f;
    pvars->unk_1A9 = 0;
    pvars->unk_188 = 0.010000001f;
    pvars->unk_18C = 0.00080000004f;
    pvars->unk_1A0 = moby->position.z - 10.0f;
    pvars->unk_2C0 = 0;
    pvars->unk_2C4 = 0;
    pvars->unk_2C8 = 0;
    pvars->unk_2CC = 0;
    pvars->unk_2F0 = 0;
    pvars->unk_2F4 = 0;
    pvars->unk_2E8 = 0;
    pvars->pos = moby->position;
    pvars->pos2 = moby->position;
    if (pvars->unk_308 != 0)
        moby_set_state(moby, 4, 1);
    else
        moby_set_state(moby, 4, 2);
}
/* localdecomp:end func_L23_003B65F0 */

/* localdecomp:start func_L23_003B67B0 */
/* MATCH: needs -mvu0-use-vf0-vf2 on L23_003B3BB8.c (vec_* helpers) */
#include "vu0.h"

extern f32 enemy_1be3_retreat_speed_scale;
__asm__(".extern D_L23_001DE47C, 4");
extern s32 enemy_1be3_slow_motion;
__asm__(".extern D_L23_001DE440, 4");
extern f32 enemy_1be3_accelerations[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE460, 4");
extern f32 enemy_1be3_max_speeds[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE448, 4");
extern f32 enemy_1be3_jump_height;
__asm__(".extern D_L23_001DE498, 4");
extern s32 walker_move_by(struct Moby *, vu0_q *);

/* Moves the enemy in the given mode: 0 turns in place to yaw, 1 and 2 walk towards target, 3
   follows a parabolic jump from where the mode began to pvars+0x320, with progress from 0 to 1.
   A change of mode reloads the walking speeds. */
void enemy_1be3_move(void *moby_ptr, void *target, int mode, float yaw, float progress)
{
    struct Moby *moby = moby_ptr;
    struct Enemy1be3Vars *pvars = moby->pvar;
    vu0_v4 arc_pos;
    vu0_q step;
    f32 height;

    if (mode != pvars->mode) {
        if (mode == 2) {
            moby->anim_speed = enemy_1be3_retreat_speed_scale;
        }
        if (enemy_1be3_slow_motion != 0) {
            moby->anim_speed = 0.1f;
        }
        walker_set_params(moby, enemy_1be3_accelerations[mode] * moby->anim_speed, enemy_1be3_max_speeds[mode] * moby->anim_speed,
                          moby->anim_speed * 0.0050265486f, moby->anim_speed * 0.12566371f);
        if (mode == 3) {
            pvars->position = moby->position;
            pvars->walker.flags = 0x514;
        } else {
            pvars->walker.flags = 0;
        }
    }
    pvars->mode = mode;
    switch (mode) {
    case 0:
        walker_step_in_place_yaw(moby, yaw);
        walker_turn_towards(moby, yaw);
        break;
    case 1:
    case 2:
        walker_step_facing_point(moby, target);
        break;
    case 3:
        height = progress + progress - 1.0f;
        height = (1.0f - height * height) * enemy_1be3_jump_height;
        vec_sub_ba(&arc_pos, &pvars->unk_320, &pvars->position);
        vec_scale(&arc_pos, &arc_pos, progress);
        vec_add_ba(&arc_pos, &arc_pos, &pvars->position);
        arc_pos.z += height;
        vec_sub_ba(&step, &arc_pos, &moby->position);
        walker_move_by(moby, &step);
        break;
    }
}
/* localdecomp:end func_L23_003B67B0 */

/* localdecomp:start func_L23_003B6990 */
extern struct Hero hero;
extern void moby_point_position(void *, s32, void *);
extern void coll_line_damage(void *, Vec4 *, Vec4 *, s32, f32, f32, s32, s32, s32);

/*
 * During frames 10 to 16 of the attack, applies damage along the line between joints 1 and 2. Also
 * sets pvars+0x304 once the hero records this moby (probably as the last one to hurt him).
 */
void enemy_1be3_attack_damage(struct Moby *moby) {
    struct Enemy1be3AttackVars *pvars = moby->pvar;
    Vec4 joint1;
    Vec4 joint2;
    u8 striking = 0;
    f32 frame;

    if (pvars->unk_2CC == 1) {
        moby_point_position(moby, 1, &joint1);
        moby_point_position(moby, 2, &joint2);
        frame = moby_anim_frame_number(moby);
        striking = (10.0f <= frame && frame <= 16.0f);
    }
    if (pvars->unk_304 == 0 && hero.attacker == moby) {
        pvars->unk_304 = 1;
    }
    if (striking) {
        coll_line_damage(moby, &joint1, &joint2, 1, 1.0f, 1.0f, 0, 1, 0);
    }
}
/* localdecomp:end func_L23_003B6990 */

/* localdecomp:start func_L23_003B6A80 */

/* Counts the enemy's age and ticks its three timers. */
void enemy_1be3_tick_timers(struct Moby *moby) {
    u8 *pvars;
    u16 age;

    age = moby->state_time;
    pvars = moby->pvar;
    if (age <= 0xFFFEU) {
        moby->state_time = (u16) (age + 1);
    }
    timer_tick(pvars + 0x2C0);
    timer_tick(pvars + 0x2C4);
    timer_tick(pvars + 0x300);
}
/* localdecomp:end func_L23_003B6A80 */

/* localdecomp:start func_L23_003B6AD0 */
extern s32 moby_debris_throw(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void moby_killed(void *, s32, s32);
extern void moby_remove(void *);

/* Kills the enemy: scatters debris, records the kill, plays a sound, spawns an explosion and
   removes the moby. */
void enemy_1be3_die(struct Moby *moby)
{
    struct Enemy1be3L23Vars *pvars = moby->pvar;
    Vec4 debris_velocity;
    Vec4 blast_pos;

    debris_velocity.v[0] = fast_cos(pvars->angle) * (pvars->unk_2FC * 0.020000001f);
    debris_velocity.v[1] = fast_sin(pvars->angle) * (pvars->unk_2FC * 0.020000001f);
    debris_velocity.v[2] = 0.0f;
    moby_debris_throw((s32)moby, 0x3FF, (u8 *)&debris_velocity, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0.05f);
    moby_killed(moby, 0, 3);
    moby_play_sound(3, 0, moby);
    blast_pos = *(Vec4 *)&moby->position;
    blast_pos.v[2] += 0.2f;
    explosion_spawn((u8 *)&blast_pos, 1, 10, 20, 0, 4, 20, 2, 0.2f, 0.0f, 0.0f, 0.0f,
        1, 1, 1, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    moby_remove(moby);
}
/* localdecomp:end func_L23_003B6AD0 */

/* localdecomp:start func_L23_003B6C90 */
__asm__(".extern D_L23_001DF15C, 16");
extern void moby_set_state(void *a0, s32 a1, s32 a2);

/*
 * For a moby with order 2, puts every class 0x1BE3 moby of its group into state 6, so the group
 * reacts together.
 */
void enemy_1be3_group_alert(struct Moby *moby) {
    u16 *entry;
    struct Moby *other;
    if (moby->group == 0xFF) return;
    entry = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_count_holostar && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[moby->group])) {
        other = moby_array + ((*entry & 0x7FFF) << 8);
        if (other == 0) break;
        if (other->oclass == 0x1BE3 && moby->behavior == 2) {
            moby_set_state(other, 6, 3);
        }
        entry++;
    }
}
/* localdecomp:end func_L23_003B6C90 */

/* localdecomp:start func_L23_003B6D78 */
__asm__(".extern D_L23_001DF15C, 16");
__asm__(".extern D_L23_001DF198, 16");

/* Puts every class 0x1BE3 moby of the group whose order byte is 1 into state 4. */
void enemy_1be3_group_release(s32 group) {
    u16 *entry;
    struct Moby *moby;

    entry = moby_groups[group];
    if ((group & 0xFF) == 0xFF || group > moby_group_count_holostar || entry == 0) {
        return;
    }
    for (;;) {
        moby = moby_array + ((*entry & 0x7FFF) << 8);
        if (moby == 0) {
            return;
        }
        if (moby->oclass == 0x1BE3 && moby->behavior == 1) {
            moby_set_state(moby, 4, 2);
        }
        entry++;
        if ((group & 0xFF) == 0xFF) {
            return;
        }
        if (group > moby_group_count_holostar) {
            return;
        }
        if (entry == 0) {
            return;
        }
        if ((s16)entry[-1] >= 0) {
            continue;
        }
        if (entry == moby_groups[group]) {
            continue;
        }
        return;
    }
}
/* localdecomp:end func_L23_003B6D78 */
