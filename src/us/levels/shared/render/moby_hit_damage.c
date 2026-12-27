#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"


typedef struct {
    u8 pad0[0x20];
    u8 *moby;
    u32 flags;
    u8 unk_28;
    u8 pad29[3];
    f32 damage;
} MobyHit;

/* localdecomp:start func_L01_004443B0 */
extern struct DamageRecord *moby_damage_record_us(s32 a0);
extern u8 moby_weapon_item(u8 *p);
extern struct HitReaction *moby_reaction_vars(s32 a0);

/* Looks up a record with moby_damage_record, expires its stale pointer or 0x79-frame timer, adopts
 * the new source's pointer, applies a minimum for the result float, tags the record byte 0x18 by
 * the source's flag bits, and returns the float. */
f32 moby_hit_damage_us(s32 a0, MobyHit *a1) {
    struct DamageRecord *p = moby_damage_record_us(a0);
    f32 f = 0.0f;
    if (p != 0) {
        u8 *q = p->attacker;
        if (q != 0) {
            u8 c = q[0x20];
            if (c != 0xFE) {
                if (c == 0xFD) {
                    p->attacker_frames = 0;
                    p->attacker = 0;
                }
            } else {
                p->attacker_frames = 0;
                p->attacker = 0;
            }
        }
        {
            short t = p->attacker_frames;
            if (t != 0) {
                p->attacker_frames = (unsigned short)p->attacker_frames + 1;
                if (t >= 0x79) {
                    p->attacker = 0;
                    p->attacker_frames = 0;
                }
            }
        }
        if (a1 != 0) {
            u8 *x = a1->moby;
            f = a1->damage;
            if (x != 0) {
                if (p->attacker != x) {
                    p->attacker = x;
                    p->weapon = moby_weapon_item(a1->moby);
                    p->attacker_frames = 1;
                } else {
                    if (a1->unk_28 == 9) {
                        if (p->attacker_frames < 0x3C) f = 0.0f;
                        else p->attacker_frames = 1;
                    } else {
                        if (p->attacker_frames < 10) f = 0.0f;
                        p->attacker_frames = 1;
                    }
                }
            }
            if ((f32)p->max_health <= 1.0f && f > 0.0f && f < 1.0f) f = 1.0f;
            if (a1->flags & 0x100000) {
                struct HitReaction *o = moby_reaction_vars(a0);
                if (o != 0) o->effect = 1;
            } else if (a1->flags & 0x200000) {
                struct HitReaction *o = moby_reaction_vars(a0);
                if (o != 0) o->effect = 2;
            } else if (a1->flags & 0x400000) {
                struct HitReaction *o = moby_reaction_vars(a0);
                if (o != 0) o->effect = 3;
            } else if (a1->flags & 0x10000000) {
                struct HitReaction *o = moby_reaction_vars(a0);
                if (o != 0) o->effect = 4;
            } else {
                struct HitReaction *o = moby_reaction_vars(a0);
                if (o != 0) o->effect = 0;
            }
        }
    }
    return f;
}
/* localdecomp:end func_L01_004443B0 */
