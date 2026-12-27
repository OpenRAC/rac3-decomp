#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/marcadia_records.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L04_003CC958 */
__asm__(".extern D_L04_001DFE1C, 4");
extern u8 *moby_array_base_marcadia_us;
extern s32 frame_counter_marcadia_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_marcadia_us[];
extern u8 hero_position_us[];
extern void moby_colour_pulse_update_us(void *, void *);
extern struct GalacticRangerSoloQueuedHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern f32 moby_hit_damage_us(void *, void *);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void vec_scale_us(f32 *, void *, f32);
extern s32 galactic_ranger_solo_knockback_setup(void *, void *, void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Applies a hit to a moby with health: reads the damage from the hitter, subtracts it from health,
 * grades the hit into a level 0-6 from health fractions and thresholds, and if the hit counts
 * starts the matching animation. Returns the level. */
s32 galactic_ranger_solo_take_damage_us(struct Moby *obj, struct GalacticRangerSoloReactArg *r, s32 flag) {
    s32 lvl = 0;
    struct GalacticRangerSoloVars *s;
    struct GalacticRangerSoloDamageRecord *h;
    u8 *t21;
    struct GalacticRangerSoloQueuedHit *hit;
    f32 dmg;
    f32 base;
    f32 hp;
    s32 thr;
    f32 dir[4];

    if (!(obj->mode_flags & 0x20)) {
        return 0;
    }
    s = obj->pvar;
    h = s->damage_record;
    t21 = s->bangles;
    if (r == 0) {
        return 0;
    }
    if (h == 0) {
        return 0;
    }
    moby_colour_pulse_update_us(obj, r);
    base = 0.0f;
    hit = damage_queue_get(obj, 1, 0);
    if (timer_tick_short_us(h->unk_06) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        base = hit->raw_damage;
        if (r->unk_A8 != 0.0f && hit->unk_20 != 0
            && obj->oclass == ((struct Moby *)hit->unk_20)->oclass) {
            hit->raw_damage = base * r->unk_A8;
        }
        if (flag != 0) {
            hit->raw_damage = hit->raw_damage * r->unk_AC;
        }
    }
    dmg = moby_hit_damage_us(obj, hit);
    obj->hit = 0xFF;
    h->health = h->health - dmg;
    if (t21 != 0) {
        moby_bangles_break_by_health_us(obj, t21, h);
    }
    if (dmg == 0.0f) {
        return 0;
    }
    r->unk_70 = -1;
    if (hit != 0 && hit->unk_20 != 0) {
        r->unk_70 = ((u8 *)hit->unk_20 - moby_array_base_marcadia_us) >> 8;
    }
    {
        s32 ix = h->unk_17;
        f32 k = ((struct WeaponRow *)(item_weapon_rows_us[ix] * 0xF0 + (u8 *)weapon_table_marcadia_us))->shots_per_second;
        thr = 300;
        hp = (f32)(s16)h->unk_04 * r->unk_58;
        if (hp <= dmg * k) {
            thr = 90;
        }
    }
    if (r->unk_77 == 0 && thr < abs_asm(frame_counter_marcadia_us - r->frame_counter_marcadia) && dmg < hp) {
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
    if (galactic_ranger_solo_knockback_setup(obj, r, dir, lvl) != 0) {
        r->frame_counter_marcadia = frame_counter_marcadia_us;
        if (r->substate != 0xFF) {
            moby_set_state(obj, r->state, r->substate);
        } else {
            moby_set_state(obj, r->state, -1);
        }
        r->unk_1A = 0;
    }
    return lvl;
}
/* localdecomp:end func_L04_003CC958 */
