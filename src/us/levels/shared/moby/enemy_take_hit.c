#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_0044FCD0: the hit timeout (90 or 300 frames) is compared as is, without the 50 Hz rescale (timeout * 5 + 2) / 6. */
/* localdecomp:start func_L01_0044FCD0 */
/* Applies a hit to an object: subtracts the damage from its health, grades the hit and starts the
 * hit reaction. rac2's moby_apply_damage_to_object_pal (src/pal/game/002B1A50-cc-g8.c) plus rac3's
 * extras (the 0xA hit type, the 0x1B39/0x19DB/0x1843 special cases, the record 0x37 check,
 * `item_damage_tally_add`, the 0xB4/0xBC/delayed gate). */
typedef struct { u8 pad0; u8 active; u8 pad2[0x4E]; f32 scale; u8 pad54[0x9C]; } HitWeaponEntry;

extern u8 item_weapon_rows_us[];
extern HitWeaponEntry weapon_table_l01_us[];
extern u8 hero_position_us[];
extern s32 D_L01_001DFBC0_0044FCD0;
extern s32 D_L01_001DFBC0_0044FCD0;
__asm__(".extern D_L01_001DFBC0_0044FCD0, 16");
extern u8 *moby_array_base_veldin_us __attribute__((section(".sdata")));
extern void moby_colour_pulse_update_us(void *, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 func_003883C8(void *);
extern s32 func_00388398(void *);
extern f32 moby_hit_damage_us(void *, void *);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern void item_damage_tally_add(void *, f32, s32);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_003C0188(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_knockback_update(void *, void *);
extern void func_003BF4F8(void *, void *);
extern void func_L01_0044FB80_0044FCD0(u8 *, u8 *);
extern s32 enemy_ground_material_is_lethal(s32, u8 *);

#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define I(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define P(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U(p, o) (*(u8 *)((u8 *)(p) + (o)))

s32 func_L01_0044FCD0(u8 *object, u8 *state, s32 special, s32 flag, s32 delayed) {
    f32 vector[4] __attribute__((aligned(16)));
    u8 *health, *callback, *hit;
    f32 original, damage;
    s32 result = 0;
    s32 timeout;
    s32 fatal;
    s32 apply;

    if (!(UH(object, 0x34) & 0x20)) return 0;
    health = P(P(object, 0x68), 0);
    callback = P(P(object, 0x68), 0x20);
    if (!state || !health) return 0;
    moby_colour_pulse_update_us(object, state);
    func_L01_0044FB80_0044FCD0(object, state);
    original = 0.0f;
    hit = damage_queue_get(object, flag ? 1 : 0x10000, 0);
    if (!func_003883C8(health + 6)) hit = 0;
    func_00388398(state + 0xBC);
    fatal = 0;
    if (hit) {
        original = F(hit, 0x2C);
        if (U(hit, 0x28) == 0xA) fatal = 1;
        if (fatal && H(object, 0xAA) == 0x1B39 && F(health, 0) <= 0.0f) fatal = 0;
        if (F(state, 0xA8) != 0.0f && P(hit, 0x20) && H(object, 0xAA) == H(P(hit, 0x20), 0xAA))
            F(hit, 0x2C) *= F(state, 0xA8);
        if (special) F(hit, 0x2C) *= F(state, 0xAC);
    }
    damage = moby_hit_damage_us(object, hit);
    U(object, 0xA8) = 255;
    if (enemy_ground_material_is_lethal((s32)object, state) || F(object, 0x18) < F(state, 0x40)) {
        damage = F(health, 0);
        hit = 0;
    }
    if (!fatal) F(health, 0) -= damage;
    if ((weapon_table_l01_us + item_weapon_rows_us[0x37])->active && hit) {
        u8 *attacker = P(hit, 0x20);
        if (attacker && (UH(attacker, 0x34) & 0x20) && P(attacker, 0x68)) {
            u8 *other = P(P(attacker, 0x68), 0);
            if (other && U(other, 0x2F) && F(health, 0) <= H(health, 4) * 0.75f) U(health, 0x2F) = 1;
        }
    }
    if (callback) moby_bangles_break_by_health_us(object, callback, health);
    if (damage == 0.0f) return 0;
    item_damage_tally_add(object, damage, U(health, 0x17));
    H(state, 0x70) = -1;
    if (hit && P(hit, 0x20)) H(state, 0x70) = (P(hit, 0x20) - moby_array_base_veldin_us) >> 8;
    if (damage * (weapon_table_l01_us + item_weapon_rows_us[U(health, 0x17)])->scale >= H(health, 4) * F(state, 0x58)) timeout = 90;
    else timeout = 300;
    /* FAKEMATCH: empty asm barrier; without the 50 Hz division the cse copies of F(state, 0x58) and F(health, 0) swap $f3/$f4, this one insn of live length restores retail's order */
    __asm__ volatile("");
    if (!U(state, 0x77) && abs_asm(D_L01_001DFBC0_0044FCD0 - I(state, 0x44)) > timeout) {
        if (damage < H(health, 4) * F(state, 0x58)) damage = H(health, 4) * F(state, 0x58);
    }
    if (fatal) {
        result = 3;
    } else {
        if (F(health, 0) <= 0.0f) result = 4;
        else if (damage >= H(health, 4) * F(state, 0x5C)) result = 3;
        else if (damage >= H(health, 4) * F(state, 0x58)) result = 2;
        else if (damage != 0.0f && !U(state, 0x77) && hit && P(hit, 0x20) && H(P(hit, 0x20), 0xAA) == 0x47) result = 2;
        else if (original != 0.0f) result = 1;
        if (F(health, 0) <= 0.0f && H(object, 0xAA) == 0x19DB) result = 5;
        if (hit && P(hit, 0x20) && H(P(hit, 0x20), 0xAA) == 0x1843 && !I(state, 0xB8)) {
            if (F(health, 0) <= 0.0f) result = 4;
            else result = 2;
        }
        if (special && (u32)(result - 1) <= 2) result = 6;
    }
    if (result >= 2 && hit && U(health, 0x17) == 9) {
        damage = moby_vec_horizontal_length(object, hit + 0x10, 0);
        vec_sub_ab(hit + 0x10, object + 0x10, hero_position_us);
        moby_vec_set_horizontal_length(object, hit + 0x10, hit + 0x10, 0, damage);
    }
    if (!result || (UH(state, 0x38) & 3)) return 0;
    if (U(object, 0x95) == U(state, 0x48) && result < 4) {
        if (U(state, 0x75)) return 0;
        if (U(state, 0x1A) < 2) return 0;
    }
    if (hit && (I(hit, 0x30) & 1)) {
        *(vu0_q *)vector = *(vu0_q *)(hit + 0x10);
    } else {
        func_003886E8(vector, object + 0xC0, -1.0f);
        vector[2] = 1.0f;
        vector[3] = 5627.925f;
    }
    apply = 1;
    if (I(state, 0xB4) & 1) {
        if ((U(state, 0x10) == 255 || U(object, 0x20) == U(state, 0x10)) &&
            (U(state, 0x48) == 255 || U(object, 0x95) == U(state, 0x48))) {
            if (result != 4) apply = 0;
        }
    }
    if ((I(state, 0xBC) || delayed) && !(F(health, 0) <= 0.0f)) goto rejected;
    if (apply) {
        if (func_003C0188(object, state, vector, result, -1)) {
            I(state, 0x44) = D_L01_001DFBC0_0044FCD0;
            if (U(state, 0x48) != 255 && U(state, 0x48) != 0) {
                moby_set_state(object, U(state, 0x10), U(state, 0x48));
            } else if (U(state, 0x10) != 255 && U(state, 0x10) != 0) {
                moby_set_state(object, U(state, 0x10), -1);
            }
            U(state, 0x1A) = 0;
            enemy_knockback_update(object, state);
        }
    } else {
    rejected:
        U(state, 7) = 255;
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
