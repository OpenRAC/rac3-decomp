#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
extern u8 *moby_array_base_us;
#include "vu0.h"
#include "structs/shared_moby_records.h"
#include "structs/gameplay_types.h"
extern s32 frame_counter_l40_us[] __attribute__((section(".sdata")));
extern void net_msg_send_destroy_us(s32 uid);
extern void moby_set_state(struct Moby *m, s32 state, s32 a2);
extern s32 moby_guber_kind(struct Moby *m);
extern void moby_set_state(struct Moby *, s32, s32);
extern void net_msg_send_destroy_us(s32);
extern s32 ranger_take_damage_us(struct Moby *m, struct RangerTakeTargetVars *mb, s32 uid, s32 a3, s32 torso_hits);
extern void moby_set_state(struct Moby *m, s32 a1, s32 a2);

/* localdecomp:start func_L40_0040C8B8 */
__asm__(".extern D_L40_002485DC, 4");
extern u8 *moby_array_base_us; /* the moby array */
extern void moby_colour_pulse_update_us(struct Moby *m);
extern u8 *damage_queue_get(void *m, s32 kind, s32 a2);
extern u8 *moby_get_guber(u8 *m);
extern void timer_tick_short_us(void *p);
extern void func_003BF4F8(struct Moby *m, void *mb);
extern f32 moby_hit_damage_us(struct Moby *m, u8 *hit);
extern void moby_bangles_break_by_health_us(struct Moby *m, u8 *x, u8 *tv);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *unk_14;
} RangerTakeDamageData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} RangerTakeDamageVars;


/* The Ranger's damage: take the hit on the legs or the torso unless it is friendly fire,
   apply it to the health, die at 0 health or after 200 frames of it. */
s32 ranger_take_damage_us(struct Moby *m, struct RangerTakeTargetVars *mb, s32 uid, s32 a3, s32 torso_hits) {
    struct RangerVars *v = m->pvar;
    struct ClassL01_0044fcd0Health *tv;
    u8 *x;
    struct UnitTakeHitRecord *hit;
    struct Moby *src;
    RangerTakeDamageData *g;
    f32 dmg;
    f32 hv;
    s32 k;

    v->attacker = 0;
    tv = v->health;
    x = v->hit_block;
    moby_colour_pulse_update_us(m);
    if (v->damage.health <= 0.0f) {
        v->counter2 += 1;
    }
    if (v->counter2 > 200) {
        net_msg_send_destroy_us(uid);
    }
    if (torso_hits) {
        hit = damage_queue_get(m, 1, 0);
    } else {
        hit = damage_queue_get(m, 0x10000, 0);
    }
    if (hit == 0) {
        if (torso_hits) {
            hit = damage_queue_get(v->torso, 1, 0);
        } else {
            hit = damage_queue_get(v->torso, 0x10000, 0);
        }
        if (hit == 0) {
            goto done;
        }
        ((struct Moby *)v->torso)->hit = 0xFF;
    }
    if (hit->attacker != 0 && ((struct Moby *)hit->attacker)->oclass == 0x1849 && ((struct Moby *)hit->attacker)->pvar != 0) {
        if (((RangerTakeDamageVars *)((struct Moby *)hit->attacker)->pvar)->unk_2C == v->team_code) {
            hit = 0;
        }
    }
    if (hit != 0 && hit->attacker != 0) {
        src = hit->attacker;
        while (src->parent != 0) {
            src = src->parent;
        }
        g = moby_get_guber(src);
        if (g != 0 && (((RangerGuberVtable *)g->unk_14))->same_team(g, v->team_code)) {
            hit = 0;
            m->hit = 0xFF;
        }
        if (hit != 0) {
            v->attacker = src;
        }
    }
done:
    timer_tick_short_us(&v->damage.hit_delay);
    if (hit != 0) {
        if (v->damage.hit_delay != 0) {
            hit = 0;
            m->hit = 0xFF;
        }
        if (hit != 0) {
            v->pulse.to[0] = 0xC8;
            func_003BF4F8(m, &v->pulse);
            hv = hit->raw_damage;
            if (mb->unk_A8 != 0.0f && hit->attacker != 0 && m->oclass == ((struct Moby *)hit->attacker)->oclass) {
                hit->raw_damage = hv * mb->unk_A8;
            }
            v->damage.hit_delay = 10;
            if (hit->attacker != 0 && ((struct Moby *)hit->attacker)->oclass == 0x108F) {
                v->damage.hit_delay = 0x3C;
            }
        }
    }
    dmg = moby_hit_damage_us(m, hit);
    m->hit = 0xFF;
    *(f32 *)tv -= dmg;
    if (v->damage.health <= 0.0f && moby_guber_kind(m) != 0) {
        moby_set_state(m, mb->state, mb->substate);
    }
    if (x != 0) {
        moby_bangles_break_by_health_us(m, x, (u8 *)tv);
    }
    if (dmg == 0.0f) {
        return 0;
    }
    mb->unk_70 = -1;
    if (hit != 0 && hit->attacker != 0) {
        mb->unk_70 = (((u8 *)hit->attacker) - moby_array_base_us) >> 8;
    }
    k = tv->unk_04 * mb->unk_58 <= 0.0f ? 90 : 300;
    if (mb->unk_77 == 0) {
        if (k < abs_asm(frame_counter_l40_us[0] - mb->unk_44)) {
            return 0;
        }
    } else {
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L40_0040C8B8 */
