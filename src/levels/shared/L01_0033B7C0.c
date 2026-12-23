#include "common.h"

/* localdecomp:start func_L01_0033B7C0 */
#include "vu0.h"
typedef int Q_0033B7C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0033B7C0;
struct Vars_0033B7C0;
typedef struct M_0033B7C0 {
    u8 p0[0x10];
    V_0033B7C0 pos;
    u8 state;
    u8 group;
    u8 p22[0x30 - 0x22];
    u8 update_dist;
    u8 p31[0x36 - 0x31];
    s16 occlusion;
    u8 p38[0x68 - 0x38];
    struct Vars_0033B7C0 *vars;
    u8 p6c[0xAA - 0x6C];
    s16 oclass;
    u16 hAC;
    u8 pAE[0xB0 - 0xAE];
    u8 mission;
    u8 pB1[0xF0 - 0xB1];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} M_0033B7C0;
typedef struct Vars_0033B7C0 {
    u8 p0[0xD0];
    M_0033B7C0 *next_member;
    M_0033B7C0 *below;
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
    M_0033B7C0 *standing_on;
    f32 stack_level;
    s32 i128;
} Vars_0033B7C0;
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
    M_0033B7C0 *moby;
    u8 p1c[0x28 - 0x1C];
    f32 point_z;
} H_0033B7C0;
extern s32 D_001D4CA8[] __attribute__((section(".sdata")));
extern R_0033B7C0 *D_L01_0021F6C0[];
extern H_0033B7C0 D_L01_001EAA00;
extern void *func_L01_0043B548(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_0033D188(void *, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003C4B50(void *);
extern u8 *func_003C4D58(void *);
extern void func_L01_0044CB18(void *, void *, void *, void *, void *, void *);
extern s32 func_L01_00445C48(void *, s32, s32, s32);
extern s32 func_L01_00445D30(void *, void *, s32, s32);
extern f32 func_0038CF00(void *, void *);

/* Settles a crate or its whole group into stacks: probes the ground under each one, links each
   crate to the one below and passes a moving surface up the stack. A lone crate of class 0x1F4
   may also get a random quarter turn. */
void func_L01_0033B7C0(M_0033B7C0 *moby) {
    V_0033B7C0 probe_top;
    V_0033B7C0 probe_bottom;
    V_0033B7C0 probe_up;
    V_0033B7C0 probe_down;
    M_0033B7C0 *member;
    M_0033B7C0 *other;
    Vars_0033B7C0 *vars;
    Vars_0033B7C0 *below_vars;
    V_0033B7C0 *src1, *src2, *src4;
    R_0033B7C0 *route;
    s32 group, flags_before, i, member_flags;

    vars = moby->vars;
    func_L01_0043B548(0x19E1, 0x6C);
    group = moby->group;
    vars->flags |= 4;
    if (group == 0xFF) {
        if (moby->oclass == 0x1F4 && func_00382468(2) != 0 && moby->rot_x == 0.0f && moby->rot_y == 0.0f) {
            moby->rot_z = func_0038DAB8(moby->rot_z, 1.5707964f);
        }
        if ((moby->oclass == 0x1F5 || moby->oclass == 0x200) && moby->mission != 0xFF &&
            D_001D4CA8[moby->mission] < vars->i128) {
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
        if (func_003D3CB0(&probe_top, &probe_bottom, 2, 0, 0) == 0) {
            vars->below = 0;
            return;
        }
        if (D_L01_001EAA00.moby == 0) {
            moby->pos.z = D_L01_001EAA00.point_z;
            vars->below = 0;
            return;
        }
        if (func_003C4B50(D_L01_001EAA00.moby) != 0)
            return;
        vars->below = 0;
        vars->flags |= 8;
        if (func_003C4D58(D_L01_001EAA00.moby) != 0) {
            if (moby != 0)
                moby->occlusion = 0x7F80;
            /* RAC2's GroundAttachedUpdate in src/game/0030F7B0.c passes the same unset member slot
               on the ungrouped path. The RAC3 pose helper ignores this first argument. */
            func_L01_0044CB18(member, D_L01_001EAA00.moby, &moby->pos, &moby->rot_x, &vars->link_pos,
                              &vars->link_rot);
            vars->stack_level = 0;
            vars->standing_on = D_L01_001EAA00.moby;
        }
        return;
    }

    func_L01_00445C48(&moby, group, 0, 0);
    /* Empty and exhausted groups share the start of the support pass. RAC2's
       snd_BankLoadByLoc (src/core/00132318-g8.c) likewise enters a real loop
       at its completion block. SN keeps the mission test inside the aligned loop. */
    if (moby == 0) goto begin_stacks;
    for (;;) {
        vars = moby->vars;
        if (func_003C4B50(moby) != 0) {
            if (moby->oclass == 0x1F4 && func_00382468(2) != 0 && moby->rot_x == 0.0f && moby->rot_y == 0.0f) {
                moby->rot_z = func_0038DAB8(moby->rot_z, 1.5707964f);
            }
            if ((moby->oclass == 0x1F5 || moby->oclass == 0x200) && moby->mission != 0xFF &&
                D_001D4CA8[moby->mission] < vars->i128) {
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
                if (func_003D3CB0(&probe_top, &probe_bottom, 2, 0, 0) == 0) {
                    vars->below = 0;
                } else {
                    if (D_L01_001EAA00.moby == 0) {
                        moby->pos.z = D_L01_001EAA00.point_z;
                        vars->below = 0;
                    } else if (func_003C4B50(D_L01_001EAA00.moby) == 0 &&
                               (u16)(D_L01_001EAA00.moby->oclass - 0x128) >= 2) {
                        vars->below = 0;
                        moby->update_dist = 0xFF;
                        vars->flags |= 8;
                    } else if (D_L01_001EAA00.moby->vars == 0) {
                        vars->below = 0;
                    } else if (D_L01_001EAA00.moby->group != moby->group) {
                        vars->below = 0;
                    } else if (func_003C4B50(D_L01_001EAA00.moby) != 0) {
                        vars->below = D_L01_001EAA00.moby;
                        *(Q_0033B7C0 *)&moby->pos = *(Q_0033B7C0 *)&D_L01_001EAA00.moby->pos;
                        vec_add_ba(&moby->pos, &moby->pos, (u8 *)D_L01_001EAA00.moby + 0xE0);
                        vars = D_L01_001EAA00.moby->vars;
                        if (func_003C4B50(moby) != 0) {
                            vars->next_member = moby;
                        } else {
                            vars->next_member = 0;
                        }
                    } else {
                        vars->below = 0;
                        moby->pos.z = D_L01_001EAA00.point_z;
                    }
                }
            }
        }
        func_L01_00445D30(&moby, moby, 0, 0);
        if (moby == 0) {
        begin_stacks:
            func_L01_00445C48(&member, group, 0, 0);
            break;
        }
    }
    while (member != 0) {
        vars = member->vars;
        if (func_003C4B50(member) != 0 && vars->below == 0) {
            src4 = &member->pos;
            *(Q_0033B7C0 *)&probe_up = *(Q_0033B7C0 *)src4;
            *(Q_0033B7C0 *)&probe_down = *(Q_0033B7C0 *)src4;
            probe_up.z += vars->height * 0.5f;
            probe_down.z = 0.1f;
            if (func_003D3CB0(&probe_up, &probe_down, 2, moby, 0) != 0) {
                if (D_L01_001EAA00.moby != 0 && func_003C4D58(D_L01_001EAA00.moby) != 0) {
                    if (moby != 0)
                        moby->occlusion = 0x7F80;
                    func_L01_0044CB18(member, D_L01_001EAA00.moby, &member->pos, &member->rot_x, &vars->link_pos,
                                      &vars->link_rot);
                    vars->stack_level = 0;
                    vars->standing_on = D_L01_001EAA00.moby;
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
                    route = D_L01_0021F6C0[vars->route_index];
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
                            for (i = 0; i < D_L01_0021F6C0[vars->route_index]->count; i++) {
                                D_L01_0021F6C0[vars->route_index]->entries[i].state = 0;
                            }
                        }
                    }
                }
            }
        }
        func_L01_00445D30(&member, member, 0, 0);
    }

    func_L01_00445C48(&moby, group, 0, 0);
    while (moby != 0) {
        if (func_003C4B50(moby) != 0) {
            func_L01_00445D30(&other, moby, 0, 0);
            while (other != 0) {
                if (func_003C4B50(other) != 0) {
                    func_0038CF00(&moby->pos, &other->pos);
                }
                func_L01_00445D30(&other, other, 0, 0);
            }
        }
        func_L01_00445D30(&moby, moby, 0, 0);
    }
}
/* localdecomp:end func_L01_0033B7C0 */
