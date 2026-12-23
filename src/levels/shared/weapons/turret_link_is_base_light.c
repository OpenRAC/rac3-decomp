#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_link_is_base_light.h"

/* localdecomp:start func_L39_0055D7F8 */
/* Returns 1 when the moby's class is 0x107E. */
s32 func_L39_0055D7F8(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0x107e;
}
/* localdecomp:end func_L39_0055D7F8 */

/* localdecomp:start func_L39_0055D808 */
/* Returns 1 when the moby's class is 0xCBE (Base Light). */
s32 turret_link_is_base_light(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0xCBE;
}
/* localdecomp:end func_L39_0055D808 */

/* localdecomp:start func_L39_0055D818 */
/* Returns 1 when the moby's class is 0x1A47 (Siege node column). */
s32 turret_link_is_siege_node(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0x1A47;
}
/* localdecomp:end func_L39_0055D818 */

/* localdecomp:start func_L39_0055D828 */
typedef struct NodeTurretResetHead {
    u8 pad0[0x34];
    u16 h34;
    u8 pad36[0x98 - 0x36];
    s32 w98;
} NodeTurretResetHead;

typedef struct NodeTurretClass {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x44 - 0x14];
    u16 h44;
} NodeTurretClass;

typedef struct NodeTurretTargetSlot {
    s32 w0;
    s32 w4;
    s32 w8;
} NodeTurretTargetSlot;

typedef struct NodeTurretResetVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x200 - 0x36];
    u32 w200;
    s32 w204;
    s32 w208;
    u8 pad20C[0x220 - 0x20C];
    s32 w220;
    s32 w224;
    u8 pad228[0x24C - 0x228];
    s32 w24C;
    u8 pad250[0x258 - 0x250];
    NodeTurretResetHead *p258;
} NodeTurretResetVars;

typedef struct NodeTurretResetMoby {
    u8 pad0[0x24];
    NodeTurretClass *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    NodeTurretResetVars *p68;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    u8 pad9C[0xA8 - 0x9C];
    u8 bA8;
} NodeTurretResetMoby;

extern s32 net_time[];
__asm__(".extern D_L39_0024112C, 16");
extern s32 frame_count_mp;
__asm__(".extern D_L39_0024BF5C_0055D828, 16");
extern u8 *mp_moby_instances_0055D828;
extern void moby_sounds_stop_mp(void *, s32);
extern s32 turret_link_is_base_light(u8 *);
extern s32 turret_link_is_siege_node(u8 *);

/* Puts a turret back to its fresh state: shows the base, hides the head, stops their sounds,
   clears the target and damage slot, restores health and schedules the next think in 50 frames. */
void node_turret_reset(NodeTurretResetMoby *turret) {
    NodeTurretClass *pclass = turret->p24;
    NodeTurretResetVars *vars = turret->p68;
    s32 next_think;
    NodeTurretTargetSlot *target = (NodeTurretTargetSlot *)((u8 *)vars + 0x200);

    turret->h34 &= 0xFFBE;
    turret->h34 |= pclass->h44 & 0x1000;
    turret->w98 = pclass->w10;
    vars->p258->h34 |= 0x41;
    vars->p258->h34 &= 0xEFFF;
    vars->p258->w98 = 0;
    moby_sounds_stop_mp(vars->p258, 1);
    turret->bA8 = 0xFF;
    target->w4 = 0;
    next_think = frame_count_mp + 0x32;
    target->w8 = net_time[0];
    vars->w200 = 0xFFFFFFFF;
    vars->w224 = next_think;
    vars->w220 = 0;
    vars->f30 = vars->h34;
    if (vars->w24C >= 0) {
        if (turret_link_is_base_light(mp_moby_instances_0055D828 + (vars->w24C << 8)) == 0) {
            turret_link_is_siege_node(mp_moby_instances_0055D828 + (vars->w24C << 8));
        }
    }
}
/* localdecomp:end func_L39_0055D828 */

/* localdecomp:start func_L39_0055D948 */
typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x43 - 0x36];
    u8 f43;
    u8 pad44[0x48 - 0x44];
    f32 f48;
    u8 pad4C[0x68 - 0x4C];
    u8 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
} NodeTurretRestoreMoby;

typedef struct {
    u8 pad0[0x230];
    s32 f230;
    u8 pad234[0x258 - 0x234];
    NodeTurretRestoreMoby *f258;
} NodeTurretRestoreVars;

extern u16 *moby_group_table[];
__asm__(".extern D_L39_0024BF5C, 16");
struct NodeLinkMoby;
extern struct NodeLinkMoby *mp_moby_instances;
extern s32 moby_group_last_index;
__asm__(".extern D_L39_0024BF98_b, 16");
extern s32 moby_group_last_index_b;
extern void moby_sounds_stop_mp(void *, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
struct NodeTurretResetMoby;
extern void node_turret_reset(struct NodeTurretResetMoby *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Restores the turrets of one moby group: hides each and its head, then resets it and returns it
   to its idle state, or leaves it waiting in state 9 while something occupies its spot. */
void node_turret_group_restore(s32 group) {
    u16 *entry;
    u8 group_byte;
    NodeTurretRestoreMoby *turret;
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
        turret = (NodeTurretRestoreMoby *)((u8 *)mp_moby_instances + ((*entry & 0x7FFF) << 8));
        if (turret == 0) {
            return;
        }
        turret->f34 = (turret->f34 | 0x41) & 0xEFFF;
        turret->f98 = 0;
        vars = (NodeTurretRestoreVars *)turret->f68;
        moby_sounds_stop_mp(turret, 1);
        if (vars->f258 != 0) {
            vars->f258->f34 |= 0x41;
            vars->f258->f34 &= 0xEFFF;
            vars->f258->f98 = 0;
            moby_sounds_stop_mp(vars->f258, 1);
        }
        if (ball_damage((u8 *)turret + 0x10, 1, 0, 0, 0.75f) == 0) {
            node_turret_reset((struct NodeTurretResetMoby *)turret);
            if (vars->f230 != 0) {
                moby_set_state(turret, 3, -1);
            } else {
                if (turret->f43 != 0) {
                    moby_anim_blend(turret, 0, 0, 1);
                }
                turret->f48 = 1.0f;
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
typedef struct NodeTurretLinkVars {
    u8 pad[0x24C];
    s32 f24C;
} NodeTurretLinkVars;
__asm__(".extern D_L39_0024BF5C, 16");
extern NodeLinkMoby *mp_moby_instances;
extern NodeTeamTable *team_code_table[];
extern s32 turret_link_is_base_light(u8 *);
extern s32 turret_link_is_siege_node(u8 *);

/* Returns the team of a turret from the moby it is linked to (pvars +0x24C): a Base Light's
   fixed team or a Siege node column's owner, or -1 with no usable link. */
s32 turret_team_from_link(NodeTurretLinkVars *vars)
{
    s32 team = -1;
    if (vars->f24C >= 0) {
        if (turret_link_is_base_light((u8 *)&mp_moby_instances[vars->f24C])) {
            team = team_code_table[0]->w88[mp_moby_instances[vars->f24C].f68->f1C];
        } else if (turret_link_is_siege_node((u8 *)&mp_moby_instances[vars->f24C])) {
            team = team_code_table[0]->wA8[mp_moby_instances[vars->f24C].f68->f2C];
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
extern s32 moby_guber_event_new(s32 a0, s32 a1, s32 a2, s32 a3);
typedef struct {
    u8 pad0[0x55];
    u8 b55;
} NodeTurretGuberEvent;

extern NodeTurretGuberEvent *moby_guber_event_find(s32 a0, s32 a1, s32 a2);
extern void guber_event_remove(NodeTurretGuberEvent *p);

/* Queues a type 1 guber event on the moby (the turret's destroyed event), then handles and drops
   a pending type 2 event when it carries data. */
void node_turret_send_destroyed(s32 turret) {
    NodeTurretGuberEvent *pending;
    ((void (*)(s32 turret, s32 a1, s32 a2, s32 a3))moby_guber_event_new)(turret, 1, 0, 250);
    pending = moby_guber_event_find(turret, 2, 0);
    if (pending != 0 && pending->b55 != 0) {
        guber_event_remove(pending);
    }
}
/* localdecomp:end func_L39_0055DC30 */

/* localdecomp:start func_L39_0055DC90 */
extern NodeTurretGuberEvent *moby_guber_event_find(s32 a0, s32 a1, s32 a2);
/* Returns 1 when a type 0 guber event is queued for the moby. */
s32 moby_has_guber_event0(s32 moby) {
    return ((s32 (*)(s32, s32, s32))moby_guber_event_find)(moby, 0, 0) != 0;
}
/* localdecomp:end func_L39_0055DC90 */

/* localdecomp:start func_L39_0055DCB8 */
extern NodeTurretGuberEvent *moby_guber_event_find(s32 a0, s32 a1, s32 a2);
/* Returns 1 when a type 1 guber event is queued for the moby. */
s32 moby_has_guber_event1(s32 moby) {
    return ((s32 (*)(s32, s32, s32))moby_guber_event_find)(moby, 1, 0) != 0;
}
/* localdecomp:end func_L39_0055DCB8 */
