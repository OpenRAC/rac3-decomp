#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_00359650 (src/levels/24_insomniac_museum/L24_00359248.c) */
#include "vu0.h"
extern u8 hero_position_us[];
extern f32 func_00388800(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);

/* localdecomp:start func_L24_00358600 */
typedef int Q_00359650 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x160]; f32 x160; f32 x164; } HoverEnemyTargetPvarsUs;
extern f32 D_L24_001DD630_00358600;
extern f32 D_L24_001DD62C_00358600;
extern f32 D_L24_001DD64C_00358600;
extern f32 D_L24_001DD648_00358600;
extern f32 D_L24_001DD5FC_00358600;
extern f32 D_L24_001DD614_00358600;
extern f32 hover_enemy_tilt_limit_inverse_us;
extern s32 hover_enemy_recover_delay_max_us;
extern s32 hover_enemy_mode_delay_max_us;
extern s32 hover_enemy_calm_delay_min_us;
extern s32 hover_enemy_attack_delay_min_us;
extern s32 hover_enemy_charge_time_us;
__asm__(".extern D_L24_001DD630_00358600, 4");
__asm__(".extern D_L24_001DD62C_00358600, 4");
__asm__(".extern D_L24_001DD64C_00358600, 4");
__asm__(".extern D_L24_001DD648_00358600, 4");
__asm__(".extern D_L24_001DD5FC_00358600, 4");
__asm__(".extern D_L24_001DD614_00358600, 4");
__asm__(".extern D_L24_001DD678, 4");
__asm__(".extern D_L24_001DD67C, 4");
__asm__(".extern D_L24_001DD680, 4");
__asm__(".extern D_L24_001DD684, 4");
__asm__(".extern D_L24_001DD688, 4");
__asm__(".extern D_L24_001DD68C, 4");
extern u8 museum_up_vector_us[] __attribute__((section(".sdata")));
extern void hover_enemy_end_charge(void *, s32);
extern void hover_enemy_try_change_mode(void *);
extern void hover_enemy_common_update(u8 *);
extern s32 hover_enemy_can_see_target(u8 *);
extern s32 func_003883C8(void *);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern s32 moby_substate_entered(void *);
extern s32 enemy_knockback_update(void *, void *);
extern void flying_enemy_report_killed(s32);
extern void death_list_add(void *, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 mover_step(void *, void *, void *, f32);
extern void mover_stop_and_fall(void *, void *);
extern void hover_enemy_enter_mode(void *, s32);
extern s32 pick_random_reachable_point(void *);
extern s32 museum_enemy_set_state_us(void *, s32, s32);
extern void hover_enemy_steer_by_anim_frame(void *, s32);
extern s32 hover_enemy_charge_step_us(void *);
extern f32 func_00388730(void *, void *);
extern f32 func_00388990(f32);
extern void start_five_frame_turn_us(void *, f32);
extern void func_00388830(void *, void *, f32);

void hover_enemy_update_us(u8 *obj)
{
    u8 *v = *(u8 **)(obj + 0x68);
    HoverEnemyTargetPvarsUs *sv = (HoverEnemyTargetPvarsUs *)v;
    s32 st;
    s32 r;
    f32 d[4] __attribute__((aligned(16)));
    f32 *o;

    hover_enemy_common_update(obj);
    st = obj[0x95];
    switch (st) {
    case 1:
        if (v[0x199] != 0 && v[0x198] != 2) {
            v[0x198] = 2;
            r = func_0037E208(0, hover_enemy_mode_delay_max_us);
            v[0x199] = 0;
            *(s16 *)(v + 0x194) = r;
        }
        if (hover_enemy_can_see_target(obj) != 0 && func_003883C8(v + 0x222) != 0 && v[0x198] != 2) {
            v[0x198] = 2;
            r = func_0037E208(0, hover_enemy_mode_delay_max_us);
            *(s16 *)(v + 0x194) = r;
        }
        break;
    case 2:
        if (moby_substate_entered(obj) != 0) {
            v[0x198] = 1;
            r = func_0037E208(0, hover_enemy_mode_delay_max_us);
            *(s16 *)(v + 0x194) = hover_enemy_calm_delay_min_us + r;
        }
        if (hover_enemy_can_see_target(obj) != 0 && func_003883C8(v + 0x226) != 0 && v[0x198] != 3) {
            v[0x198] = 3;
            r = func_0037E208(0, hover_enemy_mode_delay_max_us);
            *(s16 *)(v + 0x194) = r;
        }
        break;
    case 3:
        if (hover_enemy_can_see_target(obj) == 0 && v[0x198] != 2) {
            hover_enemy_end_charge(obj, 0);
            v[0x198] = 2;
            r = func_0037E208(0, hover_enemy_mode_delay_max_us);
            *(s16 *)(v + 0x194) = r;
        }
        break;
    case 4:
        if (moby_substate_entered(obj) != 0) {
            v[0x198] = st;
        }
        r = enemy_knockback_update(obj, v + 0x70);
        if (r & 1) {
            flying_enemy_report_killed((s32)obj);
            death_list_add(obj, 0, 0);
            return;
        }
        if (r & 2) {
            if (*(s16 *)(v + 0x144) == 1 && hover_enemy_can_see_target(obj) != 0) {
                v[0x198] = 3;
            } else {
                v[0x198] = 2;
            }
            r = func_0037E208(0, hover_enemy_recover_delay_max_us);
            *(s16 *)(v + 0x194) = r;
        }
        break;
    }
    hover_enemy_try_change_mode(obj);
    switch (obj[0x20]) {
    case 1:
        if (anim_frame_reached_us(obj, 29.0f) != 0) {
            hover_enemy_enter_mode(obj, 1);
            return;
        }
        break;
    case 2:
        if (anim_frame_reached_us(obj, 89.0f) != 0) {
            hover_enemy_enter_mode(obj, 1);
            return;
        }
        break;
    case 3:
        if ((mover_step(v + 0x1C0, obj, v + 0x160, -9999999827968.0f) & 0xA) != 0) {
            *(Q_00359650 *)(v + 0x160) = *(Q_00359650 *)(v + 0x150);
            sv->x160 += func_0037E250(-D_L24_001DD630_00358600, D_L24_001DD630_00358600);
            sv->x164 += func_0037E250(-D_L24_001DD630_00358600, D_L24_001DD630_00358600);
        }
        if (func_00388800(obj + 0x10, v + 0x160) < D_L24_001DD62C_00358600) {
            hover_enemy_enter_mode(obj, 1);
            return;
        }
        break;
    case 4:
        if ((mover_step(v + 0x1C0, obj, v + 0x160, -9999999827968.0f) & 0xA) != 0) {
            *(Q_00359650 *)(v + 0x160) = *(Q_00359650 *)(v + 0x150);
            sv->x160 += func_0037E250(-D_L24_001DD64C_00358600, D_L24_001DD64C_00358600);
            sv->x164 += func_0037E250(-D_L24_001DD64C_00358600, D_L24_001DD64C_00358600);
        }
        if (func_00388800(obj + 0x10, v + 0x160) < D_L24_001DD648_00358600) {
            hover_enemy_enter_mode(obj, 1);
            return;
        }
        break;
    case 5:
        if (anim_frame_reached_us(obj, 89.0f) != 0) {
            hover_enemy_enter_mode(obj, 2);
            return;
        }
        break;
    case 6:
        if (anim_frame_reached_us(obj, 23.0f) != 0) {
            mover_stop_and_fall(v + 0x1C0, obj);
            if (func_003883C8(v + 0x196) == 0) {
                return;
            }
            if (func_0037E1D8(2) != 0) {
                if (pick_random_reachable_point(obj) == 0) {
                    museum_enemy_set_state_us(obj, 4, 2);
                    return;
                }
                r = func_0037E208(0, hover_enemy_mode_delay_max_us);
                *(s16 *)(v + 0x196) = hover_enemy_attack_delay_min_us + r;
                break;
            }
            hover_enemy_enter_mode(obj, 2);
            return;
        }
        hover_enemy_steer_by_anim_frame(obj, (s32)(v + 0x160));
        return;
    case 7:
        if (moby_anim_frame_number(obj) < 8.0f || 23.0f <= moby_anim_frame_number(obj)) {
            *(Q_00359650 *)(v + 0x160) = *(Q_00359650 *)(v + 0x130);
            if (func_00388800(hero_position_us, obj + 0x10) < D_L24_001DD5FC_00358600) {
                museum_enemy_set_state_us(obj, 8, 3);
            }
        }
        hover_enemy_steer_by_anim_frame(obj, (s32)(v + 0x160));
        return;
    case 8:
        if (anim_frame_reached_us(obj, 25.0f) != 0) {
            vec_sub_ba(d, hero_position_us, obj + 0x10);
            d[2] = 0.0f;
            func_00388830(d, d, D_L24_001DD614_00358600);
            o = (f32 *)(v + 0x1B0);
            o[0] = d[0];
            o[1] = d[1];
            o[2] = d[2];
            vec_add_ab(v + 0x160, obj + 0x10, d);
            *(s16 *)(v + 0x196) = hover_enemy_charge_time_us;
            museum_enemy_set_state_us(obj, 9, 3);
        }
        mover_step(v + 0x1C0, obj, v + 0x130, -9999999827968.0f);
        return;
    case 9:
        if (func_003883C8(v + 0x196) == 0) {
            f32 q;
            f32 lim;
            if (hover_enemy_charge_step_us(obj) != 0) {
                return;
            }
            q = func_00388990(func_00388730(obj + 0xE0, museum_up_vector_us));
            lim = 1.0f / hover_enemy_tilt_limit_inverse_us;
            if (1.5707964f - q < lim) {
                start_five_frame_turn_us(obj, 1.5707964f - q);
                museum_enemy_set_state_us(obj, 0xB, 3);
                return;
            }
            start_five_frame_turn_us(obj, 1.5707964f - q);
            museum_enemy_set_state_us(obj, 0xB, 3);
            qzero(v + 0x1C0);
            return;
        }
        start_five_frame_turn_us(obj, 1.5707964f - func_00388990(func_00388730(obj + 0xE0, museum_up_vector_us)));
        museum_enemy_set_state_us(obj, 0xB, 3);
        mover_stop_and_fall(v + 0x1C0, obj);
        return;
    case 10:
    case 11: {
        s32 f = 0;
        if (*(s16 *)(v + 0x196) != 0) {
            f = 1;
            if (obj[0x42] == obj[0x43]) {
                if (6.5f < moby_anim_frame_number(obj)) {
                    hover_enemy_charge_step_us(obj);
                    if (func_003883C8(v + 0x196) != 0) {
                        *(u16 *)(obj + 0x34) = *(u16 *)(obj + 0x34) & 0xFEFF;
                    }
                }
            }
        }
        if (anim_frame_reached_us(obj, 29.0f) != 0) {
            museum_enemy_set_state_us(obj, 7, 3);
        }
        if (f != 0) {
            return;
        }
        mover_step(v + 0x1C0, obj, v + 0x130, -9999999827968.0f);
        return;
    }
    case 12:
        if (obj[0x60] & 2) {
            *(f32 *)(obj + 0x48) = 1.0f;
            if (obj[0x43] != 5) {
                func_003BE4F0(obj, 5, 0, 3);
            }
            moby_set_state(obj, 0xD, -1);
        }
        break;
    case 13:
    case 14:
        break;
    }
}
/* localdecomp:end func_L24_00358600 */
