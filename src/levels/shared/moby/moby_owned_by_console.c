#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_owned_by_console.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L40_0053F7F0 */

extern struct MpNetworkState mp_network_state;
extern s32 mp_client_present(s32);
extern s32 net_client_is_heir(s32);

/*
 * 1 when this console owns the moby (the index modulo the client count is the own client index);
 * for another client's moby, 0 if `mp_client_present` says that client is present, else the answer
 * of `net_client_is_heir`.
 * @return 1 or 0.
 */
s32 moby_owned_by_console(s32 moby_index) {
    s32 client = moby_index % mp_network_state.client_count;

    if (client == mp_network_state.client) {
        return 1;
    }
    if (mp_client_present(client) != 0) {
        return 0;
    }
    return net_client_is_heir(client);
}
/* localdecomp:end func_L40_0053F7F0 */

/* Adapted from the NTSC decomp draft for the PAL timings and multiplayer bindings. */
/* localdecomp:start func_L40_0053F850 */
__asm__(".extern D_L40_0024845C, 4");
__asm__(".extern D_001D5A1C_sda, 4");
extern u8 *moby_array;
extern s32 frame_counter_sda;
extern s32 frame_counter;
__asm__(".extern D_L40_00248600, 32");
extern u8 *unit_damage_stat_mobys;
extern s32 unit_damage_stat_table[][0x9C];
extern void moby_colour_pulse_update(void *, void *);
extern void enemy_record_ground_material(void *, void *);
extern struct UnitTakeHitRecord *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern void *moby_class_interface(void *);
extern f32 moby_hit_damage(void *, void *);
extern s32 enemy_ground_material_is_lethal(void *, void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 moby_start_hit_reaction(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L39_0067FAA8_0053F850(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 *unk_14;
} MobyOwnedByConsoleAttackerGuber;


/*
 * The multiplayer form of a unit's hit handler: applies the queued hit (mask 0x10000; a same-team
 * shooter is ignored through the guber interface), takes the damage off the health block's float,
 * breaks bangles, records the attacker in params +0x70, adds the damage to the per-player stat
 * table (`unit_damage_stat_table`), and picks a hit level (0 none, 1..4 flinch, stagger, big hit,
 * dead; 6 for a strong hit) that picks the reaction state (moby_set_state with params +0x10 /
 * +0x48).
 * @param moby the unit
 * @param params the class hit parameters
 * @param strong non-zero for a strong attack
 * @return the hit level (0 for none).
 */
s32 unit_take_hit_mp(struct Moby *moby, struct UnitTakeHitParams *params, s32 strong) {
    s32 hit_level = 0;
    struct GuberRecord *guber = moby->guber;
    struct UnitTakeHitVars *pvars;
    struct UnitTakeHitHealthBlock *health_block;
    u8 *bangle_block;
    struct UnitTakeHitRecord *hit;
    f32 damage;
    f32 raw_damage;
    f32 stagger_damage;
    s32 stagger_cooldown;
    s32 i;
    f32 knock_dir[4];

    if (!(moby->mode_flags & 0x20)) {
        return 0;
    }
    pvars = moby->pvar;
    health_block = pvars->health_block;
    bangle_block = pvars->bangle_block;
    if (params == 0) {
        return 0;
    }
    if (health_block == 0) {
        return 0;
    }
    moby_colour_pulse_update(moby, params);
    raw_damage = 0.0f;
    enemy_record_ground_material(moby, params);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(health_block->unk_06) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        u8 *attacker = hit->attacker;
        if (attacker != 0 && guber != 0) {
            struct Moby *root_attacker = attacker;
            MobyOwnedByConsoleAttackerGuber *attacker_guber;
            while (root_attacker->parent != 0) {
                root_attacker = root_attacker->parent;
            }
            attacker_guber = (*(u8 *(**)(void *))((u8 *)moby_class_interface(root_attacker) + 4))(root_attacker);
            if (attacker_guber != 0 && (*(s32 (**)(void *, s32))(attacker_guber->unk_14 + 0x1C))(attacker_guber, guber->team_code) != 0) {
                hit = 0;
                moby->hit = 0xFF;
            }
        }
    }
    if (hit != 0) {
        raw_damage = hit->raw_damage;
        if (params->unk_A8 != 0.0f && hit->attacker != 0
            && moby->oclass == ((struct Moby *)hit->attacker)->oclass) {
            hit->raw_damage = raw_damage * params->unk_A8;
        }
        if (strong != 0) {
            hit->raw_damage = hit->raw_damage * params->unk_AC;
        }
    }
    if (health_block->unk_1C == 8) {
        health_block->unk_1C = 10;
    }
    damage = moby_hit_damage(moby, hit);
    moby->hit = 0xFF;
    if (enemy_ground_material_is_lethal(moby, params) != 0 || moby->position.z < params->unk_40) {
        damage = health_block->unk_00;
        hit = 0;
    }
    health_block->unk_00 = health_block->unk_00 - damage;
    if (bangle_block != 0) {
        moby_bangles_break_by_health(moby, bangle_block, health_block);
    }
    if (damage == 0.0f) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if ((&unit_damage_stat_mobys)[i] == moby) {
            unit_damage_stat_table[i][health_block->unk_17] += (s32)(damage * 32.0f);
        }
    }
    params->unk_70 = -1;
    if (hit != 0 && hit->attacker != 0) {
        params->unk_70 = ((u8 *)hit->attacker - moby_array) >> 8;
    }
    stagger_cooldown = 300;
    stagger_damage = (f32)(s16)health_block->unk_04 * params->unk_58;
    if (stagger_damage <= 0.0f) {
        stagger_cooldown = 90;
    }
    if (params->unk_77 == 0 && (stagger_cooldown * 5 + 2) / 6 < abs_asm(frame_counter - params->unk_44) && damage < stagger_damage) {
        damage = stagger_damage;
    }
    if (health_block->unk_00 <= 0.0f) {
        hit_level = 4;
    } else if ((f32)(s16)health_block->unk_04 * params->unk_5C <= damage) {
        hit_level = 3;
    } else if ((f32)(s16)health_block->unk_04 * params->unk_58 <= damage) {
        hit_level = 2;
    } else if (damage != 0.0f && params->unk_77 == 0 && hit != 0 && hit->attacker != 0
               && ((struct Moby *)hit->attacker)->oclass == 0x47) {
        hit_level = 2;
    } else if (raw_damage != 0.0f) {
        hit_level = 1;
    }
    if (strong != 0 && (u32)(hit_level - 1) <= 2) {
        hit_level = 6;
    }
    if (hit_level == 0) {
        return 0;
    }
    if (params->unk_38 & 3) {
        return 0;
    }
    if (moby->behavior == params->substate && hit_level < 4) {
        if (params->unk_75 != 0) {
            return 0;
        }
        if (params->unk_1A < 2) {
            return 0;
        }
    }
    if (hit != 0 && (hit->unk_30 & 1)) {
        *(vu0_q *)knock_dir = *(vu0_q *)&hit->unk_10;
    } else {
        vec_scale(knock_dir, moby->matrix, -1.0f);
        knock_dir[2] = 1.0f;
        knock_dir[3] = 5627.925f;
    }
    if (moby_start_hit_reaction(moby, params, knock_dir, hit_level, -1) != 0) {
        params->unk_44 = frame_counter_sda;
        if (params->substate != 0xFF && params->substate != 0) {
            moby_set_state(moby, params->state, params->substate);
        } else if (params->state != 0xFF && params->state != 0) {
            moby_set_state(moby, params->state, -1);
        }
        params->unk_1A = 0;
    }
    func_L39_0067FAA8_0053F850();
    return hit_level;
}
/* localdecomp:end func_L40_0053F850 */
