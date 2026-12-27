#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/node_turret_event.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/mp_match.h"
#include "structs/mp_hero.h"

/* declared by functions of L39_0055D7F8.c, which this file was cut from */
extern u16 *moby_group_table[];
extern struct Moby *mp_moby_instances;
extern s32 moby_group_last_index;
extern void moby_set_state(void *, s32, s32);
extern struct TeamCodeTable *team_code_table[];

/* localdecomp:start func_L39_0055DCE0 */

typedef struct NodeTurretTargetState {
    u32 uid;
    s32 unk_04;
    s32 unk_08;
} NodeTurretTargetState;

typedef struct NodeTurretEventVars {
    u8 pad0[0x30];
    s32 unk_30;
    u8 pad34[0x200 - 0x34];
    NodeTurretTargetState r;
    u8 pad20C[0x21C - 0x20C];
    s32 unk_21C;
    s32 unk_220;
    u8 pad224[0x228 - 0x224];
    s32 unk_228;
    s32 unk_22C;
    s32 unk_230;
} NodeTurretEventVars;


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
    s32 unk_2D0;
} NodeTurretTargetHero;


typedef struct {
    u8 pad0[0x40];
    s32 unk_40[2];
} NodeTurretTeamLinks;


__asm__(".extern D_L39_0024BF5C, 16");
__asm__(".extern D_L39_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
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
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32,
                              s32, s32, f32, f32, s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_set_offset_mp(s32, void *);
extern struct MpHero *hero_local_get(s32);
extern void help_show_mp(void *, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void node_turret_group_restore(s32);

/* Handles the turret's guber events. Type 0 sets a newer target and switches state; type 1
   destroys the turret (explosion, sound, state 7) and, when it was the only destroyed one of its
   group, may show a help message to the linked team; type 3 restores a turret group. */
void node_turret_event(struct Moby *turret, u32 *event) {
    NodeTurretEventVars *vars = *(struct NodeTurretEventVars **)&turret->pvar;
    NodeTurretTargetState *target = &vars->r;
    u32 type = event[0] & 0xF;

    switch (type) {
    case 0: {
        s32 t;
        if (target->unk_04 != 0) {
            break;
        }
        t = event[1] + (event[0] >> 13);
        if (vars->unk_21C < t) {
            vars->unk_21C = t;
            guber_event_read(event, target, 4);
            if (vars->r.uid != 0xFFFFFFFF) {
                if (((vars->r.uid >> 24) & 0xF) == 3) {
                    vars->unk_220 = vehicle_find(vars->r.uid)->unk_2D0;
                } else {
                    NodeTurretTargetObject *o = guber_find(vars->r.uid);
                    vars->unk_220 = (o != 0) ? o->vt->fn(o) : 0;
                }
                if (vars->unk_220 != 0) {
                    if (turret->state == 1) {
                        moby_set_state(turret, 2, -1);
                    } else {
                        moby_set_state(turret, 4, -1);
                    }
                } else {
                    if (vars->unk_230 != 0) {
                        if (turret->state != 3) {
                            moby_set_state(turret, 3, -1);
                        }
                    } else {
                        if (turret->state != 1) {
                            moby_set_state(turret, 1, -1);
                        }
                    }
                    vars->unk_228 = 0;
                }
            } else {
                vars->unk_220 = 0;
                if (vars->unk_230 != 0) {
                    if (turret->state != 3) {
                        moby_set_state(turret, 3, -1);
                    }
                } else {
                    if (turret->state != 1) {
                        moby_set_state(turret, 1, -1);
                    }
                }
                vars->unk_228 = 0;
            }
        }
        break;
    }
    case 1:
        if (turret->state != 7) {
            vu0_v4 sph;
            vu0_v4 *pos;
            u16 *p;
            s32 n;
            s32 found;

            pos = &turret->position;
            sph = turret->position;
            sph.w = 3.5f;
            if (sphere_in_view_mp(&sph, 0, turret->update_dist) != -1) {
                vu0_v4 v;
                s32 h;
                explosion_spawn(pos, 0, 5, 5, 5, 5, 5, 0, 0.75f, 0.0f, 0.0f, 2.0f, 0, 1, 1, 0,
                                  1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                crate_debris_spawn(turret, 0x1F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f,
                                  -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                if (vars->unk_230 != 0) {
                    h = moby_play_sound_mp(1, 0, turret);
                } else {
                    h = moby_play_sound_mp(5, 0, turret);
                }
                *(vu0_q *)&v = 0;
                v.z = 1.0f;
                sound_set_offset_mp(h, &v);
            }
            moby_set_state(turret, 7, -1);

            n = 0;
            for (p = moby_group_table[turret->group];
                 turret->group != 0xFF && turret->group <= moby_group_last_index && p != 0 &&
                 ((s16)p[-1] >= 0 || p == moby_group_table[turret->group]);
                 p++) {
                struct Moby *o = (struct Moby *)&mp_moby_instances[*p & 0x7FFF];
                if (o == 0) {
                    break;
                }
                if (o->state == 7) {
                    n++;
                }
            }
            if (n != 1) {
                goto done;
            }
            found = 0;
            if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->options.nodes == 0) {
                found = 1;
            }
            if (found) {
                goto done;
            }
            if (vars->unk_22C >= 0) {
                if (vars->unk_22C < 2) {
                    u16 *p2;
                    struct MpNodeHandleEventVars *e = ((struct Moby *)((u8 *)mp_moby_instances + (((NodeTurretTeamLinks *)team_code_table[0])->unk_40[vars->unk_22C] << 8)))->pvar;
                    for (p2 = moby_group_table[e->turret_group];
                         (e->turret_group & 0xFF) != 0xFF && e->turret_group <= moby_group_last_index && p2 != 0 &&
                         ((s16)p2[-1] >= 0 || p2 == moby_group_table[e->turret_group]);
                         p2++) {
                        struct Moby *o = (struct Moby *)&mp_moby_instances[*p2 & 0x7FFF];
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
                    struct MpHero *pl = hero_local_get(i);
                    if (pl->team == vars->unk_22C) {
                        help_show_mp(pl, 0x25);
                    }
                }
            }
        }
    done:
        target->unk_04 = 1;
        target->unk_08 = event[1];
        target->uid = 0xFFFFFFFF;
        vars->unk_30 = 0;
        moby_anim_cut(turret, 0, 0);
        vars->unk_220 = 0;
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

typedef struct NodeTurretDamageSourceVtable {
    u8 pad0[0x10];
    void *(*unk_10)(void *);
    u8 pad14[0x1C - 0x14];
    s32 (*unk_1C)(void *, s32);
} NodeTurretDamageSourceVtable;

typedef struct NodeTurretDamageSource {
    u8 pad0[0x14];
    NodeTurretDamageSourceVtable *vt;
} NodeTurretDamageSource;


typedef struct NodeTurretThinkTarget {
    u32 unk_00;
    s32 unk_04;
} NodeTurretThinkTarget;

typedef struct NodeTurretVars {
    u8 pad0[0x30];
    f32 unk_30;
    u8 pad34[0x70 - 0x34];
    u8 pulse[7];
    u8 unk_77;
    u8 pad78[0x200 - 0x78];
    NodeTurretThinkTarget r;
    u8 pad208[0x224 - 0x208];
    s32 unk_224;
    u8 pad228[0x22C - 0x228];
    s32 unk_22C;
    s32 unk_230;
    u8 pad234[0x250 - 0x234];
    f32 unk_250;
    u8 pad254[0x25C - 0x254];
    f32 unk_25C;
} NodeTurretVars;


typedef struct NodeTurretTeamBonusTable {
    u8 pad0[0x1F8];
    f32 unk_1F8[1];
} NodeTurretTeamBonusTable;

extern NodeTurretTeamBonusTable mp_score_table;
__asm__(".extern D_L39_0024112C, 16");
extern s32 frame_count_mp;
extern s32 rand_below_mp(s32);
extern s32 node_turret_recheck_target(void *);
extern void moby_colour_pulse_update(void *, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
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
s32 node_turret_think(struct Moby *turret, s32 skip) {
    NodeTurretVars *vars = turret->pvar;
    NodeTurretThinkTarget *target = &vars->r;
    s32 now;
    s32 next;
    struct MobyHit *hit;
    f32 damage;
    f32 reduction;

    if (skip == 0) {
    if (target->unk_04 != 0) {
        return 0;
    }
    now = frame_count_mp;
    if (vars->unk_224 < now && (now & 7) == (((s32)turret >> 8) & 7)) {
        next = rand_below_mp(0xF) + 0x1E;
        vars->unk_224 = frame_count_mp + next;
        if (moby_has_guber_event0((s32)turret) == 0) {
            if (vars->r.unk_00 != 0xFFFFFFFF) {
                next = node_turret_recheck_target(turret);
                if (next != vars->r.unk_00) {
                    node_turret_send_target((s32)turret, next);
                }
            } else {
                next = node_turret_choose_target((u8 *)turret, 0);
                if (next != vars->r.unk_00) {
                    node_turret_send_target((s32)turret, next);
                }
            }
        }
    }
    moby_colour_pulse_update(turret, vars->pulse);
    hit = damage_queue_get(turret, 0x10000, 0);
    damage = moby_hit_damage(turret, hit);
    if (hit != 0) {
    if (vars->unk_22C >= 0) {
        reduction = mp_score_table.unk_1F8[vars->unk_22C] * 0.7f;
    } else {
        reduction = 0.0f;
    }
    damage = damage - damage * reduction;
    if (hit->attacker != 0) {
        if (vars->unk_30 != 0.0f) {
            NodeTurretDamageSource *h = (NodeTurretDamageSource *)moby_owner_guber(hit->attacker);
            if (h != 0 && h->vt->unk_1C(h, vars->unk_22C) == 0) {
                s32 ok = 1;
                u8 *x = h->vt->unk_10(h);
                if (vars->unk_230 != 0 && x != 0) {
                    f32 d = (vars->unk_25C < vars->unk_250) ? vars->unk_250 : vars->unk_25C;
                    d = d * d;
                    if (d < vec_distance_squared(x + 0x10, &turret->position)) {
                        ok = 0;
                    }
                }
                if (ok != 0) {
                    f32 f = vars->unk_30 - damage;
                    f32 g = (0.0f < f) ? f : 0.0f;
                    vars->unk_30 = g;
                    vars->unk_77 = 0xC8;
                    moby_hit_flash_start_front(turret, vars->pulse);
                }
            }
        }
        if (hit->attacker != 0 && vars->unk_30 == 0.0f) {
            vu0_v4 v;
            vu0_q *pos = &turret->position;
            v = *(vu0_v4 *)pos;
            v.w = 3.5f;
            if (sphere_in_view_mp(&v, 0, turret->update_dist) != -1) {
                vu0_v4 w;
                s32 e;
                explosion_spawn(pos, 0, 5, 5, 5, 5, 5, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                crate_debris_spawn(turret, 0x1F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                if (vars->unk_230 != 0) {
                    e = moby_play_sound_mp(1, 0, turret);
                } else {
                    e = moby_play_sound_mp(5, 0, turret);
                }
                *(vu0_q *)&w = 0;
                w.z = 1.0f;
                sound_set_offset_mp(e, &w);
            }
            moby_set_state(turret, 7, -1);
            if (moby_has_guber_event1((s32)turret) == 0) {
                node_turret_send_destroyed((s32)turret);
            }
        }
    }
    turret->hit = 0xFF;
    }
    }
    return 0;
}
/* localdecomp:end func_L39_0055E2E0 */
