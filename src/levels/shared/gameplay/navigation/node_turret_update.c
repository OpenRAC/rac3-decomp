#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/node_turret_update.h"
#include "vu0.h"

/* localdecomp:start func_L39_0055E798 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct NodeTurretMobyClass {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x1C];
    u16 h44;
} NodeTurretMobyClass;

typedef struct TurretGuber {
    u8 pad0[3];
    u8 b3;
    u8 pad4[0x24];
    s32 w28;
    u8 pad2C[0x2D8 - 0x2C];
    void *w2D8;
    void *w2DC;
} TurretGuber;

typedef struct NodeTurretJointLayer {
    u8 pad0[0x70];
    f32 f70;
    u8 pad74[0xC];
} NodeTurretJointLayer;

typedef struct S200_0055E798 {
    u32 w0;
    u32 w4;
    u32 w8;
} S200_0055E798;

typedef struct NodeTurretVars NodeTurretVars;
typedef struct NodeTurretMoby NodeTurretMoby;

struct NodeTurretVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[2];
    u8 b38;
    u8 pad39[5];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x80 - 0x44];
    NodeTurretJointLayer blk[3];
    S200_0055E798 s200;
    f32 f20C;
    u8 pad210[8];
    f32 f218;
    s32 w21C;
    void *w220;
    s32 w224;
    u8 pad228[4];
    s32 w22C;
    s32 w230;
    s32 w234;
    s32 w238;
    f32 f23C;
    u8 pad240[0xC];
    s32 w24C;
    f32 f250;
    f32 f254;
    NodeTurretMoby *p258;
    f32 f25C;
};

struct NodeTurretMoby {
    u8 pad0[0x10];
    u8 q10[0x10];
    u8 b20;
    u8 b21;
    u8 pad22[2];
    NodeTurretMobyClass *p24;
    u8 pad28[4];
    f32 f2C;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[2];
    unsigned long d38;
    u8 pad40[3];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 b60;
    u8 pad61[7];
    NodeTurretVars *p68;
    u8 pad6C[0xC];
    u32 w78;
    u8 pad7C[0x96 - 0x7C];
    u16 h96;
    s32 w98;
    u8 pad9C[0xAA - 0x9C];
    s16 hAA;
    u8 padAC[0xB8 - 0xAC];
    NodeTurretMoby *pB8;
    u8 padBC[2];
    u8 bBE;
    u8 padBF;
    u8 vC0[0x30];
    union {
        u8 q[0x10];
        f32 f[4];
    } uF0;
};

typedef struct TurretLinkVars {
    u8 pad0[0x1C];
    s32 w1C;
    u8 pad20[0xC];
    s32 w2C;
    u8 pad30[0xAC - 0x30];
    s32 wAC;
} TurretLinkVars;

typedef struct TurretLinkMoby {
    u8 pad[0x68];
    TurretLinkVars *p68;
    u8 pad6C[0xC];
    u32 w78;
    u8 pad7C[0x100 - 0x7C];
} TurretLinkMoby;

typedef struct NodeTeamTable {
    u8 pad0[0x40];
    s32 w40[2];
    u8 pad48[0x88 - 0x48];
    s32 w88[8];
} NodeTeamTable;

__asm__(".extern D_L39_0024BF5C, 16");
extern TurretLinkMoby *mp_moby_instances;
extern NodeTeamTable *team_code_table[];
__asm__(".extern D_L39_0024BF5C_0055E798, 4");
__asm__(".extern D_L39_0024BF98, 4");
__asm__(".extern D_L39_0024B3E0, 4");
extern TurretLinkMoby *mp_moby_instances_0055E798;
extern s32 moby_group_last_index;
extern f32 node_turret_yaw_offset;
extern s8 *mp_match_settings_ptr;
extern u32 frame_count_mp;
extern s16 *moby_group_table[];
typedef struct { u8 v[1]; } TeamColourByte;
__asm__(".extern D_L39_002462A8, 16");
__asm__(".extern D_L39_002462A9, 16");
__asm__(".extern D_L39_002462AA, 16");
extern TeamColourByte team_colour_table_mp;
extern TeamColourByte team_colour_table_green_mp;
extern TeamColourByte team_colour_table_blue_mp;

extern s32 turret_link_is_base_light(u8 *);
extern s32 turret_link_is_siege_node(u8 *);
extern void node_turret_reset(NodeTurretMoby *);
extern s32 turret_team_from_link(NodeTurretVars *);
extern void node_turret_fire(NodeTurretMoby *);
extern void node_turret_drive_joints();
extern void node_turret_aim(NodeTurretMoby *, NodeTurretVars *);
extern TurretGuber *moby_get_guber(void *);
extern void moby_sounds_stop_mp(NodeTurretMoby *, s32);
extern TurretGuber *moby_make_guber(NodeTurretMoby *, s32, s32);
extern void func_L39_0061C1E0(NodeTurretMoby *, s32);
extern void turret_link_add_base_light(s32, s32);
extern void turret_link_add_siege_node(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void moby_anim_blend(NodeTurretMoby *, s32, s32, s32);
extern void moby_anim_cut(NodeTurretMoby *, s32, s32);
extern void moby_set_state(NodeTurretMoby *, s32, s32);
extern s32 moby_state_entered(NodeTurretMoby *);
extern NodeTurretMoby *moby_spawn(s32, s32);
extern void moby_remove(NodeTurretMoby *);
extern void moby_update_bounds(NodeTurretMoby *);
extern s32 ball_damage(void *, s32, s32, s32, f32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void fill_words(void *, s32, s32);

/* Moby update of the node turret (0x1A63) and anti-vehicle turret (0x1BBD): creates its guber
   and head moby, then runs the state machine (idle, aim, fire, destroyed, restore) and tints
   both with the owning team's color. */
void node_turret_update(NodeTurretMoby *turret) {
    NodeTurretVars *vars;
    s32 team;
    s32 flag;
    s32 i;
    s32 n;
    f32 range;
    TurretGuber *p;
    void *o;
    TurretLinkMoby *link;

    vars = turret->p68;
    if (turret->h96 < 0xFFFF) {
        turret->h96++;
    }
    team = turret_team_from_link(vars);
    if (turret->b20 != 0 && team != vars->w22C) {
        p = moby_get_guber(turret);
        vars->w22C = team;
        p->w28 = team;
        if (team == 0) {
            turret->bBE = (turret->bBE | 0x10) & 0xF7;
        } else if (team == 1) {
            turret->bBE = (turret->bBE | 0x8) & 0xEF;
        } else {
            turret->bBE &= 0xE7;
        }
    }
    switch (turret->b20) {
    case 0:
        if (mp_match_settings_ptr[0x193] == 0) {
            moby_remove(turret);
            return;
        }
        p = moby_make_guber(turret, -1, 1);
        vars->w22C = -2;
        p->w28 = team;
        func_L39_0061C1E0(turret, -1);
        {
            S200_0055E798 *t = &vars->s200;
            t->w0 = 0xFFFFFFFF;
            t->w4 = 0;
            t->w8 = 0;
        }
        vars->w224 = 0;
        vars->f218 = 0;
        if (vars->w234 == 0) {
            vars->w234 = 3;
        }
        if (vars->w238 == 0) {
            vars->w238 = 30;
        }
        if (vars->f23C == 0) {
            vars->f23C = 75.0f;
        }
        if (vars->f250 == 0) {
            vars->f250 = 16.0f;
        }
        if (vars->f25C == 0) {
            if (vars->w230 != 0) {
                vars->f25C = 128.0f;
            } else {
                vars->f25C = 16.0f;
            }
        }
        range = vars->f25C < vars->f250 ? vars->f250 : vars->f25C;
        i = (s32)range + 15;
        if (turret->b30 < i) {
            turret->b30 = i < 256 ? i : 255;
        }
        if (turret->h32 < turret->b30) {
            turret->h32 = turret->b30;
        }
        turret->uF0.f[2] = angle_add(turret->uF0.f[2], node_turret_yaw_offset * 0.017453292f);
        mat3_from_euler_vu0(turret->vC0, &turret->uF0);
        {
            f32 a = vars->f250 * 0.75f;
            f32 b = vars->f25C * 0.75f;
            vars->w21C = -1;
            vars->f254 = a * a;
            vars->f20C = b * b;
        }
        if (turret->hAA == 0x1A63 || turret->hAA == 0x1BBD) {
            vars->p258 = moby_spawn(0x15CA, 0);
        } else if (turret->hAA == 0x16FE) {
            vars->p258 = moby_spawn(0x1B17, 0);
        }
        if (turret->hAA == 0x1BBD) {
            vars->f40 = 1.5f;
        }
        *(u128_t *)vars->p258->q10 = *(u128_t *)turret->q10;
        *(u128_t *)vars->p258->uF0.q = *(u128_t *)turret->uF0.q;
        vars->p258->f2C = vars->p258->p24->f24 * (turret->f2C / turret->p24->f24);
        vars->p258->h32 = turret->h32;
        vars->p258->b31 = 1;
        vars->p258->pB8 = turret;
        vars->p258->d38 = turret->d38;
        moby_update_bounds(vars->p258);
        turret->w98 = 0;
        turret->h34 = (turret->h34 | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(turret, 1);
        vars->b3E = 3;
        turret->h34 |= 0x4000;
        vars->f30 = vars->h34;
        if (vars->w230 != 0) {
            moby_anim_cut(turret, 2, 0);
            turret->f48 = 1.0f;
            moby_set_state(turret, 3, -1);
        } else {
            moby_set_state(turret, 1, -1);
        }
        fill_words(&vars->blk[0], 0, 0x80);
        fill_words(&vars->blk[1], 0, 0x80);
        fill_words(&vars->blk[2], 0, 0x80);
        vars->blk[0].f70 = 1.0f;
        vars->blk[1].f70 = 1.0f;
        vars->blk[2].f70 = 1.0f;
        break;
    case 1:
        if (vars->w230 == 0) {
            vars->b38 = team;
            if (moby_state_entered(turret) != 0) {
                if (turret->b43 != 1) {
                    moby_anim_blend(turret, 1, 0, 10);
                }
                turret->f48 = -1.0f;
                link = &mp_moby_instances[vars->w24C];
                if (turret_link_is_base_light((u8 *)link) != 0) {
                    turret_link_add_base_light(link->p68->w1C, turret->b21);
                } else if (turret_link_is_siege_node((u8 *)link) != 0) {
                    turret_link_add_siege_node(link->p68->w2C, turret->b21);
                }
            }
            if (turret->b60 & 2) {
                moby_anim_cut(turret, 0, 0);
                turret->w98 = 0;
                turret->h34 = (turret->h34 | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(turret, 1);
                vars->p258->h34 &= 0xFFBE;
                vars->p258->h34 |= vars->p258->p24->h44 & 0x1000;
                vars->p258->w98 = vars->p258->p24->w10;
            }
        } else {
            moby_set_state(turret, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(turret) != 0) {
            vars->p258->h34 |= 0x41;
            vars->p258->h34 &= 0xEFFF;
            vars->p258->w98 = 0;
            moby_sounds_stop_mp(vars->p258, 1);
            turret->h34 &= 0xFFBE;
            turret->h34 |= turret->p24->h44 & 0x1000;
            turret->w98 = turret->p24->w10;
            if (turret->b43 != 2) {
                moby_anim_blend(turret, 2, 0, 10);
            }
            turret->f48 = 1.0f;
        }
        break;
    case 9:
        if ((frame_count_mp & 0x1F) == 0) {
            turret->w98 = 0;
            turret->h34 = (turret->h34 | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(turret, 1);
            if (vars->p258 != 0) {
                vars->p258->h34 |= 0x41;
                vars->p258->h34 &= 0xEFFF;
                vars->p258->w98 = 0;
                moby_sounds_stop_mp(vars->p258, 1);
            }
            if (ball_damage(&turret->q10, 1, 0, 0, 0.75f) == 0) {
                node_turret_reset(turret);
                if (vars->w230 != 0) {
                    moby_set_state(turret, 3, -1);
                } else {
                    if (turret->b43 != 0) {
                        moby_anim_blend(turret, 0, 0, 1);
                    }
                    turret->f48 = 1.0f;
                    moby_set_state(turret, 1, -1);
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(turret) != 0) {
            node_turret_aim(turret, vars);
            vars->p258->h34 |= 0x41;
            vars->p258->h34 &= 0xEFFF;
            vars->p258->w98 = 0;
            moby_sounds_stop_mp(vars->p258, 1);
            turret->h34 &= 0xFFBE;
            turret->h34 |= turret->p24->h44 & 0x1000;
            turret->w98 = turret->p24->w10;
            if (turret->b43 != 1) {
                moby_anim_blend(turret, 1, 0, 10);
            }
            turret->f48 = 1.0f;
        }
        if (turret->b60 & 2) {
            if (turret->b43 != 2) {
                moby_anim_blend(turret, 2, 0, 10);
            }
            turret->f48 = 1.0f;
            moby_set_state(turret, 4, -1);
        }
        node_turret_drive_joints(turret, vars);
        break;
    case 4:
        node_turret_aim(turret, vars);
        if ((turret->b60 & 2) || turret->h96 >= 11) {
            node_turret_fire(turret);
        }
        node_turret_drive_joints(turret, vars);
        if (turret->hAA == 0x1A63) {
            TurretGuber *tt;
            o = 0;
            tt = moby_get_guber(vars->w220);
            if (tt != 0) {
                if ((tt->b3 & 0xF) == 0) {
                    o = tt;
                }
            }
            if (o == 0) {
                break;
            }
            if (mp_profile_flag_test(o, 0x1D) != 0) {
                break;
            }
            flag = 1;
            if (mp_match_settings_ptr != 0) {
                if (mp_match_settings_ptr[0x18F] == 0) {
                    flag = 0;
                }
            }
            if (flag == 0) {
                break;
            }
            n = vars->w22C;
            if (n >= 0) {
                if (n < 2) {
                    TurretLinkVars *q = ((TurretLinkMoby *)((u8 *)mp_moby_instances + (team_code_table[0]->w40[n] << 8)))->p68;
                    s16 *lst = moby_group_table[q->wAC];
                    for (;;) {
                        s32 k = q->wAC;
                        TurretLinkMoby *le;
                        if ((u8)k == 0xFF) {
                            break;
                        }
                        if (moby_group_last_index < k) {
                            break;
                        }
                        if (lst == 0) {
                            break;
                        }
                        if (lst[-1] < 0) {
                            if (lst != moby_group_table[k]) {
                                break;
                            }
                        }
                        le = (TurretLinkMoby *)((u8 *)mp_moby_instances + ((*lst & 0x7FFF) << 8));
                        if (le == 0) {
                            break;
                        }
                        if ((NodeTurretMoby *)le == turret) {
                            flag = 0;
                            break;
                        }
                        lst++;
                    }
                }
            }
            if (flag != 0) {
                help_show_mp(o, 0x1D);
            }
        } else if (turret->hAA == 0x1BBD) {
            TurretGuber *tt;
            tt = moby_get_guber(vars->w220);
            if (tt == 0) {
                break;
            }
            if ((tt->b3 & 0xF) != 3) {
                break;
            }
            o = tt->w2D8;
            if (o == 0) {
                o = tt->w2DC;
                if (o == 0) {
                    break;
                }
            }
            if (mp_profile_flag_test(o, 0x20) != 0) {
                break;
            }
            help_show_mp(o, 0x20);
        }
        break;
    case 5:
        node_turret_aim(turret, vars);
        node_turret_drive_joints(turret, vars);
        if (moby_state_entered(turret) != 0) {
            if (turret->b43 != 3) {
                moby_anim_blend(turret, 3, 0, 5);
            }
            turret->f48 = 1.0f;
        }
        if (turret->b60 & 2) {
            if (turret->b43 != 2) {
                moby_anim_blend(turret, 2, 0, 5);
            }
            turret->f48 = 1.0f;
            turret->b20 = 4;
            vars->f218 = rand_range_mp(-0.15f, 0.05f);
        }
        break;
    case 6:
    case 7:
        if ((turret->h34 & 1) == 0 || (vars->p258->h34 & 1) == 0) {
            turret->w98 = 0;
            turret->h34 = (turret->h34 | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(turret, 1);
            vars->p258->h34 |= 0x41;
            vars->p258->h34 &= 0xEFFF;
            vars->p258->w98 = 0;
            moby_sounds_stop_mp(vars->p258, 1);
        }
        break;
    case 8:
        break;
    }
    i = vars->w24C;
    if (i >= 0) {
        if (turret_link_is_base_light((u8 *)&mp_moby_instances_0055E798[i])) {
            s32 c = team_code_table[0]->w88[mp_moby_instances[vars->w24C].p68->w1C];
            if (c >= 0) {
                s32 o = c * 3;
                turret->w78 = 0x80000000 | (team_colour_table_blue_mp.v[o] << 16) | (team_colour_table_green_mp.v[o] << 8) | team_colour_table_mp.v[o];
            } else {
                turret->w78 = 0x80FFFFFF;
            }
        } else if (turret_link_is_siege_node((u8 *)&mp_moby_instances[vars->w24C])) {
            turret->w78 = mp_moby_instances_0055E798[vars->w24C].w78;
        }
        if (vars->p258 != 0) {
            vars->p258->w78 = turret->w78;
        }
    }
}
/* localdecomp:end func_L39_0055E798 */

/* localdecomp:start func_L39_0055F3C0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0055F3C0;
typedef struct G_0055F3C0 {
    u8 pad0[0x220];
    void *w220;
    u8 pad224[4];
    s32 w228;
    s32 w22C;
    s32 w230;
    s32 w234;
    s32 w238;
    f32 f23C;
    f32 f240;
    s32 w244;
    s32 w248;
    u8 pad24C[4];
    f32 f250;
    u8 pad254[8];
    f32 f25C;
} G_0055F3C0;
__asm__(".extern D_L39_0024B3E4, 4");
__asm__(".extern D_L39_0024B3E8, 4");
__asm__(".extern D_L39_0024B3EC, 4");
__asm__(".extern D_L39_0024B3F0, 4");
__asm__(".extern D_L39_0024B3F4, 4");
__asm__(".extern D_L39_0024B3F8, 4");
extern s32 node_turret_ember_colour_neutral;
extern s32 node_turret_ember_colour_team0;
extern s32 node_turret_ember_colour_team1;
extern s32 node_turret_impact_colour_neutral;
extern s32 node_turret_impact_colour_team0;
extern s32 node_turret_impact_colour_team1;
extern V_0055F3C0 *coll_hit_moby __attribute__((section(".data")));
extern V_0055F3C0 coll_hit_point_mp;
extern u8 hero_value_decode_table[];

/* Fires the turret when its cooldown has run out and it has a target: aims a shot from the head
   joint (leading a hero in state 0x37), launches the projectile for its kind and team and
   restarts the cooldown. */
void node_turret_fire(NodeTurretMoby *turret) {
    extern s32 timer_tick(void *);
    extern void moby_joint_matrix(void *, s32, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_distance(void *, void *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern s32 func_L39_0055D7F8(void *);
    extern void node_turret_missile_spawn(NodeTurretMoby *, void *, void *, s32, s32, f32, void *, f32, s32, f32);
    extern void bolt_spawn_mp(NodeTurretMoby *, void *, void *, s32, s32, f32, f32, f32);
    G_0055F3C0 *vars = (G_0055F3C0 *)turret->p68;
    TurretGuber *hero_target;
    s32 lim;
    V_0055F3C0 joint[4];
    V_0055F3C0 far_point;
    V_0055F3C0 near_point;
    V_0055F3C0 direction;
    V_0055F3C0 t70;
    V_0055F3C0 *hit_target;
    TurretGuber *e;
    s32 n;
    s32 c7;
    s32 c8;

    if (timer_tick(&vars->w228) == 0) {
        return;
    }
    if (vars->w220 == 0) {
        return;
    }
    moby_set_state(turret, 5, -1);
    moby_joint_matrix(turret, 1, joint);
    vec_set_length(&near_point, &joint[1], -2.0f);
    vec_add_ab(&near_point, &near_point, &joint[3]);
    vec_set_length(&far_point, &joint[1], -120.0f);
    vec_add_ab(&far_point, &far_point, &joint[3]);
    turret->w98 = 0;
    if (ball_damage(&joint[3], 1, 0, 0, 1.5f) != 0 && (hit_target = coll_hit_moby) != 0 && hit_target == vars->w220) {
        qzero(&t70);
        t70.x = hit_target->x * 0.0009765625f;
        t70.y = hit_target->y * 0.0009765625f;
        t70.z = hit_target->z * 0.0009765625f;
        vec_sub_ab(&direction, &t70, &joint[3]);
    } else if (coll_line(&near_point, &far_point, 0, 0, 0) != 0) {
        vec_sub_ba(&direction, &coll_hit_point_mp, &joint[3]);
        hero_target = 0;
        e = moby_get_guber(vars->w220);
        if (e != 0) {
            if ((e->b3 & 0xF) == 0) {
                hero_target = e;
            }
        }
        if (hero_target != 0) {
            u8 *c = (u8 *)hero_target + 0x19E4;
            u32 w1;
            if (*c == 0) {
                w1 = 0;
            } else {
                s32 cn = *c;
                u8 *d = (u8 *)&t70;
                s32 n1 = cn + 1;
                s32 k = ((u32)c - cn) & 7;
                s32 i;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[n1 + ((k + i) & 7) * 255];
                }
                ((u32 *)&t70)[0] ^= (u32)c;
                ((u32 *)&t70)[1] ^= ((u32 *)&t70)[0];
                w1 = ((u32 *)&t70)[1];
            }
            if ((w1 ^ 0x37) == 0) {
                f32 fd = vec_distance(&near_point, (u8 *)hero_target + 0xA0);
                vec_scale(&t70, (u8 *)hero_target + 0x20, fd / (vars->f23C * 0.020000001f) * 0.060000002f);
                vec_add_ba(&t70, &coll_hit_point_mp, &t70);
                vec_sub_ab(&direction, &t70, &joint[3]);
            }
        }
    } else {
        vec_sub_ab(&direction, &far_point, &joint[3]);
    }
    vec_set_length(&direction, &direction, vars->f23C * 0.020000001f);
    turret->w98 = turret->p24->w10;
    if (vars->w230 != 0) {
        lim = vars->w248;
        if (func_L39_0055D7F8(vars->w220) != 0) {
            n = (s32)(vars->f25C / vars->f23C * 50.0f) + 17;
        } else {
            n = (s32)(vars->f250 / vars->f23C * 50.0f) + 8;
        }
        node_turret_missile_spawn(turret, &joint[3], &direction, vars->w234, 0x80FFFFFF, 3.0f, vars->w220,
                          (f32)vars->w244 * 0.017453292f * 0.020000001f, lim < n ? n : lim, vars->f240);
    } else {
        c7 = node_turret_ember_colour_neutral;
        c8 = node_turret_impact_colour_neutral;
        if (vars->w22C == 0) {
            c7 = node_turret_ember_colour_team0;
            c8 = node_turret_impact_colour_team0;
        } else if (vars->w22C == 1) {
            c7 = node_turret_ember_colour_team1;
            c8 = node_turret_impact_colour_team1;
        }
        {
            f32 s = (f32)vars->w234;
            t70 = joint[3];
            bolt_spawn_mp(turret, &t70, &direction, c7, c8, s, 1.0f, 25.0f);
        }
    }
    vars->w228 = (vars->w238 * 5 + 2) / 6;
}
/* localdecomp:end func_L39_0055F3C0 */

/* localdecomp:start func_L39_0055F808 */
typedef struct O_0055F808 {
    u8 pad0[0xE8];
    f32 fE8;
    u8 padEC[0x160 - 0xEC];
    f32 f160;
    u8 pad164[0x1E0 - 0x164];
    f32 f1E0;
    u8 pad1E4[0x210 - 0x1E4];
    f32 f210;
    f32 f214;
} O_0055F808;
typedef struct A_0055F808 {
    u8 pad0[0xF8];
    f32 fF8;
} A_0055F808;
__asm__(".extern D_L39_0024B3D0, 4");
__asm__(".extern D_L39_0024B3D4, 4");
__asm__(".extern D_L39_0024B3D8, 4");
__asm__(".extern D_L39_0024B3DC, 4");
extern f32 node_turret_yaw_joint_gain;
extern f32 node_turret_yaw_joint_damping;
extern f32 node_turret_pitch_joint_gain;
extern f32 node_turret_pitch_joint_damping;
extern f32 angle_sub(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Drives the turret's three joint layers: the first by the yaw difference to the aim yaw, the
   other two by the aim pitch (the last at 0.35 of it). */
void node_turret_drive_joints(A_0055F808 *turret, O_0055F808 *vars)
{
    vars->fE8 = angle_sub(vars->f210, turret->fF8);
    joint_layer_drive(turret, (u8 *)vars + 0x80, 0, node_turret_yaw_joint_gain * 1.44f, node_turret_yaw_joint_damping * 1.44f);
    vars->f160 = vars->f214;
    joint_layer_drive(turret, (u8 *)vars + 0x100, 2, node_turret_pitch_joint_gain * 1.44f, node_turret_pitch_joint_damping * 1.44f);
    vars->f1E0 = vars->f214 * 0.35f;
    joint_layer_drive(turret, (u8 *)vars + 0x180, 3, node_turret_pitch_joint_gain * 1.44f, node_turret_pitch_joint_damping * 1.44f);
}
/* localdecomp:end func_L39_0055F808 */
