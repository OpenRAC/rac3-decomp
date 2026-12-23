#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
/* Level 4 (Marcadia), file L04_003E6018.c. Promises fleet near miss (2026-11-20), reworked 2026-11-21.
 * Needs -mvu0-use-vf0-vf2 and @ps2as on that file (VU0 vector adds via include/vu0.h's j-form helpers, inline float
 * constants); with them func_L04_003E6018 needs `__asm__(".extern D_L04_001DF2A0, 4");` to keep its $gp address
 * (checked in the level 04 build on 2026-11-20). check.py --as ps2as --flags=-mvu0-use-vf0-vf2: 6 diff (4 aligned;
 * the 2026-11-20 draft: 40 diff, 36 aligned).
 * Found: the two store groups come out in retail's order when written v->150, v->15E and C8, 140, 30, 81, 82 (found by
 * trying all 120 orders of the five); the hit-damage blocks read h->dmg into a local first (`d = h->dmg;` before the
 * tests in the first, `d = h->dmg; h->dmg = d * 0.5f;` in the second) and compare `m->oClass == h->owner->oClass`;
 * a `vu0_v4 *pp = &pos;` local gives retail's $s0 for &pos.
 * Left: in the last block retail sets the stack argument (`li $v0, 1`) after the two float constants and the last
 * sqc2; here it comes first. Tried: four prototype orders for `explosion_l04_spawn` (including L20_003F1A78.c's
 * EABI-equivalent one), u8/s16 types for the stack arguments, &pos or pp at each use, one temporary for both scaled
 * vectors, vec_add_ab/ba swapped: no gain.
 * 2026-11-21: the sched2 dump (-fsched-verbose-5) shows a tie. When the vadd issues, the `li $v0, 1` and the two float
 * constant loads are all ready at priority 8; the li wins on dependents (4: its `sw` and the three later calls,
 * against 3 for each constant), so it goes first. All 182 positions of the two f32 parameters in
 * `explosion_l04_spawn`'s prototype give 6 diff; so do separate or block-local variables for the constants (the
 * constant-1 locals hoisted to the top give 25), and floats in locals. Stopped per AGENTS.md.
 * LV-R2 retry (2026-11-22): 6 differences (tools/check.py) at level 04 with -mvu0-use-vf0-vf2 @ps2as (the 'aligned' figures above are older wording; the counts are tools/check.py's).
 */
/* RT-B retry (2026-11-22, rac3-w1, upstream b7be60ac): the whole-file line this needs cannot ship. With
 * `-mvu0-use-vf0-vf2 @ps2as` on L04_003E6018.c, Clank700's matched func_L04_003E6018 gives 4 differences at all five
 * placements (04, 12, 18, 26, 29); `-mvu0-use-vf0-vf2` alone keeps it matching, but this draft is then 142 (the
 * default assembler fills one `jal` delay slot that retail leaves as `jal; nop`, and every later word shifts).
 * With both flags it is still 6. */
#include "common.h"

/* localdecomp:start func_L04_003E6038 */
#include "vu0.h"

typedef struct {
    void (*f0)(void *);
} DestructibleHandlers;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    s16 f36;
    u8 pad38[0x38];
    u8 f70;
    u8 pad71[0x10];
    u8 f81;
    u8 f82;
    u8 pad83[0x45];
    f32 fC8;
    u8 padCC[0x4C];
    f32 f118;
    u8 pad11C[0x14];
    u8 f130;
    u8 pad131[0xF];
    s32 f140;
    u8 pad144[0xC];
    s32 f150;
    u8 pad154[0xA];
    u8 f15E;
} DestructibleVars;

typedef struct DestructibleMoby DestructibleMoby;
typedef struct {
    u8 pad0[0x20];
    DestructibleMoby *owner;
    u8 pad24[0x2C - 0x24];
    f32 dmg;
} DestructibleHit;

struct DestructibleMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    DestructibleVars *vars;
    u8 pad6C[0xA8 - 0x6C];
    u8 fA8;
    u8 padA9;
    s16 oClass;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 fC0;
    vu0_v4 fD0;
};

extern void moby_class_list_add(void *);
extern DestructibleHandlers *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern DestructibleHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 moby_hit_damage(void *, void *);
extern s32 moby_bangles_break_by_health(void *, void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void destructible_l04_remove(u8 *, s32);

/* Update for a destructible object: sets its health up on the first frame, then applies hits,
   scaling those from mobys of its own class. With no health left it explodes and is removed. */
void destructible_l04_update(DestructibleMoby *moby) {
    DestructibleVars *pvars = moby->vars;
    DestructibleHit *hit;
    f32 damage;
    vu0_v4 pos;
    vu0_v4 offset_forward;
    vu0_v4 offset_back;

    switch (moby->state) {
    case 0:
        moby_class_list_add(moby);
        if (pvars->f150 > 0) {
            DestructibleHandlers *handlers = class_vtable_get_kind0(0x19E1, 0x6C);
            pvars->f150 = -1;
            pvars->f15E = 2;
            handlers->f0(moby);
            return;
        }
        moby_set_state(moby, 1, -1);
        pvars->fC8 = 0.01f;
        pvars->f140 = 0;
        pvars->f30 = pvars->f34;
        pvars->f81 = 0xFF;
        pvars->f82 = 0xFF;
    case 1:
        break;
    default:
        return;
    }
    moby_colour_pulse_update(moby, &pvars->f70);
    hit = damage_queue_get(moby, 1, 1);
    if (timer_tick_short(&pvars->f36) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        damage = hit->dmg;
        if (pvars->f118 != 0.0f && hit->owner != 0 && moby->oClass == hit->owner->oClass) {
            hit->dmg = damage * pvars->f118;
        }
    } else {
        hit = damage_queue_get(moby, -1, 0);
        if (hit != 0) {
            damage = hit->dmg;
            hit->dmg = damage * 0.5f;
            if (pvars->f118 != 0.0f && hit->owner != 0 && moby->oClass == hit->owner->oClass) {
                hit->dmg *= pvars->f118;
            }
        }
    }
    moby->fA8 = 0xFF;
    damage = moby_hit_damage(moby, hit);
    moby->fA8 = 0xFF;
    pvars->f30 -= damage;
    if (moby_bangles_break_by_health(moby, &pvars->f130, &pvars->f30) != 0) {
        moby_play_sound(0, 0, moby);
    }
    if (pvars->f30 <= 0.0f) {
        vu0_v4 *blast_pos = &pos;
        pos = moby->pos;
        vec_set_length(&offset_back, &moby->fD0, -2.0f);
        vec_add_ba(blast_pos, &offset_back, blast_pos);
        vec_set_length(&offset_forward, &moby->fC0, 1.5f);
        vec_add_ab(blast_pos, &offset_forward, blast_pos);
        explosion_l04_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.75f, 20.0f, 1, 0, 0, 0);
        moby_play_sound(0, 0, moby);
        destructible_l04_remove((u8 *)moby, 1);
    }
}
/* localdecomp:end func_L04_003E6038 */
