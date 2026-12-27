#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/globals_network.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L41_00414A10 */


extern void net_class_register(s32, void *, void *, void *);
extern void squad_bot_update(void);
extern void ranger_bot_net_think(void);
extern void squad_bot_net_create(void);
extern void autoaim_table_add(struct Moby *, s32);
extern s32 ball_damage(void *, s32, f32, s32, void *);
extern void timer_tick(s32 *);
extern void unit_ref_refresh(s32 *, s32 *);
extern s32 squad_slots_all_empty(RangerBotSpawnerVars *);
extern s32 unit_matches_team_slot(struct Moby *);
extern void ranger_bot_squad_send_create(vu0_v4 *, s32, s32, s32 *, s32, s32, s32);
extern s16 *moby_groups[];
extern s32 moby_group_total;
extern struct Moby *moby_array;
extern s32 D_L41_0025BAD8 __attribute__((section(".data")));
extern struct MpNetworkState mp_network_state;

/*
 * Update of the squad spawner moby (class 0x109D squads): the first frame registers the unit class
 * callbacks (net_class_register, with ranger_bot_net_think) for each of the 5 slots, puts the
 * spawn mobys of its group into the autoaim table and sets the respawn delay (+0x84, default 30
 * s). On the host it runs the slot timers, and when a squad is dead, the delay is over and no
 * player is within 3 of the spawner it sends a new squad (ranger_bot_squad_send_create); the delay
 * restarts at the seconds x 50 frames.
 * @param moby the spawner.
 */
void ranger_bot_spawner_update(struct Moby *moby) {
    RangerBotSpawnerVars *vars;
    s32 i;
    s16 *s;
    struct Moby *m;
    vu0_v4 tmp;

    moby->update_dist = 0xFF;
    vars = *(RangerBotSpawnerVars **)&moby->pvar;
    if (moby->state == 0) {
        for (i = 0; i < 5; i++) {
            vars->out_uids[i] = 0;
            vars->unk_A4[i] = 0;
            net_class_register(0x109D, squad_bot_update, ranger_bot_net_think, squad_bot_net_create);
        }
        s = moby_groups[vars->moby_group];
        while ((vars->moby_group & 0xFF) != 0xFF && vars->moby_group <= moby_group_total && s != 0
               && (s[-1] >= 0 || s == moby_groups[vars->moby_group])) {
            m = &moby_array[*s & 0x7FFF];
            if (m == 0) break;
            autoaim_table_add(m, -1);
            s++;
        }
        if (vars->unk_84 <= 0) {
            vars->unk_84 = 30;
        }
        if (ball_damage(&moby->position, 1, 3.0f, 0, 0)) {
            vars->unk_98 = D_L41_0025BAD8;
        }
        moby->state = 1;
    }
    if (mp_network_state.host != 0) {
        for (i = 0; i < 5; i++) {
            unit_ref_refresh(&vars->unk_A4[i], &vars->out_uids[i]);
        }
        if (squad_slots_all_empty(vars)) {
            timer_tick(&vars->timer);
        }
        if (vars->timer > 0) return;
        if (!unit_matches_team_slot(moby)) return;
        if (ball_damage(&moby->position, 1, 3.0f, vars->unk_98, 0)) return;
        tmp = moby->position;
        ranger_bot_squad_send_create(&tmp, vars->moby_group, -1, vars->out_uids, -1, vars->unk_A0, -1);
    }
    vars->timer = (s32)((f32)vars->unk_84 * 50.0f);
}
/* localdecomp:end func_L41_00414A10 */
