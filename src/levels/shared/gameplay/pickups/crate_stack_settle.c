#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0033B7C0 */
#include "vu0.h"
struct CrateVars;
typedef struct CrateMoby {
    u8 unk_00[0x10];
    vu0_v4 pos;
    u8 state;
    u8 group;
    u8 unk_22[0x30 - 0x22];
    u8 update_dist;
    u8 unk_31[0x36 - 0x31];
    s16 occlusion;
    u8 unk_38[0x68 - 0x38];
    struct CrateVars *vars;
    u8 p6c[0xAA - 0x6C];
    s16 oclass;
    u16 unk_AC;
    u8 unk_AE[0xB0 - 0xAE];
    u8 mission;
    u8 unk_B1[0xF0 - 0xB1];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} CrateMoby;
typedef struct CrateVars {
    u8 unk_00[0xD0];
    CrateMoby *next_member;
    CrateMoby *below;
    u8 unk_D8[4];
    s32 flags;
    f32 height;
    u8 unk_E4[0xF0 - 0xE4];
    s32 route_index;
    u16 unk_F4;
    s16 unk_F6;
    u8 unk_F8[0x100 - 0xF8];
    vu0_v4 link_pos;
    vu0_v4 link_rot;
    CrateMoby *standing_on;
    f32 stack_level;
    s32 unk_128;
} CrateVars;
typedef struct {
    s32 count;
    s32 pad_4[3];
    struct {
        s32 pad_0[3];
        s32 state;
    } entries[0]; /* count records follow the header */
} R_0033B7C0;
extern s32 area_death_counts[] __attribute__((section(".sdata")));
extern R_0033B7C0 *map_path_table[];
extern struct CollResult coll_result;
extern void *class_vtable_get_kind0(s32, s32);
extern s32 rand_below(s32);
extern f32 angle_add(f32, f32);
extern void crate_remove(void *, s32);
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
    vu0_v4 probe_top;
    vu0_v4 probe_bottom;
    vu0_v4 probe_up;
    vu0_v4 probe_down;
    struct Moby *member;
    struct Moby *other;
    CrateVars *vars;
    CrateVars *below_vars;
    vu0_v4 *src1, *src2, *src4;
    R_0033B7C0 *route;
    s32 group, flags_before, i, member_flags;

    vars = moby->vars;
    class_vtable_get_kind0(0x19E1, 0x6C);
    group = moby->group;
    vars->flags |= 4;
    if (group == 0xFF) {
        if (moby->oclass == 0x1F4 && rand_below(2) != 0 && moby->rot_x == 0.0f && moby->rot_y == 0.0f) {
            moby->rot_z = angle_add(moby->rot_z, DEG_TO_RAD(90.0f));
        }
        if ((moby->oclass == 0x1F5 || moby->oclass == 0x200) && moby->mission != 0xFF &&
            area_death_counts[moby->mission] < vars->unk_128) {
            crate_remove(moby, 1);
            return;
        }
        flags_before = vars->flags;
        vars->unk_F4 = moby->unk_AC;
        vars->height = 1.0f;
        vars->flags = flags_before | 1;
        src1 = &moby->pos;
        probe_top = *src1;
        probe_bottom = *src1;
        probe_top.z += vars->height * 0.5f;
        probe_bottom.z = 0.1f;
        if (coll_line(&probe_top, &probe_bottom, 2, 0, 0) == 0) {
            vars->below = 0;
            return;
        }
        if (coll_result.moby == 0) {
            moby->pos.z = coll_result.pos.z;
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
            vars->standing_on = (struct CrateMoby *)coll_result.moby;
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
                moby->rot_z = angle_add(moby->rot_z, DEG_TO_RAD(90.0f));
            }
            if ((moby->oclass == 0x1F5 || moby->oclass == 0x200) && moby->mission != 0xFF &&
                area_death_counts[moby->mission] < vars->unk_128) {
                crate_remove(moby, 1);
            } else {
                member_flags = vars->flags;
                vars->unk_F4 = moby->unk_AC;
                vars->height = 1.0f;
                vars->flags = member_flags | 1;
                src2 = &moby->pos;
                probe_top = *src2;
                probe_bottom = *src2;
                probe_top.z += vars->height * 0.5f;
                probe_bottom.z = 0.1f;
                if (coll_line(&probe_top, &probe_bottom, 2, 0, 0) == 0) {
                    vars->below = 0;
                } else {
                    if (coll_result.moby == 0) {
                        moby->pos.z = coll_result.pos.z;
                        vars->below = 0;
                    } else if (moby_is_class_500_to_540(coll_result.moby) == 0 &&
                               (u16)(((struct CrateMoby *)coll_result.moby)->oclass - 0x128) >= 2) {
                        vars->below = 0;
                        moby->update_dist = 0xFF;
                        vars->flags |= 8;
                    } else if (((struct CrateMoby *)coll_result.moby)->vars == 0) {
                        vars->below = 0;
                    } else if (((struct CrateMoby *)coll_result.moby)->group != moby->group) {
                        vars->below = 0;
                    } else if (moby_is_class_500_to_540(coll_result.moby) != 0) {
                        vars->below = (struct CrateMoby *)coll_result.moby;
                        moby->pos = ((struct CrateMoby *)coll_result.moby)->pos;
                        vec_add_ba(&moby->pos, &moby->pos, (u8 *)coll_result.moby + 0xE0);
                        vars = ((struct CrateMoby *)coll_result.moby)->vars;
                        if (moby_is_class_500_to_540(moby) != 0) {
                            vars->next_member = moby;
                        } else {
                            vars->next_member = 0;
                        }
                    } else {
                        vars->below = 0;
                        moby->pos.z = coll_result.pos.z;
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
        vars = member->pvar;
        if (moby_is_class_500_to_540(member) != 0 && vars->below == 0) {
            src4 = &member->position;
            probe_up = *src4;
            probe_down = *src4;
            probe_up.z += vars->height * 0.5f;
            probe_down.z = 0.1f;
            if (coll_line(&probe_up, &probe_down, 2, moby, 0) != 0) {
                if (coll_result.moby != 0 && moby_moving_collision(coll_result.moby) != 0) {
                    if (moby != 0)
                        moby->occlusion = 0x7F80;
                    moby_pin_set(member, coll_result.moby, &member->position, &member->rotation.x, &vars->link_pos,
                                      &vars->link_rot);
                    vars->stack_level = 0;
                    vars->standing_on = (struct CrateMoby *)coll_result.moby;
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
                        vars->link_pos = below_vars->link_pos;
                        vars->link_rot = below_vars->link_rot;
                        vars->standing_on = below_vars->standing_on;
                        vars->stack_level = below_vars->stack_level + 1.0f;
                    }
                }
                if ((vars->unk_F6 != 0 || moby->oclass == 0x1F5 || moby->oclass == 0x200) && vars->next_member != 0 &&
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
                    vec_distance(&moby->pos, &other->position);
                }
                GetNextMobyInGroup(&other, other, 0, 0);
            }
        }
        GetNextMobyInGroup(&moby, moby, 0, 0);
    }
}
/* localdecomp:end func_L01_0033B7C0 */
