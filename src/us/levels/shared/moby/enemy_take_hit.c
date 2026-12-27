#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"
#include "structs/weapon.h"

/*
 * NTSC-U version of `enemy_take_hit`: the hit timeout (90 or 300 frames) is compared as is,
 * without the 50 Hz rescale (timeout * 5 + 2) / 6.
 */
/* localdecomp:start func_L01_0044FCD0 */
/* Applies a hit to an object: subtracts the damage from its health, grades the hit and starts the
 * hit reaction. rac2's moby_apply_damage_to_object_pal (src/pal/game/002B1A50-cc-g8.c) plus rac3's
 * extras (the 0xA hit type, the 0x1B39/0x19DB/0x1843 special cases, the record 0x37 check,
 * `item_damage_tally_add`, the 0xB4/0xBC/delayed gate). */

extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 hero_position_us[];
extern s32 D_L01_001DFBC0_0044FCD0;
__asm__(".extern D_L01_001DFBC0_0044FCD0, 16");
extern u8 *moby_array_base_veldin_us __attribute__((section(".sdata")));
extern void moby_colour_pulse_update_us(void *, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_us(void *);
extern f32 moby_hit_damage_us(void *, void *);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern void item_damage_tally_add(void *, f32, s32);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 moby_start_hit_reaction_us(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_knockback_update(void *, void *);
extern void func_003BF4F8(void *, void *);
extern void func_L01_0044FB80_0044FCD0(struct Moby *, struct ClassL01_0044fcd0Record *);
extern s32 enemy_ground_material_is_lethal(s32, struct ClassL01_0044fcd0Record *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2F];
    /* 0x2F */ u8 unk_2F;
} EnemyTakeHitOther;


/* Takes a hit from the damage queue for an enemy: counts its health down and starts its reaction.
   Returns whether it was hit. */
s32 enemy_take_hit_us(struct Moby *object, struct ClassL01_0044fcd0Record *state, s32 special, s32 flag, s32 delayed) {
    f32 vector[4] __attribute__((aligned(16)));
    struct ClassL01_0044fcd0Health *health;
 u8 *callback;
 struct MobyHit *hit;
    f32 original, damage;
    s32 result = 0;
    s32 timeout;
    s32 fatal;
    s32 apply;

    if (!(object->mode_flags & 0x20)) return 0;
    health = ((struct EnemyRecordGroundMaterialVars2 *)object->pvar)->health;
    callback = ((struct EnemyRecordGroundMaterialVars2 *)object->pvar)->callback;
    if (!state || !health) return 0;
    moby_colour_pulse_update_us(object, state);
    func_L01_0044FB80_0044FCD0(object, state);
    original = 0.0f;
    hit = damage_queue_get(object, flag ? 1 : 0x10000, 0);
    if (!timer_tick_short_us(health->unk_06)) hit = 0;
    timer_tick_us(&state->timer);
    fatal = 0;
    if (hit) {
        original = hit->damage;
        if (hit->unk_28 == 0xA) fatal = 1;
        if (fatal && object->oclass == 0x1B39 && health->damage <= 0.0f) fatal = 0;
        if (state->same_class_scale != 0.0f && (u8 *)hit->attacker && object->oclass == hit->attacker->oclass)
            hit->damage *= state->same_class_scale;
        if (special) hit->damage *= state->special_scale;
    }
    damage = moby_hit_damage_us(object, hit);
    object->hit = 255;
    if (enemy_ground_material_is_lethal(object, state) || object->position.z < state->minimum_height) {
        damage = health->damage;
        hit = 0;
    }
    if (!fatal) health->damage -= damage;
    if ((weapon_table_l01_us + item_weapon_rows_us[0x37])->level && hit) {
        struct Moby *attacker = hit->attacker;
        if (attacker && (attacker->mode_flags & 0x20) && (u8 *)attacker->pvar) {
            EnemyTakeHitOther *other = ((struct EnemyRecordGroundMaterialVars2 *)attacker->pvar)->health;
            if (other && other->unk_2F && health->damage <= health->unk_04 * 0.75f) health->unk_2F = 1;
        }
    }
    if (callback) moby_bangles_break_by_health_us(object, callback, health);
    if (damage == 0.0f) return 0;
    item_damage_tally_add(object, damage, health->unk_17);
    state->attacker = -1;
    if (hit && (u8 *)hit->attacker) state->attacker = ((u8 *)hit->attacker - moby_array_base_veldin_us) >> 8;
    if (damage * (weapon_table_l01_us + item_weapon_rows_us[health->unk_17])->shots_per_second >= health->unk_04 * state->light_hit_share) timeout = 90;
    else timeout = 300;
    /* FAKEMATCH: empty asm barrier; without the 50 Hz division the cse copies of *(f32 *)&state->light_hit_share and *(f32 *)&health->damage swap $f3/$f4, this one insn of live length restores retail's order */
    __asm__ volatile("");
    if (!state->no_flinch && abs_asm(D_L01_001DFBC0_0044FCD0 - state->last_hit_frame) > timeout) {
        if (damage < health->unk_04 * state->light_hit_share) damage = health->unk_04 * state->light_hit_share;
    }
    if (fatal) {
        result = 3;
    } else {
        if (health->damage <= 0.0f) result = 4;
        else if (damage >= health->unk_04 * state->heavy_hit_share) result = 3;
        else if (damage >= health->unk_04 * state->light_hit_share) result = 2;
        else if (damage != 0.0f && !state->no_flinch && hit && (u8 *)hit->attacker && hit->attacker->oclass == 0x47) result = 2;
        else if (original != 0.0f) result = 1;
        if (health->damage <= 0.0f && object->oclass == 0x19DB) result = 5;
        if (hit && (u8 *)hit->attacker && hit->attacker->oclass == 0x1843 && !state->unk_B8) {
            if (health->damage <= 0.0f) result = 4;
            else result = 2;
        }
        if (special && (u32)(result - 1) <= 2) result = 6;
    }
    if (result >= 2 && hit && health->unk_17 == 9) {
        damage = moby_vec_horizontal_length(object, &hit->momentum, 0);
        vec_sub_ab(&hit->momentum, &object->position, hero_position_us);
        moby_vec_set_horizontal_length(object, &hit->momentum, &hit->momentum, 0, damage);
    }
    if (!result || (state->flags & 3)) return 0;
    if (object->behavior == state->substate && result < 4) {
        if (state->ignores_repeats) return 0;
        if (state->mode < 2) return 0;
    }
    if (hit && (hit->pushed & 1)) {
        *(vu0_q *)vector = *(vu0_q *)&hit->momentum;
    } else {
        vec_scale_us(vector, object->matrix, -1.0f);
        vector[2] = 1.0f;
        vector[3] = 5627.925f;
    }
    apply = 1;
    if (state->guard_flags & 1) {
        if ((state->state == 255 || object->state == state->state) &&
            (state->substate == 255 || object->behavior == state->substate)) {
            if (result != 4) apply = 0;
        }
    }
    if ((state->timer || delayed) && !(health->damage <= 0.0f)) goto rejected;
    if (apply) {
        if (moby_start_hit_reaction_us(object, state, vector, result, -1)) {
            state->last_hit_frame = D_L01_001DFBC0_0044FCD0;
            if (state->substate != 255 && state->substate != 0) {
                moby_set_state(object, state->state, state->substate);
            } else if (state->state != 255 && state->state != 0) {
                moby_set_state(object, state->state, -1);
            }
            state->mode = 0;
            enemy_knockback_update(object, state);
        }
    } else {
    rejected:
        state->unk_07 = 255;
        func_003BF4F8(object, state);
    }
    return result;
}
#undef F
#undef I
#undef P
#undef H
#undef UH
#undef U
/* localdecomp:end func_L01_0044FCD0 */
