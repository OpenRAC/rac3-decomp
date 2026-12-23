#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* declared by functions of L40_003EFDE0.c, which this file was cut from */
extern void squad_promote_next_leader(Moby *);
extern u8 *unit_group_find(s32 a0);
extern u8 *unit_group_next(u8 *a0, s32 *a1);

/* localdecomp:start func_L40_003F19E0 */
/* Empty hook: copies the vector into a local and returns. Callers pass a squad bot's new
   destination or direction, probably for a debug or marker call that the shipped game compiled
   away. */
void vec4_copy_discard(Vec4_003F1538 *pos) {
    Vec4_003F1538 copy = *pos;
}
/* localdecomp:end func_L40_003F19E0 */

/* localdecomp:start func_L40_003F19F8 */
extern u8 *unit_group_find(s32 a0);
extern u8 *unit_group_next(u8 *a0, s32 *a1);
extern void squad_collect_members(Moby *, s32);

/* Called when a squad leader ends: the first other member of its group that is not in state 0xFE
   or 0xFD becomes the leader. */
void squad_promote_next_leader(Moby *old_leader) {
    u8 *pvars = old_leader->pVar;
    u8 *group;
    u8 *entry;
    Moby *member;
    s32 i;

    if (*(s32 *)(pvars + 0x2AC) == 0xFF) {
        return;
    }
    group = unit_group_find(*(s32 *)(pvars + 0x2AC));
    for (i = 0; (entry = unit_group_next(group, &i)) != 0 && (member = *(Moby **)(entry + 0x1C)) != 0; i++) {
        if (member == old_leader || member == 0) {
            continue;
        }
        if (member->field_20 == 0xFE) {
            continue;
        }
        if (member->field_20 == 0xFD) {
            continue;
        }
        *(s32 *)((u8 *)member->pVar + 0x264) = 0x539;
        squad_collect_members(member, 1);
        return;
    }
}
/* localdecomp:end func_L40_003F19F8 */

/* localdecomp:start func_L40_003F1AD0 */
#include "vu0.h"
typedef struct { f32 current; s16 maximum; u8 pad6[0x1A]; } NetUnitHealth;
typedef struct {
    NetUnitHealth *health_record;
    u8 pad4[0x1C];
    u8 *bangles;
    u8 pad24[0xC];
    f32 health;
    u8 pad34[0x12C];
    u8 hit_block[7];
    u8 b167;
    u8 pad168[0x154];
    s32 dead_frames;
    s32 team;
} NetUnitVars;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x47];
    NetUnitVars *p68;
    u8 pad6C[0x3E];
    s16 hAA;
} NetUnitMoby;
typedef struct {
    u8 pad0[0x10];
    u8 death_state;
    u8 pad11[0x33];
    s32 w44;
    u8 death_substate;
    u8 pad49[0xF];
    f32 f58;
    u8 pad5C[0x14];
    s16 attacker_index;
    u8 pad72[5];
    u8 b77;
    u8 pad78[0x30];
    f32 fA8;
} NetUnitClass;
typedef struct {
    u8 pad0[0x20];
    u8 *w20;
    u8 pad24[8];
    f32 f2C;
} NetUnitHit;
typedef struct { u8 pad0[0x1C]; s32 (*fn1C)(void *, s32); } UnitIfaceVtable;
typedef struct { u8 pad0[0x14]; UnitIfaceVtable *p14; } UnitIface;
typedef struct { u8 pad0[4]; UnitIface *(*fn4)(void *); } UnitIfaceSource;

extern u8 *moby_array;
extern s32 frame_counter;
__asm__(".extern D_L40_0024845C, 4");
__asm__(".extern D_L40_0024112C, 16");
extern void moby_colour_pulse_update(void *);
extern void net_msg_send_destroy(void *);
extern NetUnitHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern UnitIfaceSource *moby_class_interface(void *);
extern void moby_hit_flash_start_front(void *, void *);
extern f32 moby_hit_damage(void *, void *);
extern s32 moby_guber_kind(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_bangles_break_by_health(void *, void *, void *);

/* Shared hit handling for a network unit. It runs the color pulse, sends the destroy message
   after more than 200 frames at 0 health, takes the queued hit (damage_queue_get, mask 0x10000,
   or 1 when flag is set), drops hits from the unit's own team, flashes the unit and applies the
   damage, then switches to the death state of cls, or to state 0x16 for a heavy hit, and records
   the attacker's moby index (cls +0x70). cls holds the unit's state numbers and health factors;
   uid is its guber UID. Always returns 0. */
s32 unit_take_damage_common(NetUnitMoby *unit, NetUnitClass *cls, void *uid, s32 unused, s32 flag) {
    NetUnitVars *pvars;
    NetUnitHealth *health;
    u8 *bangle_state;
    NetUnitHit *hit;
    u8 *source;
    f32 damage;
    f32 hit_amount;
    UnitIface *iface;

    pvars = unit->p68;
    health = pvars->health_record;
    bangle_state = pvars->bangles;
    moby_colour_pulse_update(unit);
    if (pvars->health <= 0.0f) {
        pvars->dead_frames = pvars->dead_frames + 1;
    }
    if (pvars->dead_frames >= 0xC9 && unit->b20 != 0x1C) {
        net_msg_send_destroy(uid);
    }
    if (flag != 0) {
        hit = damage_queue_get(unit, 1, 0);
    } else {
        hit = damage_queue_get(unit, 0x10000, 0);
    }
    if (timer_tick_short((u8 *)health + 6) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        source = hit->w20;
        if (source != 0 && *(s16 *)(source + 0xAA) == 0x1849 && *(u8 **)(source + 0x68) != 0) {
            if (*(s32 *)(*(u8 **)(source + 0x68) + 0x2C) == pvars->team) {
                hit = 0;
            }
        }
    }
    if (hit != 0) {
        source = hit->w20;
        if (source != 0) {
            u8 *q = source;
            while (*(u8 **)(q + 0xB8) != 0) {
                q = *(u8 **)(q + 0xB8);
            }
            iface = moby_class_interface(q)->fn4(q);
            if (iface != 0) {
                if (iface->p14->fn1C(iface, pvars->team) != 0) {
                    hit = 0;
                    *(u8 *)((u8 *)unit + 0xA8) = 0xFF;
                }
            }
        }
        if (hit != 0) {
            pvars->b167 = 0xC8;
            moby_hit_flash_start_front(unit, pvars->hit_block);
            hit_amount = hit->f2C;
            if (cls->fA8 != 0.0f) {
                if (hit->w20 == 0 || unit->hAA != *(s16 *)(hit->w20 + 0xAA)) {
                    goto after;
                }
                hit->f2C = hit_amount * cls->fA8;
            }
        }
    }
after:
    damage = moby_hit_damage(unit, hit);
    *(u8 *)((u8 *)unit + 0xA8) = 0xFF;
    health->current = health->current - damage;
    if (pvars->health <= 0.0f) {
        if (moby_guber_kind(unit) != 0 && unit->b20 != cls->death_state) {
            moby_set_state(unit, cls->death_state, cls->death_substate);
            goto tail;
        }
    }
    if (hit != 0) {
        if (pvars->health * 0.01f < damage && unit->b20 != 0x16) {
            moby_set_state(unit, 0x16, -1);
        }
    }
tail:
    if (bangle_state != 0) {
        moby_bangles_break_by_health(unit, (void *)bangle_state, health);
    }
    if (damage != 0.0f) {
        cls->attacker_index = -1;
        if (hit != 0 && hit->w20 != 0) {
            cls->attacker_index = (hit->w20 - moby_array) >> 8;
        }
        {
            s32 window;
            if ((f32)health->maximum * cls->f58 <= 0.0f) {
                window = 0x5A;
            } else {
                window = 0x12C;
            }
            if (cls->b77 || (window * 5 + 2) / 6 < abs_asm(frame_counter - cls->w44)) return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003F1AD0 */
