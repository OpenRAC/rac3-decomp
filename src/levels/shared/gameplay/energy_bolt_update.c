#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L04_00355058 */

extern u8 *coll_hit_moby[];
extern u8 *coll_hit_result[];
extern void energy_bolt_draw(u8 *);
extern void energy_bolt_burst(f32, void *, u32, u32, u32, u32, u32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 ball_damage(s32, s32, f32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_remove(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);


/* Update of an energy bolt: moves it, damages what its path hits, and after 100 frames blows up
   whatever is around it. State 1 spawns the impact burst and removes the moby; while flying it
   queues the trail draw. */
void energy_bolt_update(struct Moby *moby) {
    struct EnergyBoltVars *pvars;
    u8 *skip_moby;
    struct Moby *other;
    u8 *coll_result;
    vu0_v4 next_pos;
    u8 damage[0x30];
    vu0_v4 push;
    u8 hit_damage[0x30];
    s32 blocked;

    pvars = moby->pvar;
    skip_moby = moby;
    if (pvars->skip_source != 0xFFFFFFFF) {
        skip_moby = (u8 *)pvars->source;
    }
    pvars->counter++;
    if (pvars->counter >= 0x65) {
        ball_damage_pushed((s32)moby, 0.6f, (s32)(&moby->position), pvars->damage_flags, pvars->damage, 0.0f, 0, 1, 0);
        moby_set_state(moby, 1, -1);
    }
    switch (moby->state) {
    case 0:
        pvars->unk_38 = pvars->unk_38 + pvars->phase_step;
        vec_add_ba(&next_pos, &moby->position, pvars);
        damage_info_fill(damage, moby, pvars->damage_flags, pvars->damage, pvars);
        ((struct FireballDamage *)damage)->oclass = moby->oclass;
        ((struct FireballDamage *)damage)->unk_10 = pvars->source;
        ((struct FireballDamage *)damage)->skip_source = pvars->skip_source;
        damage[0x19] = 1;
        damage[0x18] = 0;
        moby_list_coll_on();
        blocked = coll_line(&moby->position, &next_pos, 0, skip_moby, damage);
        if (blocked != 0) {
            other = coll_hit_moby[0];
            if (other != 0 && other->oclass == 0x186D && other->state != 2 && other->state != 5) {
                other->state = 4;
            }
        }
        moby_list_coll_off();
        if (blocked != 0) {
            coll_result = (u8 *)coll_hit_result;
            if (((EnergyBoltUpdateCollResult *)coll_result)->unk_18 != 0) {
                if (((EnergyBoltUpdateCollResult *)coll_result)->unk_18 != pvars->source) {
                    push = pvars->push;
                    vec_scale(&push, &push, 2.0f);
                    push.w = 5627.925f;
                    damage_info_fill(hit_damage, moby, pvars->damage_flags, pvars->damage, &push);
                    hit_damage[0x19] = 1;
                    ((struct FireballDamage *)hit_damage)->oclass = moby->oclass;
                    ((struct FireballDamage *)hit_damage)->unk_14 = 0x10000;
                    hit_damage[0x18] = 0;
                    ((struct FireballDamage *)hit_damage)->unk_10 = pvars->source;
                    ((struct FireballDamage *)hit_damage)->skip_source = pvars->skip_source;
                    ball_damage((s32)(coll_result + 0x20), 0, 0.3f, (s32)moby, (s32)hit_damage);
                    moby_set_state(moby, 1, -1);
                    return;
                }
            } else {
                push = pvars->push;
                vec_scale(&push, &push, 3.0f);
                push.w = 5627.925f;
                damage_info_fill(hit_damage, moby, pvars->damage_flags, pvars->damage, &push);
                hit_damage[0x19] = 1;
                ((struct FireballDamage *)hit_damage)->oclass = moby->oclass;
                hit_damage[0x18] = 0;
                ((struct FireballDamage *)hit_damage)->unk_10 = pvars->source;
                ((struct FireballDamage *)hit_damage)->skip_source = pvars->skip_source;
                ball_damage((s32)(coll_result + 0x20), 0, 0.6f, (s32)skip_moby, (s32)hit_damage);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        moby->position = next_pos;
        vec_scale(&push, pvars, -0.5f);
        qzero(hit_damage);
        break;
    case 1:
        energy_bolt_burst(5.85f, &moby->position, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 0x507030FF, 0x320000FF);
        moby_remove(moby);
        return;
    }
    vec_rotate_axis(&moby->matrix[2], &moby->matrix[2], &moby->matrix[1], 0.0f);
    vec_rotate_axis(moby->matrix, moby->matrix, &moby->matrix[1], 0.0f);
    draw_callback_add(energy_bolt_draw, moby);
}
/* localdecomp:end func_L04_00355058 */
