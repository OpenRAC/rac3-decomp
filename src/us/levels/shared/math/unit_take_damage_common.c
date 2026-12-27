#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/math_types.h"


/* localdecomp:start func_L40_003F1628 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 current;
    /* 0x04 */ s16 maximum;
    /* 0x06 */ u8 pad6[0x1A];
} NetUnitHealth;
typedef struct {
    NetUnitHealth *health_record;
    u8 pad4[0x1C];
    u8 *bangles;
    u8 pad24[0xC];
    f32 health;
    u8 pad34[0x12C];
    u8 hit_block[7];
    u8 unk_167;
    u8 pad168[0x154];
    s32 dead_frames;
    s32 team;
} NetUnitVars;
typedef struct {
    u8 pad0[0x10];
    u8 state;
    u8 pad11[0x33];
    s32 unk_44;
    u8 substate;
    u8 pad49[0xF];
    f32 unk_58;
    u8 pad5C[0x14];
    s16 attacker_index;
    u8 pad72[5];
    u8 unk_77;
    u8 pad78[0x30];
    f32 unk_A8;
} NetUnitClass;

extern u8 *moby_array_base_us;
extern s32 frame_counter_l40_us;
__asm__(".extern D_L40_002485DC, 4");
__asm__(".extern D_L40_002412AC, 16");
extern void moby_colour_pulse_update_us(void *);
extern void net_msg_send_destroy_us(void *);
extern NetUnitHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern UnitIfaceSource *moby_class_interface(void *);
extern void func_003BF4F8(void *, void *);
extern f32 moby_hit_damage_us(void *, void *);
extern s32 moby_guber_kind(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_bangles_break_by_health_us(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} UnitTakeDamageCommonVars;


/* Shared hit handling for a network unit. It runs the color pulse, sends the destroy message
   after more than 200 frames at 0 health, takes the queued hit (damage_queue_get, mask 0x10000,
   or 1 when flag is set), drops hits from the unit's own team, flashes the unit and applies the
   damage, then switches to the death state of cls, or to state 0x16 for a heavy hit, and records
   the attacker's moby index (cls +0x70). cls holds the unit's state numbers and health factors;
   uid is its guber UID. Always returns 0. */
s32 unit_take_damage_common_us(struct Moby *a, NetUnitClass *b, void *c, s32 unused, s32 d) {
    NetUnitVars *s;
    NetUnitHealth *p;
    u8 *w20;
    NetUnitHit *t;
    struct Moby *obj;
    f32 dist;
    f32 f2;
    UnitIface *r;

    s = a->pvar;
    p = s->health_record;
    w20 = s->bangles;
    moby_colour_pulse_update_us(a);
    if (s->health <= 0.0f) {
        s->dead_frames = s->dead_frames + 1;
    }
    if (s->dead_frames >= 0xC9 && a->state != 0x1C) {
        net_msg_send_destroy_us(c);
    }
    if (d != 0) {
        t = damage_queue_get(a, 1, 0);
    } else {
        t = damage_queue_get(a, 0x10000, 0);
    }
    if (timer_tick_short_us(p->pad6) == 0) {
        t = 0;
    }
    if (t != 0) {
        obj = t->unk_20;
        if (obj != 0 && obj->oclass == 0x1849 && obj->pvar != 0) {
            if (((UnitTakeDamageCommonVars *)obj->pvar)->unk_2C == s->team) {
                t = 0;
            }
        }
    }
    if (t != 0) {
        obj = t->unk_20;
        if (obj != 0) {
            struct Moby *q = obj;
            while (q->parent != 0) {
                q = q->parent;
            }
            r = moby_class_interface(q)->fn4(q);
            if (r != 0) {
                if (r->unk_14->fn1C(r, s->team) != 0) {
                    t = 0;
                    a->hit = 0xFF;
                }
            }
        }
        if (t != 0) {
            s->unk_167 = 0xC8;
            func_003BF4F8(a, s->hit_block);
            f2 = t->hit_amount;
            if (b->unk_A8 != 0.0f) {
                if (t->unk_20 == 0 || a->oclass != ((struct Moby *)t->unk_20)->oclass) {
                    goto after;
                }
                t->hit_amount = f2 * b->unk_A8;
            }
        }
    }
after:
    dist = moby_hit_damage_us(a, t);
    a->hit = 0xFF;
    p->current = p->current - dist;
    if (s->health <= 0.0f) {
        if (moby_guber_kind(a) != 0 && a->state != b->state) {
            moby_set_state(a, b->state, b->substate);
            goto tail;
        }
    }
    if (t != 0) {
        if (s->health * 0.01f < dist && a->state != 0x16) {
            moby_set_state(a, 0x16, -1);
        }
    }
tail:
    if (w20 != 0) {
        moby_bangles_break_by_health_us(a, w20, p);
    }
    if (dist != 0.0f) {
        b->attacker_index = -1;
        if (t != 0 && t->unk_20 != 0) {
            b->attacker_index = (t->unk_20 - moby_array_base_us) >> 8;
        }
        {
            s32 x;
            if ((f32)p->maximum * b->unk_58 <= 0.0f) {
                x = 0x5A;
            } else {
                x = 0x12C;
            }
            if (b->unk_77 || (x) < abs_asm(frame_counter_l40_us - b->unk_44)) return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003F1628 */
