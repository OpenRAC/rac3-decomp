#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_00638DF0 */
extern struct MpWeaponTable mp_weapon_table[];
extern void hero_fire_anim_stop_mp(struct MpHero *);
extern s32 hero_weapon_upgraded_mp(struct MpHero *, s32);
extern void vec_clamp_length(void *, f32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);

/*
 * Under the flags..+0x1A08, checks the held weapon: if it changed, calls `hero_fire_anim_stop_mp`;
 * once the hero has faced his move angle for 5 frames, enters state 0, slows him and plays the
 * weapon's sequence (upgraded weapons use their upgraded table row). Returns 1 when it started.
 */
s32 hero_stand_fire_anim_start_mp(struct MpHero *ratchet) {
    s32 weapon;
    s32 sequence;
    struct MpWeaponTable *entry;

    if (ratchet->firing != 0 && ratchet->unk_1A05 != 0 && ratchet->wading == 0) {
        weapon = -1;
        if (ratchet->unk_474 == 2) weapon = ratchet->item_in_hand;
        if (weapon != ratchet->unk_244C) {
            hero_fire_anim_stop_mp(ratchet);
        } else if (ratchet->unk_3FC >= 5) {
            if (hero_weapon_upgraded_mp(ratchet, weapon)) {
                entry = &mp_weapon_table[mp_weapon_table[weapon].mp_weapon_index2];
            } else {
                entry = &mp_weapon_table[weapon];
            }
            sequence = entry->unk_0C;
            if (((StandFireHeroVtable *)ratchet->vtable)->fn34(ratchet, 0, 0, 0, 1) != 0) {
                vec_clamp_length(&ratchet->momentum, 0.030000001f);
                if (ratchet->ground_speed > 0.030000001f) ratchet->ground_speed = 0.030000001f;
                hero_anim_set_mp(ratchet, sequence, 0, 0, 9.0f);
                if (ratchet->fire_layers != 0) ratchet->fire_layers_fade = 1;
                ratchet->unk_2448 = sequence;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00638DF0 */

/* localdecomp:start func_L39_00638F50 */
typedef union GroundAheadPoint {
    vu0_q q;
    f32 f[4];
} GroundAheadPoint;

extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern GroundAheadPoint coll_hit_point_mp;

/* Returns 1 if the moving hero faces the way he is going (within 30 degrees) and there is ground
   just ahead, less than 0.37 above and less than 1 below him. */
s32 hero_ground_ahead_mp(struct MpHero *ratchet) {
    GroundAheadPoint probe_top;
    GroundAheadPoint probe_bottom;
    f32 height_diff;

    if (ratchet->gravity_mode == 2) {
        return 0;
    }
    if (ratchet->flat_speed < ratchet->radius / 17.0f) {
        return 0;
    }
    if (angle_between(fast_atan2(ratchet->outside_push.x, ratchet->outside_push.y), ratchet->rotation.z) > 0.5235988f) {
        return 0;
    }
    probe_top.q = *(vu0_q *)&ratchet->position;
    probe_top.f[0] += fast_cos(ratchet->rotation.z) * (ratchet->radius * 0.75f);
    probe_top.f[1] += fast_sin(ratchet->rotation.z) * (ratchet->radius * 0.75f);
    probe_bottom.q = probe_top.q;
    probe_top.f[2] += 0.47f;
    probe_bottom.f[2] -= 1.0f;
    if (coll_line(&probe_top, &probe_bottom, 2, ratchet->body_moby, 0) == 0) {
        return 0;
    }
    height_diff = coll_hit_point_mp.f[2] - ratchet->position.z;
    if (height_diff < 0.37f && -1.0f < height_diff) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00638F50 */

/* localdecomp:start func_L39_006390D0 */
extern f32 angle_sub(f32, f32);

/* Turns the pending tilt and shake values (+0x290..+0x2A4) into joint angle targets when any is
   large enough, clamping the two arm angles; also sets a few small spring values when a second
   item is worn or item 6 or 12 is in hand. The purpose of the values is probably weapon recoil. */
void hero_offset_joint_targets_mp(struct MpHero *ratchet) {
    f32 a;
    f32 b;

    if (ratchet->item_moby_4A0 != 0) {
        ratchet->unk_ACC = 0.01f;
        ratchet->unk_B7C = 0.01f;
    }
    if ((*(unsigned long *)&ratchet->wading & 0xFFFF000000UL) == 0) {
        s32 t = -1;
        s32 r;

        if (ratchet->unk_474 == 2) {
            t = ratchet->item_in_hand;
        }
        if (t == 6 || t == 0xC) {
            r = 1;
        } else {
            r = 0;
        }
        if (r) {
            ratchet->unk_F9C = 0.1f;
        }
    }
    if (__builtin_fabsf(ratchet->foot_height_left) > 0.015f || __builtin_fabsf(ratchet->foot_height_right) > 0.015f ||
        __builtin_fabsf(ratchet->foot_pitch_left) > DEG_TO_RAD(1.0f) || __builtin_fabsf(ratchet->foot_pitch_right) > DEG_TO_RAD(1.0f) ||
        __builtin_fabsf(ratchet->foot_roll_left) > DEG_TO_RAD(1.0f) || __builtin_fabsf(ratchet->foot_roll_right) > DEG_TO_RAD(1.0f)) {
        if (ratchet->magnet_mode != 1) {
            ratchet->unk_A84 = -ratchet->foot_pitch_left;
            ratchet->unk_B34 = -ratchet->foot_pitch_right;
            a = fast_atan2(0.2f, ratchet->foot_height_left) * 1.2f;
            b = -fast_atan2(0.2f, ratchet->foot_height_right) * 1.2f;
            if (a > DEG_TO_RAD(45.0f)) {
                a = DEG_TO_RAD(45.0f);
            }
            if (a < -DEG_TO_RAD(10.0f)) {
                a = -DEG_TO_RAD(10.0f);
            }
            if (b > DEG_TO_RAD(10.0f)) {
                b = DEG_TO_RAD(10.0f);
            }
            if (b < -DEG_TO_RAD(45.0f)) {
                b = -DEG_TO_RAD(45.0f);
            }
            ratchet->unk_BE0 = a;
            ratchet->unk_C90 = b;
            ratchet->unk_A80 = -angle_sub(ratchet->foot_roll_left, -a);
            ratchet->unk_B30 = -angle_sub(ratchet->foot_roll_right, -b);
        }
    }
}
/* localdecomp:end func_L39_006390D0 */
