#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"

/* localdecomp:start func_L40_0053CFA0 */
__asm__(".extern D_L40_002485DC, 4");
__asm__(".extern D_001D5A1C_sda, 4");
extern u8 *moby_array_base_us;
extern s32 D_001D5A1C_sda;
extern s32 frame_counter_l40_us;
__asm__(".extern D_L40_00248780, 32");
extern u8 *unit_damage_stat_mobys_us;
extern s32 unit_damage_stat_table_us[][0x9C];
extern void moby_colour_pulse_update_us(void *, void *);
extern void enemy_record_ground_material(void *, void *);
extern struct UnitTakeHitRecord *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void *moby_class_interface(void *);
extern f32 moby_hit_damage_us(void *, void *);
extern s32 enemy_ground_material_is_lethal(void *, void *);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern void vec_scale_us(f32 *, void *, f32);
extern s32 moby_start_hit_reaction_us(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L39_0067CF88_0053CFA0(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 *unk_14;
} UnitTakeHitMpData;


/* The multiplayer form of a unit's hit handler: applies the queued hit (mask 0x10000; a same-team
   shooter is ignored through the guber interface), takes the damage off the health block's float,
   breaks bangles, records the attacker in params +0x70, adds the damage to the per-player stat
   table (`unit_damage_stat_table`), and picks a hit level (0 none, 1..4 flinch, stagger, big hit,
   dead; 6 for a strong hit) that picks the reaction state (moby_set_state with params +0x10 /
   +0x48). @param moby the unit @param params the class hit parameters @param strong non-zero for
   a strong attack @return the hit level (0 for none) */
s32 unit_take_hit_mp_us(struct Moby *obj, struct UnitTakeHitParams *r, s32 flag) {
    s32 lvl = 0;
    struct GuberRecord *a = obj->guber;
    struct UnitTakeHitVars *s;
    struct UnitTakeHitHealthBlock *h;
    u8 *t21;
    struct UnitTakeHitRecord *hit;
    f32 dmg;
    f32 base;
    f32 hp;
    s32 thr;
    s32 i;
    f32 dir[4];

    if (!(obj->mode_flags & 0x20)) {
        return 0;
    }
    s = obj->pvar;
    h = s->health_block;
    t21 = s->bangle_block;
    if (r == 0) {
        return 0;
    }
    if (h == 0) {
        return 0;
    }
    moby_colour_pulse_update_us(obj, r);
    base = 0.0f;
    enemy_record_ground_material(obj, r);
    hit = damage_queue_get(obj, 0x10000, 0);
    if (timer_tick_short_us(h->unk_06) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        u8 *p = hit->attacker;
        if (p != 0 && a != 0) {
            struct Moby *q = p;
            UnitTakeHitMpData *x;
            while (q->parent != 0) {
                q = q->parent;
            }
            x = (*(u8 *(**)(void *))((u8 *)moby_class_interface(q) + 4))(q);
            if (x != 0 && (*(s32 (**)(void *, s32))(x->unk_14 + 0x1C))(x, a->team_code) != 0) {
                hit = 0;
                obj->hit = 0xFF;
            }
        }
    }
    if (hit != 0) {
        base = hit->raw_damage;
        if (r->unk_A8 != 0.0f && hit->attacker != 0
            && obj->oclass == ((struct Moby *)hit->attacker)->oclass) {
            hit->raw_damage = base * r->unk_A8;
        }
        if (flag != 0) {
            hit->raw_damage = hit->raw_damage * r->unk_AC;
        }
    }
    if (h->unk_1C == 8) {
        h->unk_1C = 10;
    }
    dmg = moby_hit_damage_us(obj, hit);
    obj->hit = 0xFF;
    if (enemy_ground_material_is_lethal(obj, r) != 0 || obj->position.z < r->unk_40) {
        dmg = h->unk_00;
        hit = 0;
    }
    h->unk_00 = h->unk_00 - dmg;
    if (t21 != 0) {
        moby_bangles_break_by_health_us(obj, t21, h);
    }
    if (dmg == 0.0f) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if ((&unit_damage_stat_mobys_us)[i] == obj) {
            unit_damage_stat_table_us[i][h->unk_17] += (s32)(dmg * 32.0f);
        }
    }
    r->unk_70 = -1;
    if (hit != 0 && hit->attacker != 0) {
        r->unk_70 = ((u8 *)hit->attacker - moby_array_base_us) >> 8;
    }
    thr = 300;
    hp = (f32)(s16)h->unk_04 * r->unk_58;
    if (hp <= 0.0f) {
        thr = 90;
    }
    if (r->unk_77 == 0 && thr < abs_asm(frame_counter_l40_us - r->unk_44) && dmg < hp) {
        dmg = hp;
    }
    if (h->unk_00 <= 0.0f) {
        lvl = 4;
    } else if ((f32)(s16)h->unk_04 * r->unk_5C <= dmg) {
        lvl = 3;
    } else if ((f32)(s16)h->unk_04 * r->unk_58 <= dmg) {
        lvl = 2;
    } else if (dmg != 0.0f && r->unk_77 == 0 && hit != 0 && hit->attacker != 0
               && ((struct Moby *)hit->attacker)->oclass == 0x47) {
        lvl = 2;
    } else if (base != 0.0f) {
        lvl = 1;
    }
    if (flag != 0 && (u32)(lvl - 1) <= 2) {
        lvl = 6;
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
        *(vu0_q *)dir = *(vu0_q *)&hit->unk_10;
    } else {
        vec_scale_us(dir, obj->matrix, -1.0f);
        dir[2] = 1.0f;
        dir[3] = 5627.925f;
    }
    if (moby_start_hit_reaction_us(obj, r, dir, lvl, -1) != 0) {
        r->unk_44 = D_001D5A1C_sda;
        if (r->substate != 0xFF && r->substate != 0) {
            moby_set_state(obj, r->state, r->substate);
        } else if (r->state != 0xFF && r->state != 0) {
            moby_set_state(obj, r->state, -1);
        }
        r->unk_1A = 0;
    }
    func_L39_0067CF88_0053CFA0();
    return lvl;
}
/* localdecomp:end func_L40_0053CFA0 */
