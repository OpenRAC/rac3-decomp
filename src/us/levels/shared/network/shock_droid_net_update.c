#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003F47B0 (src/levels/shared/L40_003F4638.c): 0.0418879 -> 0.0349066; 0.0100531 -> 0.00698132; 0.349066 -> 0.290888; 0.0048 -> 0.00333333; 0.008 -> 0.00555556 */
#include "vu0.h"
extern void shock_droid_net_update_us(u8 *m);

/* localdecomp:start func_L40_003F42F0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003F47B0;
typedef struct { u8 pad[0x88]; s32 arr[1]; } TeamCodeTable;
typedef struct { u8 pad0[0xD0]; u8 bD0; u8 padD1[0xB]; void *pDC; } MpSoundSlot;
extern struct { u8 pad[0x20C]; TeamCodeTable *p20C; } siege_match_state_us;
extern u8 D_L40_001FE1A0[];
extern f32 shock_droid_home_arrive_distance_us;
__asm__(".extern D_L40_0024708C, 4");
extern void moby_set_colour_packed(void *, s32);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern void shock_droid_update_prelude(u8 *);
extern f32 func_L39_005B25C8_003F42F0(void);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_003BE7F0(void *, s32, f32, s32);
extern s32 target_registry_add(s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32  angle_spring(void *, f32, f32, f32, f32, void *, s32);
extern f32 func_00389468(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388800(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern void func_003BDA38(void *, s32, void *);
extern void shock_bolt_spawn(void *, void *, s32, void *, s32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void   func_L39_005B69C0(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void shock_droid_hover_step(void *);
extern s32 func_003894A0(s32, s32, f32);
extern void draw_callback_add(void *, void *);
extern void shock_droid_draw_sprite();
extern void net_msg_send_destroy_us(void *);
extern void moby_guber_destroy_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);

void shock_droid_net_update_us(u8 *m) {
    u8 *v = *(u8 **)(m + 0x68);
    s32 *net = *(s32 **)(m + 0x90);
    s32 uid = *net;
    s32 t;
    s32 w;
    s32 w1;
    s32 c;
    f32 a7, a2, a3, a4;
    f32 d;
    f32 r;
    f32 k7, k2, k3, k4;
    u8 *home;
    V_003F47B0 tmp;
    V_003F47B0 tmp2;
    u8 *p4;

    t = siege_match_state_us.p20C->arr[*(s32 *)(v + 0x2AC)];
    net[6] = t;
    if (t == 0) {
        moby_set_colour_packed(m, 0xFF4F0000);
    } else if (t == 1) {
        moby_set_colour_packed(m, 0xFF00004F);
    }
    joint_layer_scale_by_flag(m, 2, v + 0x260, 3.6f);
    if (v[0x3E] == 2) {
        net_msg_send_destroy_us((void *)uid);
        moby_guber_destroy_us(m);
        moby_set_state(m, 0x25, -1);
        *(s32 *)(m + 0x98) = 0;
        *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(m, 1);
        return;
    }
    shock_droid_update_prelude(m);
    home = v + 0x2D0;
    tmp = *(V_003F47B0 *)(v + 0x2D0);
    switch (m[0x20]) {
    case 0:
        *(u16 *)(m + 0x34) |= 0x1000;
        *(f32 *)(v + 0x230) = 0.8f;
        *(f32 *)(v + 0x234) = func_L39_005B25C8_003F42F0();
        qzero(v + 0x2B0);
        *(f32 *)(v + 0x23C) = 0.0349065885f;
        *(f32 *)(v + 0x30) = *(f32 *)(v + 0x300);
        v[0x58] = 15;
        v[0x5A] = 9;
        *(f32 *)(v + 0x238) = 0.5f;
        if (m[0x43] != 0) {
            func_003BE4F0(m, 0, 0, 0);
        }
        m[0x20] = 1;
        *(V_003F47B0 *)(v + 0x1F0) = *(V_003F47B0 *)(m + 0x10);
        r = func_003BE7F0(m + 0x10, 0, 0.5f, 0);
        if (*(f32 *)(m + 0x18) - 10.0f < r) {
            *(f32 *)(v + 0x1F8) = func_003BE7F0(m + 0x10, 0, 0.5f, 0);
            *(s16 *)(v + 0x246) = 1;
        } else {
            *(f32 *)(v + 0x1F8) = *(f32 *)(m + 0x18);
            *(s16 *)(v + 0x246) = 0;
        }
        *(V_003F47B0 *)(v + 0x220) = *(V_003F47B0 *)(v + 0x1F0);
        v[0x39] = 0;
        target_registry_add(uid, siege_match_state_us.p20C->arr[*(s32 *)(v + 0x2AC)]);
        *(s32 *)(v + 0x2CC) = -1;
        break;
    case 7:
        a7 = func_00388A28(*(f32 *)(v + 0x220) - *(f32 *)(m + 0x10), *(f32 *)(v + 0x224) - *(f32 *)(m + 0x14));
        angle_spring(m + 0xF8, a7, 0.00698131742f, 0.00698131742f, 0.29088822f, v + 0x240, 0);
        if (func_00389468(*(f32 *)(m + 0xF8), a7) < 0.7853982f) {
            k7 = 0.00333333341f;
            *(f32 *)(v + 0x2B0) += func_00388960(*(f32 *)(m + 0xF8)) * k7;
            *(f32 *)(v + 0x2B4) += func_00388978(*(f32 *)(m + 0xF8)) * k7;
        }
        if (func_00388800(m + 0x10, v + 0x220) < 0.5f) {
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 3);
            }
            m[0x20] = 1;
        }
        goto slot;
    case 2:
        a2 = func_00388A28(tmp.x - *(f32 *)(m + 0x10), tmp.y - *(f32 *)(m + 0x14));
        angle_spring(m + 0xF8, a2, 0.00698131742f, 0.00698131742f, 0.29088822f, v + 0x240, 0);
        if (func_00389468(*(f32 *)(m + 0xF8), a2) < 0.7853982f) {
            k2 = 0.00555555569f;
            *(f32 *)(v + 0x2B0) += func_00388960(*(f32 *)(m + 0xF8)) * k2;
            *(f32 *)(v + 0x2B4) += func_00388978(*(f32 *)(m + 0xF8)) * k2;
        }
        if (func_00388800(m + 0x10, home) < shock_droid_home_arrive_distance_us) {
            moby_set_state(m, 4, -1);
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 3);
            }
        }
        goto slot;
    case 3:
        a3 = func_00388A28(*(f32 *)(v + 0x1F0) - *(f32 *)(m + 0x10), *(f32 *)(v + 0x1F4) - *(f32 *)(m + 0x14));
        *(f32 *)(v + 0x230) = 0.8f;
        *(f32 *)(v + 0x238) = 0.5f;
        angle_spring(m + 0xF8, a3, 0.00698131742f, 0.00698131742f, 0.29088822f, v + 0x240, 0);
        if (func_00389468(*(f32 *)(m + 0xF8), a3) < 0.7853982f) {
            k3 = 0.00555555569f;
            *(f32 *)(v + 0x2B0) += func_00388960(*(f32 *)(m + 0xF8)) * k3;
            *(f32 *)(v + 0x2B4) += func_00388978(*(f32 *)(m + 0xF8)) * k3;
        }
        if (func_00388800(m + 0x10, v + 0x1F0) < 1.0f && fabs_asm(*(f32 *)(v + 0x1F8) - *(f32 *)(m + 0x18)) >= 3.9f) {
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 3);
            }
            m[0x20] = 1;
        }
    case 1:
    slot:
        w1 = *(s32 *)(v + 0x2CC);
        if (w1 == -1 || ((MpSoundSlot *)(D_L40_001FE1A0 + (w1 << 7)))->pDC != m || ((MpSoundSlot *)(D_L40_001FE1A0 + (w1 << 7)))->bD0 == 0) {
            *(s32 *)(v + 0x2CC) = moby_play_sound_mp(0, 4, m);
        }
        break;
    case 4:
        if (moby_state_entered(m)) {
            *(s32 *)(v + 0x2C8) = 1;
        }
        p4 = m + 0xF8;
        angle_spring(p4, func_00388A28(tmp.x - *(f32 *)(m + 0x10), tmp.y - *(f32 *)(m + 0x14)), 0.00698131742f, 0.00698131742f, 0.29088822f, v + 0x240, 0);
        d = moby_anim_frame_number(m);
        if (m[0x42] == m[0x43] && 9.0f <= d && d <= 14.0f) {
            if (*(s32 *)(v + 0x2C8) != 0) {
                *(s32 *)(v + 0x2C8) = 0;
                if (fabs_asm(*(f32 *)(m + 0x18) - *(f32 *)(v + 0x2D8)) < 5.0f) {
                    func_003BDA38(m, 3, &tmp2);
                    shock_bolt_spawn(&tmp2, m, 0, home, 1, *(f32 *)(v + 0x304));
                }
            }
            r = (d - 9.0f) / 5.0f;
            *(f32 *)(m + 0x48) = 0.6f;
            *(f32 *)(v + 0x20C) = r / 3.0f;
            *(f32 *)(v + 0x21C) = (r + r) / 3.0f;
            k4 = 0.25f;
            a4 = func_L39_005B25C8_003F42F0();
            *(f32 *)(v + 0x204) = func_00388978(a4) * k4 * r;
            *(f32 *)(v + 0x208) = func_00388960(a4) * k4 * r;
            *(f32 *)(v + 0x214) = func_00388978(a4) * k4 * r;
            *(f32 *)(v + 0x218) = func_00388960(a4) * k4 * r;
        } else {
            *(f32 *)(m + 0x48) = 1.0f;
        }
        if (anim_frame_reached_us(m, 14.0f)) {
            *(f32 *)(v + 0x230) = 0.8f;
            *(f32 *)(v + 0x238) = 0.5f;
            if (m[0x43] != 2) {
                func_003BE4F0(m, 2, 0, 3);
            }
            m[0x20] = 3;
        }
        break;
    case 6:
        break;
    case 0x63:
        tmp2 = *(V_003F47B0 *)(m + 0x10);
        tmp2.z += 1.0f;
        moby_play_sound_mp(1, 0, m);
        func_L39_005B69C0(m, v + 0x2B0, &tmp2, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
        w = *(s32 *)(v + 0x2CC);
        if (w != -1 && ((MpSoundSlot *)(D_L40_001FE1A0 + (w << 7)))->pDC == m && ((MpSoundSlot *)(D_L40_001FE1A0 + (w << 7)))->bD0 != 0) {
            sound_stop_mp(w);
        }
        *(s32 *)(v + 0x2CC) = -1;
        moby_set_state(m, 0x25, -1);
        *(s32 *)(m + 0x98) = 0;
        *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(m, 1);
        return;
    }
    shock_droid_hover_step(m);
    if (m[0x20] != 5 && (s8)m[0x20] >= 0) {
        c = 0x7F20FF20;
        if (m[0x20] == 4 || m[0x20] == 6) {
            c = 0x7F2828A0;
        }
        *(s32 *)(m + 0x78) = func_003894A0(*(s32 *)(m + 0x78), c, 0.1f);
        func_003BDA38(m, 3, v + 0x250);
        draw_callback_add(shock_droid_draw_sprite, m);
    }
}
/* localdecomp:end func_L40_003F42F0 */
