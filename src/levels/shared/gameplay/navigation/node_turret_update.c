#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/node_turret_update.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0055E798 */

typedef struct NodeTurretMobyClass {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x10];
    f32 unk_24;
    u8 pad28[0x1C];
    u16 unk_44;
} NodeTurretMobyClass;

typedef struct TurretGuber {
    /* 0x00 */ u8 pad0[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x1C];
    /* 0x20 */ u8 unk_20[0x8];
    /* 0x28 */ s32 team;
    /* 0x2C */ u8 unk_2C[0x74];
    /* 0xA0 */ vu0_v4 unk_A0;
    /* 0xB0 */ u8 unk_B0[0x228];
    /* 0x2D8 */ void *unk_2D8;
    /* 0x2DC */ void *unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x1704];
    /* 0x19E4 */ u8 unk_19E4[0x10];
} TurretGuber;

typedef struct NodeTurretJointLayer {
    u8 pad0[0x70];
    f32 unk_70;
    u8 pad74[0xC];
} NodeTurretJointLayer;

typedef struct S200_0055E798 {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} S200_0055E798;

typedef struct NodeTurretVars NodeTurretVars;
typedef struct NodeTurretMoby NodeTurretMoby;

struct NodeTurretVars {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[2];
    u8 team;
    u8 pad39[5];
    u8 life_state;
    u8 pad3F;
    f32 aim_height;
    u8 pad44[0x80 - 0x44];
    NodeTurretJointLayer blk[3];
    S200_0055E798 unk_200;
    f32 unk_20C;
    u8 pad210[8];
    f32 unk_218;
    s32 unk_21C;
    void *moby;
    s32 unk_224;
    u8 pad228[4];
    s32 team2;
    s32 unk_230;
    s32 unk_234;
    s32 unk_238;
    f32 unk_23C;
    u8 pad240[0xC];
    s32 mp_moby_instance_index;
    f32 unk_250;
    f32 unk_254;
    NodeTurretMoby *moby2;
    f32 unk_25C;
};

struct NodeTurretMoby {
    u8 pad0[0x10];
    u8 position[0x10];
    u8 state;
    u8 group;
    u8 pad22[2];
    NodeTurretMobyClass *pclass;
    u8 pad28[4];
    f32 scale;
    u8 update_dist;
    u8 in_view;
    s16 draw_dist;
    u16 mode_flags;
    u8 pad36[2];
    unsigned long light;
    u8 pad40[3];
    u8 cur_seq;
    u8 pad44[4];
    f32 anim_speed;
    u8 pad4C[0x60 - 0x4C];
    u8 anim_flags;
    u8 pad61[7];
    NodeTurretVars *pvar;
    u8 pad6C[0xC];
    u32 glow_color;
    u8 pad7C[0x96 - 0x7C];
    u16 counter;
    s32 collision;
    u8 pad9C[0xAA - 0x9C];
    s16 oclass;
    u8 padAC[0xB8 - 0xAC];
    NodeTurretMoby *turret;
    u8 padBC[2];
    u8 pending_flags;
    u8 padBF;
    u8 matrix[0x30];
    union {
        u8 q[0x10];
        f32 f[4];
    } rotation;
};

typedef struct TurretLinkVars {
    u8 pad0[0x1C];
    s32 unk_1C;
    u8 pad20[0xC];
    s32 unk_2C;
    u8 pad30[0xAC - 0x30];
    s32 moby_group_index;
} TurretLinkVars;


__asm__(".extern D_L39_0024BF5C, 16");
extern struct Moby *mp_moby_instances;
extern struct TeamCodeTable *team_code_table[];
__asm__(".extern D_L39_0024BF5C_0055E798, 4");
__asm__(".extern D_L39_0024BF98, 4");
__asm__(".extern D_L39_0024B3E0, 4");
extern struct Moby *mp_moby_instances_0055E798;
extern s32 moby_group_last_index;
extern f32 node_turret_yaw_offset;
extern struct MpMatchSettings *mp_match_settings_ptr;
extern u32 frame_count_mp;
extern s16 *moby_group_table[];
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
extern void autoaim_table_add(NodeTurretMoby *, s32);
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
    struct Moby *link;

    vars = turret->pvar;
    if (turret->counter < 0xFFFF) {
        turret->counter++;
    }
    team = turret_team_from_link(vars);
    if (turret->state != 0 && team != vars->team2) {
        p = moby_get_guber(turret);
        vars->team2 = team;
        p->team = team;
        if (team == 0) {
            turret->pending_flags = (turret->pending_flags | 0x10) & 0xF7;
        } else if (team == 1) {
            turret->pending_flags = (turret->pending_flags | 0x8) & 0xEF;
        } else {
            turret->pending_flags &= 0xE7;
        }
    }
    switch (turret->state) {
    case 0:
        if (mp_match_settings_ptr->options.node_turrets == 0) {
            moby_remove(turret);
            return;
        }
        p = moby_make_guber(turret, -1, 1);
        vars->team2 = -2;
        p->team = team;
        autoaim_table_add(turret, -1);
        {
            S200_0055E798 *t = &vars->unk_200;
            t->unk_00 = 0xFFFFFFFF;
            t->unk_04 = 0;
            t->unk_08 = 0;
        }
        vars->unk_224 = 0;
        vars->unk_218 = 0;
        if (vars->unk_234 == 0) {
            vars->unk_234 = 3;
        }
        if (vars->unk_238 == 0) {
            vars->unk_238 = 30;
        }
        if (vars->unk_23C == 0) {
            vars->unk_23C = 75.0f;
        }
        if (vars->unk_250 == 0) {
            vars->unk_250 = 16.0f;
        }
        if (vars->unk_25C == 0) {
            if (vars->unk_230 != 0) {
                vars->unk_25C = 128.0f;
            } else {
                vars->unk_25C = 16.0f;
            }
        }
        range = vars->unk_25C < vars->unk_250 ? vars->unk_250 : vars->unk_25C;
        i = (s32)range + 15;
        if (turret->update_dist < i) {
            turret->update_dist = i < 256 ? i : 255;
        }
        if (turret->draw_dist < turret->update_dist) {
            turret->draw_dist = turret->update_dist;
        }
        turret->rotation.f[2] = angle_add(turret->rotation.f[2], node_turret_yaw_offset * DEG_TO_RAD(1.0f));
        mat3_from_euler_vu0(turret->matrix, &turret->rotation);
        {
            f32 a = vars->unk_250 * 0.75f;
            f32 b = vars->unk_25C * 0.75f;
            vars->unk_21C = -1;
            vars->unk_254 = a * a;
            vars->unk_20C = b * b;
        }
        if (turret->oclass == 0x1A63 || turret->oclass == 0x1BBD) {
            vars->moby2 = moby_spawn(0x15CA, 0);
        } else if (turret->oclass == 0x16FE) {
            vars->moby2 = moby_spawn(0x1B17, 0);
        }
        if (turret->oclass == 0x1BBD) {
            vars->aim_height = 1.5f;
        }
        *(vu0_q *)vars->moby2->position = *(vu0_q *)turret->position;
        *(vu0_q *)vars->moby2->rotation.q = *(vu0_q *)turret->rotation.q;
        vars->moby2->scale = vars->moby2->pclass->unk_24 * (turret->scale / turret->pclass->unk_24);
        vars->moby2->draw_dist = turret->draw_dist;
        vars->moby2->in_view = 1;
        vars->moby2->turret = turret;
        vars->moby2->light = turret->light;
        moby_update_bounds(vars->moby2);
        turret->collision = 0;
        turret->mode_flags = (turret->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(turret, 1);
        vars->life_state = 3;
        turret->mode_flags |= 0x4000;
        vars->health = vars->max_health;
        if (vars->unk_230 != 0) {
            moby_anim_cut(turret, 2, 0);
            turret->anim_speed = 1.0f;
            moby_set_state(turret, 3, -1);
        } else {
            moby_set_state(turret, 1, -1);
        }
        fill_words(&vars->blk[0], 0, 0x80);
        fill_words(&vars->blk[1], 0, 0x80);
        fill_words(&vars->blk[2], 0, 0x80);
        vars->blk[0].unk_70 = 1.0f;
        vars->blk[1].unk_70 = 1.0f;
        vars->blk[2].unk_70 = 1.0f;
        break;
    case 1:
        if (vars->unk_230 == 0) {
            vars->team = team;
            if (moby_state_entered(turret) != 0) {
                if (turret->cur_seq != 1) {
                    moby_anim_blend(turret, 1, 0, 10);
                }
                turret->anim_speed = -1.0f;
                link = &mp_moby_instances[vars->mp_moby_instance_index];
                if (turret_link_is_base_light((u8 *)link) != 0) {
                    turret_link_add_base_light(((struct TurretLinkVars *)link->pvar)->unk_1C, turret->group);
                } else if (turret_link_is_siege_node((u8 *)link) != 0) {
                    turret_link_add_siege_node(((struct TurretLinkVars *)link->pvar)->unk_2C, turret->group);
                }
            }
            if (turret->anim_flags & 2) {
                moby_anim_cut(turret, 0, 0);
                turret->collision = 0;
                turret->mode_flags = (turret->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(turret, 1);
                vars->moby2->mode_flags &= 0xFFBE;
                vars->moby2->mode_flags |= vars->moby2->pclass->unk_44 & 0x1000;
                vars->moby2->collision = vars->moby2->pclass->collision;
            }
        } else {
            moby_set_state(turret, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(turret) != 0) {
            vars->moby2->mode_flags |= 0x41;
            vars->moby2->mode_flags &= 0xEFFF;
            vars->moby2->collision = 0;
            moby_sounds_stop_mp(vars->moby2, 1);
            turret->mode_flags &= 0xFFBE;
            turret->mode_flags |= turret->pclass->unk_44 & 0x1000;
            turret->collision = turret->pclass->collision;
            if (turret->cur_seq != 2) {
                moby_anim_blend(turret, 2, 0, 10);
            }
            turret->anim_speed = 1.0f;
        }
        break;
    case 9:
        if ((frame_count_mp & 0x1F) == 0) {
            turret->collision = 0;
            turret->mode_flags = (turret->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(turret, 1);
            if (vars->moby2 != 0) {
                vars->moby2->mode_flags |= 0x41;
                vars->moby2->mode_flags &= 0xEFFF;
                vars->moby2->collision = 0;
                moby_sounds_stop_mp(vars->moby2, 1);
            }
            if (ball_damage(&turret->position, 1, 0, 0, 0.75f) == 0) {
                node_turret_reset(turret);
                if (vars->unk_230 != 0) {
                    moby_set_state(turret, 3, -1);
                } else {
                    if (turret->cur_seq != 0) {
                        moby_anim_blend(turret, 0, 0, 1);
                    }
                    turret->anim_speed = 1.0f;
                    moby_set_state(turret, 1, -1);
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(turret) != 0) {
            node_turret_aim(turret, vars);
            vars->moby2->mode_flags |= 0x41;
            vars->moby2->mode_flags &= 0xEFFF;
            vars->moby2->collision = 0;
            moby_sounds_stop_mp(vars->moby2, 1);
            turret->mode_flags &= 0xFFBE;
            turret->mode_flags |= turret->pclass->unk_44 & 0x1000;
            turret->collision = turret->pclass->collision;
            if (turret->cur_seq != 1) {
                moby_anim_blend(turret, 1, 0, 10);
            }
            turret->anim_speed = 1.0f;
        }
        if (turret->anim_flags & 2) {
            if (turret->cur_seq != 2) {
                moby_anim_blend(turret, 2, 0, 10);
            }
            turret->anim_speed = 1.0f;
            moby_set_state(turret, 4, -1);
        }
        node_turret_drive_joints(turret, vars);
        break;
    case 4:
        node_turret_aim(turret, vars);
        if ((turret->anim_flags & 2) || turret->counter >= 11) {
            node_turret_fire(turret);
        }
        node_turret_drive_joints(turret, vars);
        if (turret->oclass == 0x1A63) {
            TurretGuber *tt;
            o = 0;
            tt = moby_get_guber(vars->moby);
            if (tt != 0) {
                if ((tt->unk_03 & 0xF) == 0) {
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
                if (mp_match_settings_ptr->options.nodes == 0) {
                    flag = 0;
                }
            }
            if (flag == 0) {
                break;
            }
            n = vars->team2;
            if (n >= 0) {
                if (n < 2) {
                    TurretLinkVars *q = ((struct Moby *)((u8 *)mp_moby_instances + (team_code_table[0]->unk_40[n] << 8)))->pvar;
                    s16 *lst = moby_group_table[q->moby_group_index];
                    for (;;) {
                        s32 k = q->moby_group_index;
                        struct Moby *le;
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
                        le = (struct Moby *)((u8 *)mp_moby_instances + ((*lst & 0x7FFF) << 8));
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
        } else if (turret->oclass == 0x1BBD) {
            TurretGuber *tt;
            tt = moby_get_guber(vars->moby);
            if (tt == 0) {
                break;
            }
            if ((tt->unk_03 & 0xF) != 3) {
                break;
            }
            o = tt->unk_2D8;
            if (o == 0) {
                o = tt->unk_2DC;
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
            if (turret->cur_seq != 3) {
                moby_anim_blend(turret, 3, 0, 5);
            }
            turret->anim_speed = 1.0f;
        }
        if (turret->anim_flags & 2) {
            if (turret->cur_seq != 2) {
                moby_anim_blend(turret, 2, 0, 5);
            }
            turret->anim_speed = 1.0f;
            turret->state = 4;
            vars->unk_218 = rand_range_mp(-0.15f, 0.05f);
        }
        break;
    case 6:
    case 7:
        if ((turret->mode_flags & 1) == 0 || (vars->moby2->mode_flags & 1) == 0) {
            turret->collision = 0;
            turret->mode_flags = (turret->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(turret, 1);
            vars->moby2->mode_flags |= 0x41;
            vars->moby2->mode_flags &= 0xEFFF;
            vars->moby2->collision = 0;
            moby_sounds_stop_mp(vars->moby2, 1);
        }
        break;
    case 8:
        break;
    }
    i = vars->mp_moby_instance_index;
    if (i >= 0) {
        if (turret_link_is_base_light((u8 *)&mp_moby_instances_0055E798[i])) {
            s32 c = team_code_table[0]->tbl[((struct TurretLinkVars *)mp_moby_instances[vars->mp_moby_instance_index].pvar)->unk_1C];
            if (c >= 0) {
                s32 o = c * 3;
                turret->glow_color = 0x80000000 | (team_colour_table_blue_mp.v[o] << 16) | (team_colour_table_green_mp.v[o] << 8) | team_colour_table_mp.v[o];
            } else {
                turret->glow_color = 0x80FFFFFF;
            }
        } else if (turret_link_is_siege_node((u8 *)&mp_moby_instances[vars->mp_moby_instance_index])) {
            turret->glow_color = mp_moby_instances_0055E798[vars->mp_moby_instance_index].glow_color;
        }
        if (vars->moby2 != 0) {
            vars->moby2->glow_color = turret->glow_color;
        }
    }
}
/* localdecomp:end func_L39_0055E798 */

/* localdecomp:start func_L39_0055F3C0 */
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
extern vu0_v4 *coll_hit_moby __attribute__((section(".data")));
extern vu0_v4 coll_hit_point_mp;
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
    extern s32 turret_is_class_107e(void *);
    extern void node_turret_missile_spawn(NodeTurretMoby *, void *, void *, s32, s32, f32, void *, f32, s32, f32);
    extern void bolt_spawn_mp(NodeTurretMoby *, void *, void *, s32, s32, f32, f32, f32);
    NodeTurretUpdateView *vars = (NodeTurretUpdateView *)turret->pvar;
    TurretGuber *hero_target;
    s32 lim;
    vu0_v4 joint[4];
    vu0_v4 far_point;
    vu0_v4 near_point;
    vu0_v4 direction;
    vu0_v4 t70;
    vu0_v4 *hit_target;
    TurretGuber *e;
    s32 n;
    s32 c7;
    s32 c8;

    if (timer_tick(&vars->timer) == 0) {
        return;
    }
    if (vars->moby == 0) {
        return;
    }
    moby_set_state(turret, 5, -1);
    moby_joint_matrix(turret, 1, joint);
    vec_set_length(&near_point, &joint[1], -2.0f);
    vec_add_ab(&near_point, &near_point, &joint[3]);
    vec_set_length(&far_point, &joint[1], -120.0f);
    vec_add_ab(&far_point, &far_point, &joint[3]);
    turret->collision = 0;
    if (ball_damage(&joint[3], 1, 0, 0, 1.5f) != 0 && (hit_target = coll_hit_moby) != 0 && hit_target == vars->moby) {
        qzero(&t70);
        t70.x = hit_target->x * 0.0009765625f;
        t70.y = hit_target->y * 0.0009765625f;
        t70.z = hit_target->z * 0.0009765625f;
        vec_sub_ab(&direction, &t70, &joint[3]);
    } else if (coll_line(&near_point, &far_point, 0, 0, 0) != 0) {
        vec_sub_ba(&direction, &coll_hit_point_mp, &joint[3]);
        hero_target = 0;
        e = moby_get_guber(vars->moby);
        if (e != 0) {
            if ((e->unk_03 & 0xF) == 0) {
                hero_target = e;
            }
        }
        if (hero_target != 0) {
            u8 *c = hero_target->unk_19E4;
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
                f32 fd = vec_distance(&near_point, &hero_target->unk_A0);
                vec_scale(&t70, hero_target->unk_20, fd / (vars->unk_23C * 0.020000001f) * 0.060000002f);
                vec_add_ba(&t70, &coll_hit_point_mp, &t70);
                vec_sub_ab(&direction, &t70, &joint[3]);
            }
        }
    } else {
        vec_sub_ab(&direction, &far_point, &joint[3]);
    }
    vec_set_length(&direction, &direction, vars->unk_23C * 0.020000001f);
    turret->collision = turret->pclass->collision;
    if (vars->unk_230 != 0) {
        lim = vars->unk_248;
        if (turret_is_class_107e(vars->moby) != 0) {
            n = (s32)(vars->unk_25C / vars->unk_23C * 50.0f) + 17;
        } else {
            n = (s32)(vars->unk_250 / vars->unk_23C * 50.0f) + 8;
        }
        node_turret_missile_spawn(turret, &joint[3], &direction, vars->damage, 0x80FFFFFF, 3.0f, vars->moby,
                          (f32)vars->unk_244 * 0.017453292f * 0.020000001f, lim < n ? n : lim, vars->blast_radius);
    } else {
        c7 = node_turret_ember_colour_neutral;
        c8 = node_turret_impact_colour_neutral;
        if (vars->unk_22C == 0) {
            c7 = node_turret_ember_colour_team0;
            c8 = node_turret_impact_colour_team0;
        } else if (vars->unk_22C == 1) {
            c7 = node_turret_ember_colour_team1;
            c8 = node_turret_impact_colour_team1;
        }
        {
            f32 s = (f32)vars->damage;
            t70 = joint[3];
            bolt_spawn_mp(turret, &t70, &direction, c7, c8, s, 1.0f, 25.0f);
        }
    }
    vars->timer = (vars->unk_238 * 5 + 2) / 6;
}
/* localdecomp:end func_L39_0055F3C0 */

/* localdecomp:start func_L39_0055F808 */
typedef struct O_0055F808 {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ u8 unk_80[0x68];
    /* 0xE8 */ f32 angle;
    /* 0xEC */ u8 unk_EC[0x14];
    /* 0x100 */ u8 unk_100[0x60];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x1C];
    /* 0x180 */ u8 unk_180[0x60];
    /* 0x1E0 */ f32 unk_1E0;
    /* 0x1E4 */ u8 pad1E4[0x210 - 0x1E4];
    /* 0x210 */ f32 angle2;
    /* 0x214 */ f32 unk_214;
} O_0055F808;
typedef struct A_0055F808 {
    u8 pad0[0xF8];
    f32 angle;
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
    vars->angle = angle_sub(vars->angle2, turret->angle);
    joint_layer_drive(turret, vars->unk_80, 0, node_turret_yaw_joint_gain * 1.44f, node_turret_yaw_joint_damping * 1.44f);
    vars->unk_160 = vars->unk_214;
    joint_layer_drive(turret, vars->unk_100, 2, node_turret_pitch_joint_gain * 1.44f, node_turret_pitch_joint_damping * 1.44f);
    vars->unk_1E0 = vars->unk_214 * 0.35f;
    joint_layer_drive(turret, vars->unk_180, 3, node_turret_pitch_joint_gain * 1.44f, node_turret_pitch_joint_damping * 1.44f);
}
/* localdecomp:end func_L39_0055F808 */
