#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/node_turret_event.h"

/* declared by functions of L39_0055D7F8.c, which this file was cut from */
extern u16 *moby_group_table[];
struct NodeLinkMoby;
extern struct NodeLinkMoby *mp_moby_instances;
extern s32 moby_group_last_index;
extern void moby_set_state(void *, s32, s32);
typedef struct NodeTeamTable {
    u8 pad[0x88];
    s32 w88[8];
    s32 wA8[8];
} NodeTeamTable;
typedef struct NodeLinkVars {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0xC];
    s32 f2C;
} NodeLinkVars;
typedef struct NodeLinkMoby {
    u8 pad[0x68];
    NodeLinkVars *f68;
    u8 pad2[0x100 - 0x6C];
} NodeLinkMoby;
extern NodeLinkMoby *mp_moby_instances;
extern NodeTeamTable *team_code_table[];

/* localdecomp:start func_L39_0055DCE0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0055DCE0;

typedef struct NodeTurretTargetState {
    u32 w0;
    s32 w4;
    s32 w8;
} NodeTurretTargetState;

typedef struct NodeTurretEventVars {
    u8 pad0[0x30];
    s32 w30;
    u8 pad34[0x200 - 0x34];
    NodeTurretTargetState r;
    u8 pad20C[0x21C - 0x20C];
    s32 w21C;
    s32 w220;
    u8 pad224[0x228 - 0x224];
    s32 w228;
    s32 w22C;
    s32 w230;
} NodeTurretEventVars;

typedef struct NodeTurretMoby {
    u8 pad0[0x10];
    V4_0055DCE0 pos;
    u8 b20;
    u8 b21;
    u8 pad22[0x30 - 0x22];
    u8 b30;
    u8 pad31[0x68 - 0x31];
    NodeTurretEventVars *p68;
    u8 pad6C[0xAC - 0x6C];
    s32 wAC;
} NodeTurretMoby;

typedef struct NodeTurretTargetObject NodeTurretTargetObject;
typedef struct {
    u8 pad0[0x10];
    s32 (*fn)(NodeTurretTargetObject *);
} NodeTurretTargetObjectVtable;
struct NodeTurretTargetObject {
    u8 pad0[0x14];
    NodeTurretTargetObjectVtable *vt;
};

typedef struct {
    u8 pad0[0x2D0];
    s32 w2D0;
} NodeTurretTargetHero;

typedef struct {
    u8 pad0[0x18F];
    s8 b18F;
} G_0055DCE0;

typedef struct {
    u8 pad0[0x40];
    s32 w40[2];
} NodeTurretTeamLinks;

typedef struct {
    u8 pad0[0x2548];
    s32 w2548;
} NodeTurretTeamHero;

__asm__(".extern D_L39_0024BF5C, 16");
__asm__(".extern D_L39_00241640, 16");
extern G_0055DCE0 *mp_match_settings_ptr;
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00242930, 16");
extern s32 zero_vector;
extern void guber_event_read(void *, void *, s32);
extern NodeTurretTargetHero *vehicle_find(u32);
extern NodeTurretTargetObject *guber_find(u32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32,
                              s32, s32, f32, f32, s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_set_offset_mp(s32, void *);
extern NodeTurretTeamHero *hero_local_get(s32);
extern void help_show_mp(void *, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void node_turret_group_restore(s32);
typedef int u128_0055DCE0 __attribute__((mode(TI)));

/* Handles the turret's guber events. Type 0 sets a newer target and switches state; type 1
   destroys the turret (explosion, sound, state 7) and, when it was the only destroyed one of its
   group, may show a help message to the linked team; type 3 restores a turret group. */
void node_turret_event(NodeTurretMoby *turret, u32 *event) {
    NodeTurretEventVars *vars = turret->p68;
    NodeTurretTargetState *target = &vars->r;
    u32 type = event[0] & 0xF;

    switch (type) {
    case 0: {
        s32 t;
        if (target->w4 != 0) {
            break;
        }
        t = event[1] + (event[0] >> 13);
        if (vars->w21C < t) {
            vars->w21C = t;
            guber_event_read(event, target, 4);
            if (vars->r.w0 != 0xFFFFFFFF) {
                if (((vars->r.w0 >> 24) & 0xF) == 3) {
                    vars->w220 = vehicle_find(vars->r.w0)->w2D0;
                } else {
                    NodeTurretTargetObject *o = guber_find(vars->r.w0);
                    vars->w220 = (o != 0) ? o->vt->fn(o) : 0;
                }
                if (vars->w220 != 0) {
                    if (turret->b20 == 1) {
                        moby_set_state(turret, 2, -1);
                    } else {
                        moby_set_state(turret, 4, -1);
                    }
                } else {
                    if (vars->w230 != 0) {
                        if (turret->b20 != 3) {
                            moby_set_state(turret, 3, -1);
                        }
                    } else {
                        if (turret->b20 != 1) {
                            moby_set_state(turret, 1, -1);
                        }
                    }
                    vars->w228 = 0;
                }
            } else {
                vars->w220 = 0;
                if (vars->w230 != 0) {
                    if (turret->b20 != 3) {
                        moby_set_state(turret, 3, -1);
                    }
                } else {
                    if (turret->b20 != 1) {
                        moby_set_state(turret, 1, -1);
                    }
                }
                vars->w228 = 0;
            }
        }
        break;
    }
    case 1:
        if (turret->b20 != 7) {
            V4_0055DCE0 sph;
            V4_0055DCE0 *pos;
            u16 *p;
            s32 n;
            s32 found;

            pos = &turret->pos;
            sph = turret->pos;
            sph.w = 3.5f;
            if (sphere_in_view_mp(&sph, 0, turret->b30) != -1) {
                V4_0055DCE0 v;
                s32 h;
                explosion_spawn(pos, 0, 5, 5, 5, 5, 5, 0, 0.75f, 0.0f, 0.0f, 2.0f, 0, 1, 1, 0,
                                  1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                func_L01_00451FE0(turret, 0x1F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f,
                                  -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                if (vars->w230 != 0) {
                    h = moby_play_sound_mp(1, 0, turret);
                } else {
                    h = moby_play_sound_mp(5, 0, turret);
                }
                *(u128_0055DCE0 *)&v = 0;
                v.z = 1.0f;
                sound_set_offset_mp(h, &v);
            }
            moby_set_state(turret, 7, -1);

            n = 0;
            for (p = moby_group_table[turret->b21];
                 turret->b21 != 0xFF && turret->b21 <= moby_group_last_index && p != 0 &&
                 ((s16)p[-1] >= 0 || p == moby_group_table[turret->b21]);
                 p++) {
                NodeTurretMoby *o = (NodeTurretMoby *)&mp_moby_instances[*p & 0x7FFF];
                if (o == 0) {
                    break;
                }
                if (o->b20 == 7) {
                    n++;
                }
            }
            if (n != 1) {
                goto done;
            }
            found = 0;
            if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->b18F == 0) {
                found = 1;
            }
            if (found) {
                goto done;
            }
            if (vars->w22C >= 0) {
                if (vars->w22C < 2) {
                    u16 *p2;
                    NodeTurretMoby *e = (NodeTurretMoby *)((NodeLinkMoby *)((u8 *)mp_moby_instances + (((NodeTurretTeamLinks *)team_code_table[0])->w40[vars->w22C] << 8)))->f68;
                    for (p2 = moby_group_table[e->wAC];
                         (e->wAC & 0xFF) != 0xFF && e->wAC <= moby_group_last_index && p2 != 0 &&
                         ((s16)p2[-1] >= 0 || p2 == moby_group_table[e->wAC]);
                         p2++) {
                        NodeTurretMoby *o = (NodeTurretMoby *)&mp_moby_instances[*p2 & 0x7FFF];
                        if (o == 0) {
                            break;
                        }
                        if (o == turret) {
                            found = 1;
                            break;
                        }
                    }
                }
            }
            if (!found) {
                s32 i;
                for (i = 0; i < *mp_local_player_count; i++) {
                    NodeTurretTeamHero *pl = hero_local_get(i);
                    if (pl->w2548 == vars->w22C) {
                        help_show_mp(pl, 0x25);
                    }
                }
            }
        }
    done:
        target->w4 = 1;
        target->w8 = event[1];
        target->w0 = 0xFFFFFFFF;
        vars->w30 = 0;
        moby_anim_cut(turret, 0, 0);
        vars->w220 = 0;
        break;
    case 2: {
        s32 a;
        guber_event_read(event, &a, 4);
        break;
    }
    case 3: {
        s32 a, b;
        guber_event_read(event, &a, 4);
        guber_event_read(event, &b, 4);
        ((void (*)(s32, s32))node_turret_group_restore)(a, b);
        break;
    }
    }
}
/* localdecomp:end func_L39_0055DCE0 */

/* localdecomp:start func_L39_0055E2E0 */
typedef int s128_0055E2E0 __attribute__((mode(TI)));
typedef struct NodeTurretVec4 {
    f32 x, y, z, w;
} NodeTurretVec4 __attribute__((aligned(16)));

typedef struct NodeTurretDamageSourceVtable {
    u8 pad0[0x10];
    void *(*f10)(void *);
    u8 pad14[0x1C - 0x14];
    s32 (*f1C)(void *, s32);
} NodeTurretDamageSourceVtable;

typedef struct NodeTurretDamageSource {
    u8 pad0[0x14];
    NodeTurretDamageSourceVtable *vt;
} NodeTurretDamageSource;

typedef struct NodeTurretHit {
    u8 pad0[0x20];
    void *w20;
} NodeTurretHit;

typedef struct NodeTurretThinkTarget {
    u32 w0;
    s32 w4;
} NodeTurretThinkTarget;

typedef struct NodeTurretVars {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x70 - 0x34];
    u8 b70[7];
    u8 b77;
    u8 pad78[0x200 - 0x78];
    NodeTurretThinkTarget r;
    u8 pad208[0x224 - 0x208];
    s32 w224;
    u8 pad228[0x22C - 0x228];
    s32 w22C;
    s32 w230;
    u8 pad234[0x250 - 0x234];
    f32 f250;
    u8 pad254[0x25C - 0x254];
    f32 f25C;
} NodeTurretVars;

typedef struct NodeTurretThinkMoby {
    u8 pad0[0x10];
    s128_0055E2E0 pos;
    u8 pad20[0x30 - 0x20];
    u8 b30;
    u8 pad31[0x68 - 0x31];
    NodeTurretVars *p68;
    u8 pad6C[0xA8 - 0x6C];
    u8 bA8;
} NodeTurretThinkMoby;

typedef struct NodeTurretTeamBonusTable {
    u8 pad0[0x1F8];
    f32 f1F8[1];
} NodeTurretTeamBonusTable;

extern NodeTurretTeamBonusTable mp_score_table;
__asm__(".extern D_L39_0024112C, 16");
extern s32 frame_count_mp;
extern s32 rand_below_mp(s32);
extern s32 node_turret_recheck_target(void *);
extern void moby_colour_pulse_update(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 moby_has_guber_event0(s32);
extern void node_turret_send_target(s32, s32);
extern s32 moby_has_guber_event1(s32);
extern void node_turret_send_destroyed(s32);
extern u32 node_turret_choose_target(u8 *, s32);
extern s32 moby_owner_guber(void *);

/* The turret's think, run when the second argument is 0: now and then re-checks or picks a
   target and queues the change, then applies pending damage (reduced by a team bonus) and, at
   zero health, explodes and sends the destroyed event. */
s32 node_turret_think(NodeTurretThinkMoby *turret, s32 skip) {
    NodeTurretVars *vars = turret->p68;
    NodeTurretThinkTarget *target = &vars->r;
    s32 now;
    s32 next;
    NodeTurretHit *hit;
    f32 damage;
    f32 reduction;

    if (skip == 0) {
    if (target->w4 != 0) {
        return 0;
    }
    now = frame_count_mp;
    if (vars->w224 < now && (now & 7) == (((s32)turret >> 8) & 7)) {
        next = rand_below_mp(0xF) + 0x1E;
        vars->w224 = frame_count_mp + next;
        if (moby_has_guber_event0((s32)turret) == 0) {
            if (vars->r.w0 != 0xFFFFFFFF) {
                next = node_turret_recheck_target(turret);
                if (next != vars->r.w0) {
                    node_turret_send_target((s32)turret, next);
                }
            } else {
                next = node_turret_choose_target((u8 *)turret, 0);
                if (next != vars->r.w0) {
                    node_turret_send_target((s32)turret, next);
                }
            }
        }
    }
    moby_colour_pulse_update(turret, vars->b70);
    hit = (NodeTurretHit *)damage_queue_get(turret, 0x10000, 0);
    damage = moby_hit_damage(turret, hit);
    if (hit != 0) {
    if (vars->w22C >= 0) {
        reduction = mp_score_table.f1F8[vars->w22C] * 0.7f;
    } else {
        reduction = 0.0f;
    }
    damage = damage - damage * reduction;
    if (hit->w20 != 0) {
        if (vars->f30 != 0.0f) {
            NodeTurretDamageSource *h = (NodeTurretDamageSource *)moby_owner_guber(hit->w20);
            if (h != 0 && h->vt->f1C(h, vars->w22C) == 0) {
                s32 ok = 1;
                u8 *x = h->vt->f10(h);
                if (vars->w230 != 0 && x != 0) {
                    f32 d = (vars->f25C < vars->f250) ? vars->f250 : vars->f25C;
                    d = d * d;
                    if (d < vec_distance_squared(x + 0x10, (u8 *)turret + 0x10)) {
                        ok = 0;
                    }
                }
                if (ok != 0) {
                    f32 f = vars->f30 - damage;
                    f32 g = (0.0f < f) ? f : 0.0f;
                    vars->f30 = g;
                    vars->b77 = 0xC8;
                    moby_hit_flash_start_front(turret, vars->b70);
                }
            }
        }
        if (hit->w20 != 0 && vars->f30 == 0.0f) {
            NodeTurretVec4 v;
            s128_0055E2E0 *pos = &turret->pos;
            v = *(NodeTurretVec4 *)pos;
            v.w = 3.5f;
            if (sphere_in_view_mp(&v, 0, turret->b30) != -1) {
                NodeTurretVec4 w;
                s32 e;
                explosion_spawn((u8 *)pos, 0, 5, 5, 5, 5, 5, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                func_L01_00451FE0(turret, 0x1F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                if (vars->w230 != 0) {
                    e = moby_play_sound_mp(1, 0, turret);
                } else {
                    e = moby_play_sound_mp(5, 0, turret);
                }
                *(s128_0055E2E0 *)&w = 0;
                w.z = 1.0f;
                sound_set_offset_mp(e, &w);
            }
            moby_set_state(turret, 7, -1);
            if (moby_has_guber_event1((s32)turret) == 0) {
                node_turret_send_destroyed((s32)turret);
            }
        }
    }
    turret->bA8 = 0xFF;
    }
    }
    return 0;
}
/* localdecomp:end func_L39_0055E2E0 */
