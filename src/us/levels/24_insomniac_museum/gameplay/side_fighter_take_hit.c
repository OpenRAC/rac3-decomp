#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L24_00357828 */
#include "vu0.h"
__asm__(".extern D_L24_001DF51C_00357828, 4");
extern u8 *D_L24_001DF51C_00357828;
extern s32 D_L24_001DF0C0_00357828;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_museum_us[];
extern u8 hero_position_us[];
extern void moby_colour_pulse_update_us(void *, void *);
extern struct SideFighterTakeDamage *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern f32 moby_hit_damage_us(void *, void *);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void vec_scale_us(f32 *, void *, f32);
extern s32 hit_reaction_start_us(void *, void *, void *, s32, s32);

/* Applies a hit to a moby: reads the damage from the hit record, subtracts it from the health in
 * vars, scales it for flagged hits, notes the attacker and picks a stun length (300 or 90) from
 * remaining health; returns 0 if nothing applies. */
s32 side_fighter_take_hit_us(struct Moby *obj, struct SideFighterTakeRecord *r, s32 flag) {
    s32 lvl = 0;
    struct SideFighterVars *s;
    struct SideFighterTakeHealth *h;
    u8 *t21;
    struct SideFighterTakeDamage *hit;
    f32 dmg;
    f32 base;
    f32 hp;
    s32 thr;
    f32 dir[4];

    if (!(obj->mode_flags & 0x20)) {
        return 0;
    }
    s = obj->pvar;
    h = s->health;
    t21 = s->unk_20;
    if (r == 0) {
        return 0;
    }
    if (h == 0) {
        return 0;
    }
    moby_colour_pulse_update_us(obj, r);
    base = 0.0f;
    hit = damage_queue_get(obj, 0x10000, 0);
    if (timer_tick_short_us(h->unk_06) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        base = hit->raw_amount;
        if (r->unk_A8 != 0.0f && hit->unk_20 != 0
            && obj->oclass == ((struct Moby *)hit->unk_20)->oclass) {
            hit->raw_amount = base * r->unk_A8;
        }
        if (flag != 0) {
            hit->raw_amount = hit->raw_amount * r->unk_AC;
        }
    }
    dmg = moby_hit_damage_us(obj, hit);
    obj->hit = 0xFF;
    h->health = h->health - dmg;
    if (t21 != 0) {
        moby_bangles_break_by_health_us(obj, t21, h);
    }
    if ((flag == 0 || hit == 0) && dmg == 0.0f) {
        return 0;
    }
    r->unk_70 = -1;
    if (hit != 0 && hit->unk_20 != 0) {
        r->unk_70 = ((u8 *)hit->unk_20 - D_L24_001DF51C_00357828) >> 8;
    }
    {
        s32 ix = h->unk_17;
        f32 k = ((struct WeaponRow *)(item_weapon_rows_us[ix] * 0xF0 + (u8 *)weapon_table_museum_us))->shots_per_second;
        thr = 300;
        hp = (f32)(s16)h->unk_04 * r->unk_58;
        if (hp <= dmg * k) {
            thr = 90;
        }
    }
    if (r->unk_77 == 0 && thr < abs_asm(D_L24_001DF0C0_00357828 - r->unk_44) && dmg < hp) {
        dmg = hp;
    }
    if (h->health <= 0.0f) {
        lvl = 4;
    } else if ((f32)(s16)h->unk_04 * r->unk_5C <= dmg) {
        lvl = 3;
    } else if ((f32)(s16)h->unk_04 * r->unk_58 <= dmg) {
        lvl = 2;
    } else if (dmg != 0.0f && r->unk_77 == 0 && hit != 0 && hit->unk_20 != 0
               && ((struct Moby *)hit->unk_20)->oclass == 0x47) {
        lvl = 2;
    } else if (base != 0.0f) {
        lvl = 1;
    }
    if (flag != 0 && (u32)(lvl - 1) <= 2) {
        lvl = 6;
    }
    if (lvl >= 2 && hit != 0 && h->unk_17 == 9) {
        f32 f = moby_vec_horizontal_length(obj, &hit->length, 0);
        vec_sub_ab(&hit->length, &obj->position, hero_position_us);
        moby_vec_set_horizontal_length(obj, &hit->length, &hit->length, 0, f);
    }
    if (lvl == 0) {
        return 0;
    }
    if (r->unk_38 & 3) {
        return 0;
    }
    if (obj->behavior == r->substate && lvl < 4) {
        if (r->unk_75 != 0) {
            return 0;
        }
        if (r->unk_1A < 2) {
            return 0;
        }
    }
    if (hit != 0 && (hit->unk_30 & 1)) {
        *(vu0_q *)dir = *(vu0_q *)&hit->length;
    } else {
        vec_scale_us(dir, obj->matrix, -1.0f);
        dir[2] = 1.0f;
        dir[3] = 5627.925f;
    }
    if (hit_reaction_start_us(obj, r, dir, lvl, -1) != 0) {
        r->unk_44 = D_L24_001DF0C0_00357828;
        if (flag == 0) {
            if (r->substate != 0xFF && r->substate != 0) {
                moby_set_state(obj, r->state, r->substate);
            } else if (r->state != 0xFF && r->state != 0) {
                moby_set_state(obj, r->state, -1);
            }
        }
        r->unk_1A = 0;
    }
    return lvl;
}
/* localdecomp:end func_L24_00357828 */
