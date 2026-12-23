#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00315A60 (src/levels/shared/L01_00314158.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00315638 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_315A60;
typedef int s128_315A60 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x4C];
    f32 f4C;
    u8 pad50[0xF0 - 0x50];
} Tbl_315A60;
typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0x4C - 2];
    f32 f4C;
    u8 pad50[0xF0 - 0x50];
} PlasmaCoilWeaponRow;
typedef struct {
    f32 f0;
    s32 w4, w8, wC;
    f32 f10;
    f32 f14;
    u8 pad18[0x20 - 0x18];
    u8 pad20[0x14];
    f32 f34;
    u8 pad38[4];
    f32 f3C;
} PlasmaCoilVars;
typedef struct {
    u8 pad0[0x6F0];
    u8 a6F0[0xBD8 - 0x6F0];
    s32 wBD8;
    u8 padBDC[0x1210 - 0xBDC];
    s32 w1210;
    u8 pad1214[0x1220 - 0x1214];
    s32 w1220;
    u8 pad1224[0x1430 - 0x1224];
    s32 w1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 w16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 w16D4;
    s32 w16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *p25C0;
    s32 w25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 b25ED;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 w28BC;
} PlasmaCoilHero;
typedef struct {
    u8 pad0[0x1A0];
    s32 w1A0;
    s32 w1A4;
} PlasmaCoilPad;
typedef struct {
    f32 angle0[3], speed0[3], scale0[3];
    f32 angle1[3], speed1[3], scale1[3];
    f32 padding[2];
    s128_315A60 output0, output1;
    u8 tail[16];
} PlasmaArcOscillator;
extern u8 plasma_coil_weapon_row_us[];
extern u8 item_flags_us[];
extern PlasmaCoilWeaponRow weapon_table_l01_us[];
extern PlasmaCoilHero hero_us;
extern PlasmaCoilPad *hero_pad_us;
typedef struct { s32 mode; u8 pad[0x18]; f32 time; } PlasmaBeamControl;
extern PlasmaBeamControl D_L01_001E17D0_00315638 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E17D0_00315638, 32");
extern vu0_v4 D_L01_001E2A40_00315638;
extern V_315A60 camera_forward_us;
extern u8 *ball_touched_mobys_us[];
extern PlasmaArcOscillator plasma_coil_arc_oscillators_us[4];
extern s32 plasma_sparkle_size_max;
__asm__(".extern D_L01_001DC7D8, 4");
extern f32 D_L01_001DC7DC_00315638;
__asm__(".extern D_L01_001DC7DC_00315638, 4");
extern f32 plasma_coil_discharge_rate_us;
__asm__(".extern D_L01_001DC7E0, 4");
extern f32 plasma_coil_idle_charge_us;
__asm__(".extern D_L01_001DC7E4, 4");
extern f32 plasma_coil_warmup_rate_us;
__asm__(".extern D_L01_001DC7E8, 4");
extern f32 plasma_coil_fire_charge_us;
__asm__(".extern D_L01_001DC7EC, 4");
extern s32 plasma_coil_charge_state_us;
__asm__(".extern D_L01_001DC7F0, 4");
extern void *plasma_coil_last_shot_us;
__asm__(".extern D_L01_001DC7F4, 4");
extern s32 D_L01_001DC7F8_00315638;
__asm__(".extern D_L01_001DC7F8_00315638, 4");
extern void func_003BE4F0(void *, s32, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern s32 entity_slot_data(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern void coil_balls_reset(void);
extern void func_L01_004FC518_00315638(s32, s32);
extern s32 func_00388398(void *);
extern s32 crosshair_colour_us(f32, f32);
extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003BDA38(void *, s32, void *);
extern void aim_at_target(u8 *, void *, void *, f32);
extern u8 *gun_target_from_hero(void *, s32, f32, f32, f32, f32, f32);
extern s32 ammo_get(s32);
extern f32 func_003887C8(void *, void *);
extern f32 *func_0037E0B8(u8 *);
extern void func_003BFC18(void *, void *, s32);
extern void func_003886E8(f32 *, f32 *, f32);
extern void func_00388830(f32 *, f32 *, f32);
extern s32 timer_tick_seconds(void *);
extern s32 coil_balls_at_limit(void);
extern s32 ammo_use(s32, s32);
extern void func_0039FE80(s32, s32, void *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void moby_gravity_up(void *, void *, s32);
extern void *coil_ball_spawn_us(void *, s32, void *, void *);
extern void draw_callback_add(void (*)(u8 *), u8 *);
extern void plasma_coil_gun_draw_us(u8 *);
extern f32 func_003893C8(f32, f32);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);


/* rac3's charged beam weapon update: rac2's PAL charged_l00_beam_weapon_update_pal
 * (rac2 src/pal/levels/shared/L00_003A44FC-eye.c) with rac3's hero target pick, the target
 * marker and the moby scan for the beam's aim. */
void plasma_coil_update_us(u8 *obj) {
    V_315A60 velocity, origin, aim, tmp, pos;
    u8 query[16];
    PlasmaCoilWeaponRow *weapon;
    f32 speed;
    PlasmaCoilVars *state;
    u8 *target;

    weapon = &weapon_table_l01_us[plasma_coil_weapon_row_us[0]];
    speed = weapon->f4C * 0.0166666675f;
    state = *(PlasmaCoilVars **)(obj + 0x68);
    if (weapon->b1 >= 2) {
        item_flags_us[0x10] |= 0x20;
    }
    switch (obj[0x20]) {
    case 0: {
        s32 i, handle;
        if (obj[0x43] != 0 || (obj[0x60] & 2) != 0) {
            func_003BE4F0(obj, 1, 0, 0);
        }
        joint_layer_hook(obj, 0, (u8 *)state + 0x20);
        state->wC = -1;
        state->f0 = 0.36666667f;
        state->f10 = 0;
        state->f14 = 0;
        obj[0x20] = 1;
        D_L01_001E17D0_00315638.time = -1.0f;
        plasma_coil_charge_state_us = 0;
        plasma_sparkle_size_max = 0;
        handle = AcquireEntitySlot(obj, 0, query);
        state->w4 = handle;
        state->w8 = entity_slot_data(*(s16 *)(obj + 0xAA), handle);
        for (i = 0; i < 4; i++) {
            PlasmaArcOscillator *entry = &plasma_coil_arc_oscillators_us[i];
            entry->angle0[0] = 0.0f; entry->angle0[1] = 0.0f; entry->angle0[2] = 0.0f;
            entry->speed0[0] = rand_range_signed(0.05f, 0.3f);
            entry->speed0[1] = rand_range_signed(0.05f, 0.3f);
            entry->speed0[2] = rand_range_signed(0.05f, 0.3f);
            entry->scale0[0] = func_0037E250(0.25f, 0.75f);
            entry->scale0[1] = func_0037E250(0.25f, 0.75f);
            entry->scale0[2] = func_0037E250(0.25f, 0.75f);
            entry->angle1[0] = 0.0f; entry->angle1[1] = 0.0f; entry->angle1[2] = 0.0f;
            entry->speed1[0] = rand_range_signed(0.05f, 0.3f);
            entry->speed1[1] = rand_range_signed(0.05f, 0.3f);
            entry->speed1[2] = rand_range_signed(0.05f, 0.3f);
            entry->scale1[0] = func_0037E250(0.25f, 0.75f);
            entry->scale1[1] = func_0037E250(0.25f, 0.75f);
            entry->scale1[2] = func_0037E250(0.25f, 0.75f);
            qzero(&plasma_coil_arc_oscillators_us[i].output0);
            qzero(&plasma_coil_arc_oscillators_us[i].output1);
        }
        coil_balls_reset();
        return;
    }
    case 1: {
        s32 ready;
        D_L01_001E17D0_00315638.time = -1.0f;
        if (hero_us.w1430 != 0) {
            hero_us.wBD8 = hero_us.w1430;
        }
        if (plasma_sparkle_size_max == 0) {
            plasma_sparkle_size_max = 1;
        }
        if (hero_us.w25C4 == 1) {
            func_L01_004FC518_00315638(0x1D, 1);
        }
        ready = 1;
        if (hero_us.w25C4 == 0x1D || hero_us.w16B0 != 0) {
            if (func_00388398(&hero_us.w28BC) == 0) {
                ready = 0;
            }
            reticle_marker_add(0, obj, crosshair_colour_us(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            hero_us.w16D4 = 0;
            hero_us.w16D8 = 0;
            hero_us.w28BC = 0x28;
        }
        func_003BDA38(obj, 0, &origin);
        if (hero_us.wBD8 != 0) {
            aim_at_target((u8 *)hero_us.wBD8, &origin, &velocity, speed);
            target = (u8 *)hero_us.wBD8;
        } else {
            target = gun_target_from_hero(hero_us.a6F0, 0, 0.17453292f, 0.17453292f, 20.0f, 0.7853982f, 0.7853982f);
        }
        if (state->f0 == 0.0f && target != 0 && ammo_get(-1) != 0) {
            f32 *sub;
            u8 *at = target + 0x10;
            f32 d;
            aim = *(V_315A60 *)at;
            sub = func_0037E0B8(target);
            if (sub != 0) {
                func_003BFC18(at, &tmp, 1);
                func_003886E8(&tmp.x, &tmp.x, sub[4]);
                vec_add_ab(&aim, &tmp, at);
            }
            d = func_003887C8(&D_L01_001E2A40_00315638, &aim);
            reticle_marker_add(0, obj, (s32)0xFF0FFF0F, &aim, 0x26, -1, 4,
                              fabs_asm(0.9f - d / 150.0f * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (timer_tick_seconds(state) != 0 && hero_us.b25ED == 0 && (hero_pad_us->w1A0 & hero_us.w1210) != 0
            && ready != 0 && coil_balls_at_limit() == 0 && hero_us.w1220 > 22) {
            if (ammo_use(-1, 1) != 0) {
                D_L01_001E17D0_00315638.mode = 1;
                func_0039FE80(2, 0, obj);
                switch (plasma_coil_charge_state_us) {
                case 0:
                    plasma_coil_charge_state_us = 1;
                    state->f10 = plasma_coil_idle_charge_us;
                    state->f0 = 0.5f;
                    break;
                case 2:
                    plasma_coil_charge_state_us = 1;
                    state->f0 = 0.5f;
                    break;
                }
            } else if ((hero_pad_us->w1A4 & hero_us.w1210) != 0 || D_L01_001E17D0_00315638.mode == 1) {
                func_0039FE80(7, 0, obj);
                D_L01_001E17D0_00315638.mode = 0;
            }
        }
        switch (plasma_coil_charge_state_us) {
        case 0: {
            f32 charge = state->f10;
            f32 minimum = plasma_coil_idle_charge_us;
            if (charge < minimum) {
                f32 next = charge + plasma_coil_warmup_rate_us;
                state->f10 = next;
                if (next > minimum) {
                    state->f10 = minimum;
                }
            }
            break;
        }
        case 1: {
            f32 charge = state->f10 + D_L01_001DC7DC_00315638;
            f32 limit = plasma_coil_fire_charge_us;
            state->f10 = charge;
            if (charge > limit) {
                s32 i, n;
                func_003BDA38(obj, 0, &aim);
                if (hero_us.h2874 == 1) {
                    func_00388830(&velocity.x, (f32 *)(obj + 0xD0), -speed);
                } else if (hero_us.w16B0 == 1) {
                    func_00388830(&velocity.x, &camera_forward_us.x, speed);
                } else {
                    func_00388830(&velocity.x, (f32 *)hero_us.a6F0, speed);
                }
                n = func_003CF790(&aim, 0, obj, 0, 1.0f);
                for (i = 0; i < n; i++) {
                    u8 *m = ball_touched_mobys_us[i];
                    f32 *sub = func_0037E0B8(m);
                    if (m == hero_us.p25C0) {
                        continue;
                    }
                    if ((*(u16 *)(m + 0x34) & 0x1000) == 0) {
                        continue;
                    }
                    if (*(s16 *)(m + 0xAA) == 0xC87 || *(s16 *)(m + 0xAA) == 0xECC) {
                        continue;
                    }
                    pos = *(V_315A60 *)(m + 0x10);
                    if (sub != 0) {
                        moby_gravity_up(m, &tmp, 1);
                        func_003886E8(&tmp.x, &tmp.x, sub[4]);
                        vec_add_ab(&pos, &tmp, &pos);
                    }
                    vec_sub_ab(&velocity, &pos, &aim);
                    func_00388830(&velocity.x, &velocity.x, speed);
                    break;
                }
                if (target != 0) {
                    f32 *sub;
                    u8 *at = target + 0x10;
                    tmp = *(V_315A60 *)at;
                    sub = func_0037E0B8(target);
                    if (sub != 0) {
                        func_003BFC18(at, &pos, 1);
                        func_003886E8(&pos.x, &pos.x, sub[4]);
                        vec_add_ba(&tmp, &pos, at);
                    }
                    vec_sub_ab(&velocity, &tmp, &aim);
                    func_00388830(&velocity.x, &velocity.x, speed);
                }
                plasma_coil_last_shot_us = coil_ball_spawn_us(obj, state->w4, &aim, &velocity);
                if (plasma_coil_last_shot_us != 0) {
                    *(u8 **)((u8 *)plasma_coil_last_shot_us + 0xB8) = obj;
                }
                D_L01_001DC7F8_00315638 = 0x32;
                plasma_coil_charge_state_us = 2;
            }
            break;
        }
        case 2: {
            f32 charge = state->f10 - plasma_coil_discharge_rate_us;
            f32 minimum = plasma_coil_idle_charge_us;
            state->f10 = charge;
            if (charge <= minimum) {
                state->f10 = minimum;
                plasma_coil_charge_state_us = 0;
            }
        }
        }
        if (obj[0x31] != 0) {
            draw_callback_add(plasma_coil_gun_draw_us, obj);
        }
        state->f14 = func_003893C8(state->f14, state->f10 * 0.314159274f);
        state->f34 = func_00388978(state->f14 * 0.5f);
        state->f3C = func_00388960(state->f14 * 0.5f);
    }
    }
}
/* localdecomp:end func_L01_00315638 */
