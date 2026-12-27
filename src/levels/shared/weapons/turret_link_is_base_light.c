#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_link_is_base_light.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0055D7F8 */
/* Returns 1 when the moby's class is 0x107E. */
s32 turret_is_class_107e(struct Moby *moby) {
    return moby->oclass == 0x107e;
}
/* localdecomp:end func_L39_0055D7F8 */

/* localdecomp:start func_L39_0055D808 */
/* Returns 1 when the moby's class is 0xCBE (Base Light). */
s32 turret_link_is_base_light(struct Moby *moby) {
    return moby->oclass == 0xCBE;
}
/* localdecomp:end func_L39_0055D808 */

/* localdecomp:start func_L39_0055D818 */
/* Returns 1 when the moby's class is 0x1A47 (Siege node column). */
s32 turret_link_is_siege_node(struct Moby *moby) {
    return moby->oclass == 0x1A47;
}
/* localdecomp:end func_L39_0055D818 */

/* localdecomp:start func_L39_0055D828 */


extern s32 net_time[];
__asm__(".extern D_L39_0024112C, 16");
extern s32 frame_count_mp;
__asm__(".extern D_L39_0024BF5C_0055D828, 16");
extern u8 *mp_moby_instances_0055D828;
extern void moby_sounds_stop_mp(void *, s32);
extern s32 turret_link_is_base_light(struct Moby *);
extern s32 turret_link_is_siege_node(struct Moby *);

/* Puts a turret back to its fresh state: shows the base, hides the head, stops their sounds,
   clears the target and damage slot, restores health and schedules the next think in 50 frames. */
void node_turret_reset(struct Moby *turret) {
    NodeTurretClass *pclass = turret->pclass;
    NodeTurretResetVars *vars = turret->pvar;
    s32 next_think;
    NodeTurretTargetSlot *target = (NodeTurretTargetSlot *)&vars->unk_200;

    turret->mode_flags &= 0xFFBE;
    turret->mode_flags |= pclass->unk_44 & 0x1000;
    turret->collision = pclass->collision;
    vars->moby->unk_34 |= 0x41;
    vars->moby->unk_34 &= 0xEFFF;
    vars->moby->unk_98 = 0;
    moby_sounds_stop_mp(vars->moby, 1);
    turret->hit = 0xFF;
    target->unk_04 = 0;
    next_think = frame_count_mp + 0x32;
    target->unk_08 = net_time[0];
    vars->unk_200 = 0xFFFFFFFF;
    vars->next_think = next_think;
    vars->unk_220 = 0;
    vars->damage.health = vars->damage.max_health;
    if (vars->unk_24C >= 0) {
        if (turret_link_is_base_light(mp_moby_instances_0055D828 + (vars->unk_24C << 8)) == 0) {
            turret_link_is_siege_node(mp_moby_instances_0055D828 + (vars->unk_24C << 8));
        }
    }
}
/* localdecomp:end func_L39_0055D828 */

/* localdecomp:start func_L39_0055D948 */

typedef struct {
    u8 pad0[0x230];
    s32 unk_230;
    u8 pad234[0x258 - 0x234];
    struct Moby *moby;
} NodeTurretRestoreVars;

extern u16 *moby_group_table[];
__asm__(".extern D_L39_0024BF5C, 16");
struct Moby;
extern struct Moby *mp_moby_instances;
extern s32 moby_group_last_index;
__asm__(".extern D_L39_0024BF98_b, 16");
extern s32 moby_group_last_index_b;
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void node_turret_reset(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Restores the turrets of one moby group: hides each and its head, then resets it and returns it
   to its idle state, or leaves it waiting in state 9 while something occupies its spot. */
void node_turret_group_restore(s32 group) {
    u16 *entry;
    u8 group_byte;
    struct Moby *turret;
    NodeTurretRestoreVars *vars;

    if (group == 0xFF) {
        return;
    }
    entry = moby_group_table[group];
    group_byte = group;
    if (group_byte == 0xFF) {
        return;
    }
    if (moby_group_last_index_b < group) {
        return;
    }
    if (entry == 0) {
        return;
    }
    do {
        turret = (struct Moby *)((u8 *)mp_moby_instances + ((*entry & 0x7FFF) << 8));
        if (turret == 0) {
            return;
        }
        turret->mode_flags = (turret->mode_flags | 0x41) & 0xEFFF;
        turret->collision = 0;
        vars = turret->pvar;
        moby_sounds_stop_mp(turret, 1);
        if (vars->moby != 0) {
            vars->moby->mode_flags |= 0x41;
            vars->moby->mode_flags &= 0xEFFF;
            vars->moby->collision = 0;
            moby_sounds_stop_mp(vars->moby, 1);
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
        } else {
            moby_set_state(turret, 9, -1);
        }
        entry++;
        if (group_byte == 0xFF) {
            break;
        }
        if (moby_group_last_index < group) {
            break;
        }
        if (entry == 0) {
            break;
        }
    } while ((s16)entry[-1] >= 0 || entry == moby_group_table[group]);
}
/* localdecomp:end func_L39_0055D948 */

/* localdecomp:start func_L39_0055DB18 */
typedef struct NodeTeamTable {
    u8 pad[0x88];
    s32 unk_88[8];
    s32 unk_A8[8];
} NodeTeamTable;
typedef struct NodeLinkVars {
    u8 pad0[0x1C];
    s32 unk_1C;
    u8 pad20[0xC];
    s32 unk_2C;
} NodeLinkVars;
typedef struct NodeTurretLinkVars {
    u8 pad[0x24C];
    s32 mp_moby_instance_index;
} NodeTurretLinkVars;
__asm__(".extern D_L39_0024BF5C, 16");
extern NodeTeamTable *team_code_table[];

/* Returns the team of a turret from the moby it is linked to (pvars +0x24C): a Base Light's
   fixed team or a Siege node column's owner, or -1 with no usable link. */
s32 turret_team_from_link(NodeTurretLinkVars *vars)
{
    s32 team = -1;
    if (vars->mp_moby_instance_index >= 0) {
        if (turret_link_is_base_light(&mp_moby_instances[vars->mp_moby_instance_index])) {
            team = team_code_table[0]->unk_88[((struct NodeLinkVars *)mp_moby_instances[vars->mp_moby_instance_index].pvar)->unk_1C];
        } else if (turret_link_is_siege_node(&mp_moby_instances[vars->mp_moby_instance_index])) {
            team = team_code_table[0]->unk_A8[((struct NodeLinkVars *)mp_moby_instances[vars->mp_moby_instance_index].pvar)->unk_2C];
        }
    }
    return team;
}
/* localdecomp:end func_L39_0055DB18 */

/* localdecomp:start func_L39_0055DBE8 */
extern s32 moby_guber_event_new(s32 a0, s32 a1, s32 a2, s32 a3);
extern void guber_event_write(s32 a0, void *a1, s32 a2);
/* Queues a type 0 guber event on the moby carrying a target UID, 250 ticks ahead. */
void node_turret_send_target(s32 turret, s32 target_uid) {
    s32 payload;
    s32 event = moby_guber_event_new(turret, 0, 0, 250);
    payload = target_uid;
    guber_event_write(event, &payload, 4);
}
/* localdecomp:end func_L39_0055DBE8 */

/* localdecomp:start func_L39_0055DC30 */
typedef struct {
    u8 pad0[0x55];
    u8 unk_55;
} NodeTurretGuberEvent;

extern NodeTurretGuberEvent *moby_guber_event_find(s32 a0, s32 a1, s32 a2);
extern void guber_event_remove(NodeTurretGuberEvent *p);

/* Queues a type 1 guber event on the moby (the turret's destroyed event), then handles and drops
   a pending type 2 event when it carries data. */
void node_turret_send_destroyed(s32 turret) {
    NodeTurretGuberEvent *pending;
    ((void (*)(s32 turret, s32 a1, s32 a2, s32 a3))moby_guber_event_new)(turret, 1, 0, 250);
    pending = moby_guber_event_find(turret, 2, 0);
    if (pending != 0 && pending->unk_55 != 0) {
        guber_event_remove(pending);
    }
}
/* localdecomp:end func_L39_0055DC30 */

/* localdecomp:start func_L39_0055DC90 */
/* Returns 1 when a type 0 guber event is queued for the moby. */
s32 moby_has_guber_event0(s32 moby) {
    return ((s32 (*)(s32, s32, s32))moby_guber_event_find)(moby, 0, 0) != 0;
}
/* localdecomp:end func_L39_0055DC90 */

/* localdecomp:start func_L39_0055DCB8 */
/* Returns 1 when a type 1 guber event is queued for the moby. */
s32 moby_has_guber_event1(s32 moby) {
    return ((s32 (*)(s32, s32, s32))moby_guber_event_find)(moby, 1, 0) != 0;
}
/* localdecomp:end func_L39_0055DCB8 */
