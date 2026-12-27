#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/base_core_net_event.h"
#include "pvars/shared_gameplay.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_network_records.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* declared by functions of L40_00430928.c, which this file was cut from */
extern void guber_event_read(u8 *, void *, s32);

/* localdecomp:start func_L40_00431568 */
extern void moby_set_state(void *, s32, s32);
extern struct MpHero *hero_local_get(s32);
extern void message_show(s32, s32, s32);
typedef struct {
    /* 0x00 */ u8 pad[0x58];
    /* 0x58 */ f32 totals[8];
} SiegeMatchState;
extern SiegeMatchState siege_match_state;
extern struct MpNetworkState mp_network_state;
extern s32 *mp_local_player_count;


/*
 * Handles a base structure's guber events (the team base, health at pVar +0x30). Kind 0
 * (destroyed): adds the 8 per-player damage bytes to the totals, sets state 2, health 0 and the
 * destroyed flag. Kind 1 (damage): reads the damage float and the damage bytes, adds them to the
 * totals, takes the damage off the health (not for an older event or a destroyed one), and, at
 * most every 10000 ms, shows message 0x1739 (the base is under attack) to the owning team's local
 * players.
 * @param moby the base moby
 * @param event the event.
 */
void base_core_net_event(struct Moby *moby, BaseCoreNetEventEvent *event) {
    struct BaseCoreNetEventVars *vars = moby->pvar;
    u8 counts[8];
    f32 damage;
    s32 i;

    switch (*(s32 *)event & 0xF) {
    case 0:
        guber_event_read(event, counts, 8);
        {
            s32 k;
            for (k = 0; k < 8; k++) {
                siege_match_state.totals[k] += counts[k];
            }
        }
        if (moby->state != 2) {
            moby_set_state(moby, 2, -1);
        }
        vars->clamped = 0.0f;
        vars->unk_80 = 1;
        break;
    case 1:
        guber_event_read(event, &damage, 4);
        guber_event_read(event, counts, 8);
        {
            s32 k;
            for (k = 0; k < 8; k++) {
                siege_match_state.totals[k] += counts[k];
            }
        }
        if (vars->unk_80 == 0 && vars->unk_84 < event->unk_04) {
            f32 left = vars->clamped - damage;
            f32 clamped = left > 0.0f ? left : 0.0f;
            vars->clamped = clamped;
        }
        {
            s32 now = mp_network_state.time;
            if (now - vars->now > 10000) {
                vars->now = now;
                for (i = 0; i < *mp_local_player_count; i++) {
                    struct MpHero *p = hero_local_get(i);
                    if (p != 0 && p->team == vars->unk_88) {
                        message_show(0x1739, -1, p->local_player);
                    }
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_00431568 */

/* localdecomp:start func_L40_00431768 */
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage(void *, void *);
extern u8 *moby_owner_guber(void *);
extern void moby_play_sound_mp(s32, s32, void *);
extern void fill_words(void *, int, int);
extern void moby_hit_flash_start_front(void *, void *);
extern void damage_event_add(void *, f32, void *);
extern f32 damage_event_take(s32 a0, void *a1);
extern void moby_guber_event_send_block(s32 id, s32 value);
extern s32 base_structure_event0_pending(s32 a0);

typedef u8 (*VFn_00431768)(void *, s32);

/*
 * The base structure's think (skipped when skip is set, or already destroyed): takes the queued
 * hit (mask 0x10000), ignores one from its own team (guber slot 7 at the attacker), adds the
 * attacking player's damage to the per-player bytes, and at zero health sets state 2 and sends the
 * destroyed event (`moby_guber_event_send_block`), else the damage event (damage_event_add).
 * Clears the hit.
 * @param moby the base moby
 * @param skip non-zero to do nothing
 * @return 0.
 */
s32 base_core_think(struct Moby *moby, s32 skip) {
    struct BaseCoreThinkVars *vars = moby->pvar;
    struct MobyHit *hit;
    struct BaseCoreThinkAttackerGuber *attacker_guber;
    struct BaseCoreThinkAttackerGuber *attacker_player;
    f32 amount;
    f32 extra;
    s32 ok;
    u8 buf[8];

    if (skip != 0) {
        return 0;
    }
    if (vars->unk_80 == 0) {
    hit = damage_queue_get(moby, 0x10000, 0);
    amount = moby_hit_damage(moby, hit);
    if (hit != 0 && hit->attacker != 0) {
        attacker_player = 0;
        attacker_guber = moby_owner_guber(hit->attacker);
        ok = 1;
        if (attacker_guber != 0) {
            ok = (u8)(((VFn_00431768 *)(attacker_guber->unk_14))[7](attacker_guber, vars->unk_88) ^ 1);
        }
        if (ok) {
            moby_play_sound_mp(2, 0, moby);
            if (attacker_guber != 0 && !(attacker_guber->unk_03 & 0xF)) {
                attacker_player = attacker_guber;
            }
            fill_words(buf, 0, 8);
            extra = damage_event_take((s32)moby, buf);
            moby_hit_flash_start_front(moby, &vars->pulse);
            if (attacker_player != 0) {
                buf[attacker_player->unk_2544] += (s32)amount;
            }
            amount += extra;
            if (hit->attacker != 0) {
                f32 left = vars->unk_30 - amount;
                f32 clamped = left > 0.0f ? left : 0.0f;
                if (clamped == 0.0f) {
                    moby_set_state(moby, 2, -1);
                    if (!base_structure_event0_pending((s32)moby)) {
                        moby_guber_event_send_block((s32)moby, (s32)buf);
                    }
                } else {
                    damage_event_add(moby, amount, buf);
                }
            }
        }
    }
    moby->hit = 0xFF;
    }
    return 0;
}
/* localdecomp:end func_L40_00431768 */
