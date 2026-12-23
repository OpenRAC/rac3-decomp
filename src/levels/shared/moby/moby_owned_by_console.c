#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_owned_by_console.h"
#include "vu0.h"

/* localdecomp:start func_L40_0053F7F0 */
typedef struct {
    u8 pad0[0x8];
    s32 w8;
    u8 padC[0x12C - 0xC];
    s32 w12C;
} MpClientSlotsView;

extern MpClientSlotsView mp_network_state;
extern s32 mp_client_present(s32);
extern s32 net_client_is_heir(s32);

/* moby_owned_by_console: 1 when this console owns the moby (the index modulo the client count is the own client index); for another client's moby, 0 if `mp_client_present` says that client is present, else the answer of `net_client_is_heir`.
 * @return 1 or 0 */
s32 moby_owned_by_console(s32 moby_index) {
    s32 client = moby_index % mp_network_state.w12C;

    if (client == mp_network_state.w8) {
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
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern void *moby_class_interface(void *);
extern f32 moby_hit_damage(void *, void *);
extern s32 enemy_ground_material_is_lethal(void *, void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 moby_start_hit_reaction(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L39_0067FAA8_0053F850(void);

/* unit_take_hit_mp: the multiplayer form of a unit's hit handler: applies the queued hit (mask 0x10000; a same-team shooter is ignored through the guber interface), takes the damage off the health block's float, breaks bangles,
 * records the attacker in params +0x70, adds the damage to the per-player stat table (`unit_damage_stat_table`), and picks a hit level (0 none, 1..4 flinch, stagger, big hit, dead; 6 for a strong hit) that picks the reaction state (moby_set_state with params +0x10 / +0x48).
 * @param moby the unit
 * @param params the class hit parameters
 * @param strong non-zero for a strong attack
 * @return the hit level (0 for none) */
s32 unit_take_hit_mp(u8 *moby, u8 *params, s32 strong) {
    s32 hit_level = 0;
    u8 *guber = *(u8 **)(moby + 0x90);
    u8 *pvars;
    u8 *health_block;
    u8 *bangle_block;
    u8 *hit;
    f32 damage;
    f32 raw_damage;
    f32 stagger_damage;
    s32 stagger_cooldown;
    s32 i;
    f32 knock_dir[4];

    if (!(*(u16 *)(moby + 0x34) & 0x20)) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    health_block = *(u8 **)pvars;
    bangle_block = *(u8 **)(pvars + 0x20);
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
    if (timer_tick_short(health_block + 6) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        u8 *attacker = *(u8 **)(hit + 0x20);
        if (attacker != 0 && guber != 0) {
            u8 *root_attacker = attacker;
            u8 *attacker_guber;
            while (*(u8 **)(root_attacker + 0xB8) != 0) {
                root_attacker = *(u8 **)(root_attacker + 0xB8);
            }
            attacker_guber = (*(u8 *(**)(void *))((u8 *)moby_class_interface(root_attacker) + 4))(root_attacker);
            if (attacker_guber != 0 && (*(s32 (**)(void *, s32))(*(u8 **)(attacker_guber + 0x14) + 0x1C))(attacker_guber, *(s32 *)(guber + 0x18)) != 0) {
                hit = 0;
                moby[0xA8] = 0xFF;
            }
        }
    }
    if (hit != 0) {
        raw_damage = *(f32 *)(hit + 0x2C);
        if (*(f32 *)(params + 0xA8) != 0.0f && *(u8 **)(hit + 0x20) != 0
            && *(s16 *)(moby + 0xAA) == *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA)) {
            *(f32 *)(hit + 0x2C) = raw_damage * *(f32 *)(params + 0xA8);
        }
        if (strong != 0) {
            *(f32 *)(hit + 0x2C) = *(f32 *)(hit + 0x2C) * *(f32 *)(params + 0xAC);
        }
    }
    if (*(s16 *)(health_block + 0x1C) == 8) {
        *(s16 *)(health_block + 0x1C) = 10;
    }
    damage = moby_hit_damage(moby, hit);
    moby[0xA8] = 0xFF;
    if (enemy_ground_material_is_lethal(moby, params) != 0 || *(f32 *)(moby + 0x18) < *(f32 *)(params + 0x40)) {
        damage = *(f32 *)health_block;
        hit = 0;
    }
    *(f32 *)health_block = *(f32 *)health_block - damage;
    if (bangle_block != 0) {
        moby_bangles_break_by_health(moby, bangle_block, health_block);
    }
    if (damage == 0.0f) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if ((&unit_damage_stat_mobys)[i] == moby) {
            unit_damage_stat_table[i][health_block[0x17]] += (s32)(damage * 32.0f);
        }
    }
    *(s16 *)(params + 0x70) = -1;
    if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
        *(s16 *)(params + 0x70) = (*(u8 **)(hit + 0x20) - moby_array) >> 8;
    }
    stagger_cooldown = 300;
    stagger_damage = (f32)*(s16 *)(health_block + 4) * *(f32 *)(params + 0x58);
    if (stagger_damage <= 0.0f) {
        stagger_cooldown = 90;
    }
    if (params[0x77] == 0 && (stagger_cooldown * 5 + 2) / 6 < abs_asm(frame_counter - *(s32 *)(params + 0x44)) && damage < stagger_damage) {
        damage = stagger_damage;
    }
    if (*(f32 *)health_block <= 0.0f) {
        hit_level = 4;
    } else if ((f32)(s16)*(u16 *)(health_block + 4) * *(f32 *)(params + 0x5C) <= damage) {
        hit_level = 3;
    } else if ((f32)(s16)*(u16 *)(health_block + 4) * *(f32 *)(params + 0x58) <= damage) {
        hit_level = 2;
    } else if (damage != 0.0f && params[0x77] == 0 && hit != 0 && *(u8 **)(hit + 0x20) != 0
               && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x47) {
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
    if (*(u16 *)(params + 0x38) & 3) {
        return 0;
    }
    if (moby[0x95] == params[0x48] && hit_level < 4) {
        if (params[0x75] != 0) {
            return 0;
        }
        if (params[0x1A] < 2) {
            return 0;
        }
    }
    if (hit != 0 && (*(s32 *)(hit + 0x30) & 1)) {
        *(vu0_q *)knock_dir = *(vu0_q *)(hit + 0x10);
    } else {
        vec_scale(knock_dir, moby + 0xC0, -1.0f);
        knock_dir[2] = 1.0f;
        knock_dir[3] = 5627.925f;
    }
    if (moby_start_hit_reaction(moby, params, knock_dir, hit_level, -1) != 0) {
        *(s32 *)(params + 0x44) = frame_counter_sda;
        if (params[0x48] != 0xFF && params[0x48] != 0) {
            moby_set_state(moby, params[0x10], params[0x48]);
        } else if (params[0x10] != 0xFF && params[0x10] != 0) {
            moby_set_state(moby, params[0x10], -1);
        }
        params[0x1A] = 0;
    }
    func_L39_0067FAA8_0053F850();
    return hit_level;
}
/* localdecomp:end func_L40_0053F850 */
