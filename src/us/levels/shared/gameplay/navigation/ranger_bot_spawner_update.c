#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_network.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L41_00414160 */


extern void net_class_register(s32, void *, void *, void *);
extern void squad_bot_update_us(void);
extern void ranger_bot_net_think_us(void);
extern void squad_bot_net_create(void);
extern void autoaim_table_add(struct Moby *, s32);
extern s32 ball_damage_us(void *, s32, f32, s32, void *);
extern void timer_tick_us(s32 *);
extern void unit_ref_refresh(s32 *, s32 *);
extern s32 squad_slots_all_empty(RangerBotSpawnerVars *);
extern s32 unit_matches_team_slot(struct Moby *);
extern void ranger_bot_squad_send_create_us(vu0_v4 *, s32, s32, s32 *, s32, s32, s32);
extern s16 *moby_groups_l41_us[];
extern s32 moby_group_total_l41_us;
extern struct Moby *moby_array_base_l41_us;
extern s32 D_L41_0025BC58 __attribute__((section(".data")));
extern struct MpNetworkState mp_network_state_us;

/*
 * Update of the squad spawner moby (class 0x109D squads): the first frame registers the unit class
 * callbacks (net_class_register, with ranger_bot_net_think) for each of the 5 slots, puts the
 * spawn mobys of its group into the autoaim table and sets the respawn delay (+0x84, default 30
 * s). On the host it runs the slot timers, and when a squad is dead, the delay is over and no
 * player is within 3 of the spawner it sends a new squad (ranger_bot_squad_send_create); the delay
 * restarts at the seconds x 60 frames.
 * @param moby the spawner.
 */
void ranger_bot_spawner_update_us(struct Moby *a) {
    RangerBotSpawnerVars *p;
    s32 i;
    s16 *s;
    struct Moby *m;
    vu0_v4 tmp;

    a->update_dist = 0xFF;
    p = *(RangerBotSpawnerVars **)&a->pvar;
    if (a->state == 0) {
        for (i = 0; i < 5; i++) {
            p->out_uids[i] = 0;
            p->unk_A4[i] = 0;
            net_class_register(0x109D, squad_bot_update_us, ranger_bot_net_think_us, squad_bot_net_create);
        }
        s = moby_groups_l41_us[p->moby_group];
        while ((p->moby_group & 0xFF) != 0xFF && p->moby_group <= moby_group_total_l41_us && s != 0
               && (s[-1] >= 0 || s == moby_groups_l41_us[p->moby_group])) {
            m = &moby_array_base_l41_us[*s & 0x7FFF];
            if (m == 0) break;
            autoaim_table_add(m, -1);
            s++;
        }
        if (p->unk_84 <= 0) {
            p->unk_84 = 30;
        }
        if (ball_damage_us(&a->position, 1, 3.0f, 0, 0)) {
            p->unk_98 = D_L41_0025BC58;
        }
        a->state = 1;
    }
    if (mp_network_state_us.host != 0) {
        for (i = 0; i < 5; i++) {
            unit_ref_refresh(&p->unk_A4[i], &p->out_uids[i]);
        }
        if (squad_slots_all_empty(p)) {
            timer_tick_us(&p->timer);
        }
        if (p->timer > 0) return;
        if (!unit_matches_team_slot(a)) return;
        if (ball_damage_us(&a->position, 1, 3.0f, p->unk_98, 0)) return;
        tmp = a->position;
        ranger_bot_squad_send_create_us(&tmp, p->moby_group, -1, p->out_uids, -1, p->unk_A0, -1);
    }
    p->timer = (s32)((f32)p->unk_84 * 60.0f);
}
/* localdecomp:end func_L41_00414160 */
