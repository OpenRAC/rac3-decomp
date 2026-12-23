#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00638DF0 */
typedef struct {
    u8 pad0[12];
    s16 h12;
    u8 pad1[33 - 14];
    s8 b33;
    u8 pad2[128 - 34];
} StandFireWeaponRow;
typedef struct {
    s32 pad0[13];
    s32 (*fn34)(void *, s32, s32, s32, s32);
} StandFireHeroVtable;
extern StandFireWeaponRow mp_weapon_table[];
extern void hero_fire_anim_stop_mp(u8 *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void vec_clamp_length(void *, f32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);

/* Under the flags at +0x1A05..+0x1A08, checks the held weapon: if it changed, calls
   `hero_fire_anim_stop_mp`; once the hero has faced his move angle for 5 frames, enters state 0, slows
   him and plays the weapon's sequence (upgraded weapons use their upgraded table row). Returns 1
   when it started. */
s32 hero_stand_fire_anim_start_mp(u8 *ratchet) {
    s32 weapon;
    s32 sequence;
    StandFireWeaponRow *entry;

    if (ratchet[0x1A07] != 0 && ratchet[0x1A05] != 0 && ratchet[0x1A08] == 0) {
        weapon = -1;
        if (*(s32 *)(ratchet + 0x474) == 2) weapon = *(s32 *)(ratchet + 0x478);
        if (weapon != *(s32 *)(ratchet + 0x244C)) {
            hero_fire_anim_stop_mp(ratchet);
        } else if (*(s32 *)(ratchet + 0x3FC) >= 5) {
            if (hero_weapon_upgraded_mp(ratchet, weapon)) {
                entry = &mp_weapon_table[mp_weapon_table[weapon].b33];
            } else {
                entry = &mp_weapon_table[weapon];
            }
            sequence = entry->h12;
            if (((StandFireHeroVtable *)*(void **)(ratchet + 0x14))->fn34(ratchet, 0, 0, 0, 1) != 0) {
                vec_clamp_length(ratchet + 0x190, 0.030000001f);
                if (*(f32 *)(ratchet + 0xFB4) > 0.030000001f) *(f32 *)(ratchet + 0xFB4) = 0.030000001f;
                hero_anim_set_mp(ratchet, sequence, 0, 0, 9.0f);
                if (*(s32 *)(ratchet + 0x748) != 0) *(s32 *)(ratchet + 0x754) = 1;
                *(s32 *)(ratchet + 0x2448) = sequence;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00638DF0 */

/* localdecomp:start func_L39_00638F50 */
typedef int u128_t __attribute__((mode(TI)));
typedef union GroundAheadPoint {
    u128_t q;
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
s32 hero_ground_ahead_mp(u8 *ratchet) {
    GroundAheadPoint probe_top;
    GroundAheadPoint probe_bottom;
    f32 height_diff;

    if (ratchet[0x1A06] == 2) {
        return 0;
    }
    if (*(f32 *)(ratchet + 0x1A4) < *(f32 *)(ratchet + 0x1F4) / 17.0f) {
        return 0;
    }
    if (angle_between(fast_atan2(*(f32 *)(ratchet + 0x140), *(f32 *)(ratchet + 0x144)), *(f32 *)(ratchet + 0xB8)) > 0.5235988f) {
        return 0;
    }
    probe_top.q = *(u128_t *)(ratchet + 0xA0);
    probe_top.f[0] += fast_cos(*(f32 *)(ratchet + 0xB8)) * (*(f32 *)(ratchet + 0x1F4) * 0.75f);
    probe_top.f[1] += fast_sin(*(f32 *)(ratchet + 0xB8)) * (*(f32 *)(ratchet + 0x1F4) * 0.75f);
    probe_bottom.q = probe_top.q;
    probe_top.f[2] += 0.47f;
    probe_bottom.f[2] -= 1.0f;
    if (coll_line(&probe_top, &probe_bottom, 2, *(void **)(ratchet + 0x2524), 0) == 0) {
        return 0;
    }
    height_diff = coll_hit_point_mp.f[2] - *(f32 *)(ratchet + 0xA8);
    if (height_diff < 0.37f && -1.0f < height_diff) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00638F50 */

/* localdecomp:start func_L39_006390D0 */
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);

/* Turns the pending tilt and shake values (+0x290..+0x2A4) into joint angle targets when any is
   large enough, clamping the two arm angles; also sets a few small spring values when a second
   item is worn or item 6 or 12 is in hand. The purpose of the values is probably weapon recoil. */
void hero_offset_joint_targets_mp(u8 *ratchet) {
    f32 a;
    f32 b;

    if (*(s32 *)(ratchet + 0x4A0) != 0) {
        *(f32 *)(ratchet + 0xACC) = 0.01f;
        *(f32 *)(ratchet + 0xB7C) = 0.01f;
    }
    if ((*(unsigned long *)(ratchet + 0x1A08) & 0xFFFF000000UL) == 0) {
        s32 t = -1;
        s32 r;

        if (*(s32 *)(ratchet + 0x474) == 2) {
            t = *(s32 *)(ratchet + 0x478);
        }
        if (t == 6 || t == 0xC) {
            r = 1;
        } else {
            r = 0;
        }
        if (r) {
            *(f32 *)(ratchet + 0xF9C) = 0.1f;
        }
    }
    if (__builtin_fabsf(*(f32 *)(ratchet + 0x290)) > 0.015f || __builtin_fabsf(*(f32 *)(ratchet + 0x294)) > 0.015f ||
        __builtin_fabsf(*(f32 *)(ratchet + 0x298)) > 0.017453292f || __builtin_fabsf(*(f32 *)(ratchet + 0x29C)) > 0.017453292f ||
        __builtin_fabsf(*(f32 *)(ratchet + 0x2A0)) > 0.017453292f || __builtin_fabsf(*(f32 *)(ratchet + 0x2A4)) > 0.017453292f) {
        if (*(s16 *)(ratchet + 0x2D8) != 1) {
            *(f32 *)(ratchet + 0xA84) = -*(f32 *)(ratchet + 0x298);
            *(f32 *)(ratchet + 0xB34) = -*(f32 *)(ratchet + 0x29C);
            a = fast_atan2(0.2f, *(f32 *)(ratchet + 0x290)) * 1.2f;
            b = -fast_atan2(0.2f, *(f32 *)(ratchet + 0x294)) * 1.2f;
            if (a > 0.7853982f) {
                a = 0.7853982f;
            }
            if (a < -0.17453292f) {
                a = -0.17453292f;
            }
            if (b > 0.17453292f) {
                b = 0.17453292f;
            }
            if (b < -0.7853982f) {
                b = -0.7853982f;
            }
            *(f32 *)(ratchet + 0xBE0) = a;
            *(f32 *)(ratchet + 0xC90) = b;
            *(f32 *)(ratchet + 0xA80) = -angle_sub(*(f32 *)(ratchet + 0x2A0), -a);
            *(f32 *)(ratchet + 0xB30) = -angle_sub(*(f32 *)(ratchet + 0x2A4), -b);
        }
    }
}
/* localdecomp:end func_L39_006390D0 */
