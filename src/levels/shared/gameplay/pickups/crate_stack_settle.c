#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_0021f6c0.h"

/* localdecomp:start func_L01_0033B7C0 */
#include "vu0.h"
typedef int Q_0033B7C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0033B7C0;
struct CrateVars;
typedef struct CrateMoby {
    u8 p0[0x10];
    V_0033B7C0 pos;
    u8 state;
    u8 group;
    u8 p22[0x30 - 0x22];
    u8 update_dist;
    u8 p31[0x36 - 0x31];
    s16 occlusion;
    u8 p38[0x68 - 0x38];
    struct CrateVars *vars;
    u8 p6c[0xAA - 0x6C];
    s16 oclass;
    u16 hAC;
    u8 pAE[0xB0 - 0xAE];
    u8 mission;
    u8 pB1[0xF0 - 0xB1];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} CrateMoby;
typedef struct CrateVars {
    u8 p0[0xD0];
    CrateMoby *next_member;
    CrateMoby *below;
    u8 pD8[4];
    s32 flags;
    f32 height;
    u8 pE4[0xF0 - 0xE4];
    s32 route_index;
    u16 hF4;
    s16 hF6;
    u8 pF8[0x100 - 0xF8];
    V_0033B7C0 link_pos;
    V_0033B7C0 link_rot;
    CrateMoby *standing_on;
    f32 stack_level;
    s32 i128;
} CrateVars;
typedef struct {
    s32 count;
    s32 pad_4[3];
    struct {
        s32 pad_0[3];
        s32 state;
    } entries[0]; /* count records follow the header */
} R_0033B7C0;
typedef struct {
    u8 p0[0x18];
    CrateMoby *moby;
    u8 p1c[0x28 - 0x1C];
    f32 point_z;
} CrateGroundHit;
extern s32 area_death_counts[] __attribute__((section(".sdata")));
extern R_0033B7C0 *map_path_table[];
extern CrateGroundHit coll_result;
extern void *class_vtable_get_kind0(s32, s32);
extern s32 rand_below(s32);
extern f32 angle_add(f32, f32);
extern void func_L01_0033D188(void *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_is_class_500_to_540(void *);
extern u8 *moby_moving_collision(void *);
extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
extern s32 GetFirstMobyInGroup(void *, s32, s32, s32);
extern s32 GetNextMobyInGroup(void *, void *, s32, s32);
extern f32 vec_distance(void *, void *);

/* Settles a crate or its whole group into stacks: probes the ground under each one, links each
   crate to the one below and passes a moving surface up the stack. A lone crate of class 0x1F4
   may also get a random quarter turn. */
void crate_stack_settle(CrateMoby *moby) {
    V_0033B7C0 probe_top;
    V_0033B7C0 probe_bottom;
    V_0033B7C0 probe_up;
    V_0033B7C0 probe_down;
    CrateMoby *member;
    CrateMoby *other;
    CrateVars *vars;
    CrateVars *below_vars;
    V_0033B7C0 *src1, *src2, *src4;
    R_0033B7C0 *route;
    s32 group, flags_before, i, member_flags;

    vars = moby->vars;
    class_vtable_get_kind0(0x19E1, 0x6C);
    group = moby->group;
    vars->flags |= 4;
    if (group == 0xFF) {
        if (moby->oclass == 0x1F4 && rand_below(2) != 0 && moby->rot_x == 0.0f && moby->rot_y == 0.0f) {
            moby->rot_z = angle_add(moby->rot_z, 1.5707964f);
        }
        if ((moby->oclass == 0x1F5 || moby->oclass == 0x200) && moby->mission != 0xFF &&
            area_death_counts[moby->mission] < vars->i128) {
            func_L01_0033D188(moby, 1);
            return;
        }
        flags_before = vars->flags;
        vars->hF4 = moby->hAC;
        vars->height = 1.0f;
        vars->flags = flags_before | 1;
        src1 = &moby->pos;
        *(Q_0033B7C0 *)&probe_top = *(Q_0033B7C0 *)src1;
        *(Q_0033B7C0 *)&probe_bottom = *(Q_0033B7C0 *)src1;
        probe_top.z += vars->height * 0.5f;
        probe_bottom.z = 0.1f;
        if (coll_line(&probe_top, &probe_bottom, 2, 0, 0) == 0) {
            vars->below = 0;
            return;
        }
        if (coll_result.moby == 0) {
            moby->pos.z = coll_result.point_z;
            vars->below = 0;
            return;
        }
        if (moby_is_class_500_to_540(coll_result.moby) != 0)
            return;
        vars->below = 0;
        vars->flags |= 8;
        if (moby_moving_collision(coll_result.moby) != 0) {
            if (moby != 0)
                moby->occlusion = 0x7F80;
            /* RAC2's GroundAttachedUpdate in src/game/0030F7B0.c passes the same unset member slot
               on the ungrouped path. The RAC3 pose helper ignores this first argument. */
            moby_pin_set(member, coll_result.moby, &moby->pos, &moby->rot_x, &vars->link_pos,
                              &vars->link_rot);
            vars->stack_level = 0;
            vars->standing_on = coll_result.moby;
        }
        return;
    }

    GetFirstMobyInGroup(&moby, group, 0, 0);
    /* Empty and exhausted groups share the start of the support pass. RAC2's
       snd_BankLoadByLoc (src/core/00132318-g8.c) likewise enters a real loop
       at its completion block. SN keeps the mission test inside the aligned loop. */
    if (moby == 0) goto begin_stacks;
    for (;;) {
        vars = moby->vars;
        if (moby_is_class_500_to_540(moby) != 0) {
            if (moby->oclass == 0x1F4 && rand_below(2) != 0 && moby->rot_x == 0.0f && moby->rot_y == 0.0f) {
                moby->rot_z = angle_add(moby->rot_z, 1.5707964f);
            }
            if ((moby->oclass == 0x1F5 || moby->oclass == 0x200) && moby->mission != 0xFF &&
                area_death_counts[moby->mission] < vars->i128) {
                func_L01_0033D188(moby, 1);
            } else {
                member_flags = vars->flags;
                vars->hF4 = moby->hAC;
                vars->height = 1.0f;
                vars->flags = member_flags | 1;
                src2 = &moby->pos;
                *(Q_0033B7C0 *)&probe_top = *(Q_0033B7C0 *)src2;
                *(Q_0033B7C0 *)&probe_bottom = *(Q_0033B7C0 *)src2;
                probe_top.z += vars->height * 0.5f;
                probe_bottom.z = 0.1f;
                if (coll_line(&probe_top, &probe_bottom, 2, 0, 0) == 0) {
                    vars->below = 0;
                } else {
                    if (coll_result.moby == 0) {
                        moby->pos.z = coll_result.point_z;
                        vars->below = 0;
                    } else if (moby_is_class_500_to_540(coll_result.moby) == 0 &&
                               (u16)(coll_result.moby->oclass - 0x128) >= 2) {
                        vars->below = 0;
                        moby->update_dist = 0xFF;
                        vars->flags |= 8;
                    } else if (coll_result.moby->vars == 0) {
                        vars->below = 0;
                    } else if (coll_result.moby->group != moby->group) {
                        vars->below = 0;
                    } else if (moby_is_class_500_to_540(coll_result.moby) != 0) {
                        vars->below = coll_result.moby;
                        *(Q_0033B7C0 *)&moby->pos = *(Q_0033B7C0 *)&coll_result.moby->pos;
                        vec_add_ba(&moby->pos, &moby->pos, (u8 *)coll_result.moby + 0xE0);
                        vars = coll_result.moby->vars;
                        if (moby_is_class_500_to_540(moby) != 0) {
                            vars->next_member = moby;
                        } else {
                            vars->next_member = 0;
                        }
                    } else {
                        vars->below = 0;
                        moby->pos.z = coll_result.point_z;
                    }
                }
            }
        }
        GetNextMobyInGroup(&moby, moby, 0, 0);
        if (moby == 0) {
        begin_stacks:
            GetFirstMobyInGroup(&member, group, 0, 0);
            break;
        }
    }
    while (member != 0) {
        vars = member->vars;
        if (moby_is_class_500_to_540(member) != 0 && vars->below == 0) {
            src4 = &member->pos;
            *(Q_0033B7C0 *)&probe_up = *(Q_0033B7C0 *)src4;
            *(Q_0033B7C0 *)&probe_down = *(Q_0033B7C0 *)src4;
            probe_up.z += vars->height * 0.5f;
            probe_down.z = 0.1f;
            if (coll_line(&probe_up, &probe_down, 2, moby, 0) != 0) {
                if (coll_result.moby != 0 && moby_moving_collision(coll_result.moby) != 0) {
                    if (moby != 0)
                        moby->occlusion = 0x7F80;
                    moby_pin_set(member, coll_result.moby, &member->pos, &member->rot_x, &vars->link_pos,
                                      &vars->link_rot);
                    vars->stack_level = 0;
                    vars->standing_on = coll_result.moby;
                    vars->flags |= 8;
                }
            }
            for (moby = member; moby != 0; moby = vars->next_member) {
                vars = moby->vars;
                below_vars = vars->below != 0 ? vars->below->vars : 0;
                if (below_vars != 0) {
                    if (below_vars->standing_on != 0) {
                        moby->update_dist = 0xFF;
                        vars->flags |= 8;
                        *(Q_0033B7C0 *)&vars->link_pos = *(Q_0033B7C0 *)&below_vars->link_pos;
                        *(Q_0033B7C0 *)&vars->link_rot = *(Q_0033B7C0 *)&below_vars->link_rot;
                        vars->standing_on = below_vars->standing_on;
                        vars->stack_level = below_vars->stack_level + 1.0f;
                    }
                }
                if ((vars->hF6 != 0 || moby->oclass == 0x1F5 || moby->oclass == 0x200) && vars->next_member != 0 &&
                    vars->route_index != -1) {
                    route = map_path_table[vars->route_index];
                    if (route->count == 0) {
                        vars->route_index = -1;
                    } else {
                        s32 entry_state = route->entries[0].state;
                        if (entry_state == 1 || entry_state == 3) {
                            vars->route_index = -1;
                        } else if (entry_state == 0x111) {
                            vars->route_index = -1;
                        } else if ((u32)(entry_state - 0x11) < 0x100) {
                            if (entry_state - 0x10 >= route->count) {
                                vars->route_index = -1;
                            } else {
                                route->entries[0].state = entry_state + 1;
                            }
                        } else {
                            route->entries[0].state = 0x11;
                            for (i = 0; i < map_path_table[vars->route_index]->count; i++) {
                                map_path_table[vars->route_index]->entries[i].state = 0;
                            }
                        }
                    }
                }
            }
        }
        GetNextMobyInGroup(&member, member, 0, 0);
    }

    GetFirstMobyInGroup(&moby, group, 0, 0);
    while (moby != 0) {
        if (moby_is_class_500_to_540(moby) != 0) {
            GetNextMobyInGroup(&other, moby, 0, 0);
            while (other != 0) {
                if (moby_is_class_500_to_540(other) != 0) {
                    vec_distance(&moby->pos, &other->pos);
                }
                GetNextMobyInGroup(&other, other, 0, 0);
            }
        }
        GetNextMobyInGroup(&moby, moby, 0, 0);
    }
}
/* localdecomp:end func_L01_0033B7C0 */
