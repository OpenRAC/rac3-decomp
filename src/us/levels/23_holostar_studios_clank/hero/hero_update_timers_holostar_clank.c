#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L23_004DDAA0 */
#include "vu0.h"

typedef int s128_004CD998 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x80];
    union { s128_004CD998 q; f32 f[4]; } u80;
    u8 pad90[0x40];
    s128_004CD998 qD0;
    s128_004CD998 qE0;
    s128_004CD998 qF0;
    u8 pad100[0x70];
    f32 f170;
    u8 pad174[0x10];
    f32 f184;
    u8 pad188[0x30];
    s32 w1B8;
    s32 w1BC;
    s32 w1C0;
    s32 w1C4;
    s32 w1C8;
    s32 w1CC;
    s16 h1D0;
    s16 h1D2;
    s32 w1D4;
    s32 w1D8;
    s16 h1DC;
    s16 h1DE;
    s16 h1E0;
    u8 pad1E2[0x2];
    s16 h1E4;
    s16 h1E6;
    s32 w1E8;
    s16 h1EC;
    s16 h1EE;
    s16 h1F0;
    s16 h1F2;
    s16 h1F4;
    s16 h1F6;
    s16 h1F8;
    s16 h1FA;
    s16 h1FC;
    s16 h1FE;
    s16 h200;
    s16 h202;
    s16 h204;
    s16 h206;
    s16 h208;
    s16 h20A;
    s16 h20C;
    s16 h20E;
    s16 h210;
    s16 h212;
    s16 h214;
    s16 h216;
    s16 h218;
    s16 h21A;
    s16 h21C;
    u8 pad21E[0x4];
    s16 h222;
    s16 h224;
    s16 h226;
    s16 h228;
    s16 h22A;
    s16 h22C;
    u8 pad22E[0x2];
    s32 w230;
    s32 w234;
    s32 w238;
    u8 pad23C[0xB4];
    s128_004CD998 q2F0;
    u8 pad300[0x3C];
    f32 f33C;
    u8 pad340[0x20];
    s32 w360;
    u8 pad364[0x4];
    s16 h368;
    u8 pad36A[0x4];
    s16 h36E;
    u8 pad370[0xEA0];
    s32 w1210;
    u8 pad1214[0x14];
    s32 w1228;
    u8 pad122C[0x208];
    s16 h1434;
    u8 pad1436[0x27A];
    s32 w16B0;
    u8 pad16B4[0x32C];
    s32 w19E0;
    u8 pad19E4[0x65C];
    s128_004CD998 v2040[32];
    u8 pad2240[0xA0];
    s128_004CD998 q22E0;
    u8 pad22F0[0x2D0];
    void *p25C0;
    s32 w25C4;
    u8 pad25C8[0x4];
    s32 w25CC;
    u8 pad25D0[0x14];
    u8 b25E4;
    u8 pad25E5[0x1];
    u8 b25E6;
    u8 pad25E7[0x2];
    u8 b25E9;
    u8 pad25EA[0x4];
    u8 b25EE;
    u8 pad25EF[0x5];
    u8 b25F4;
    u8 pad25F5[0xFF];
    s32 w26F4;
    s32 w26F8;
    u8 pad26FC[0x128];
    f32 f2824;
    f32 f2828;
    u8 pad282C[0x24];
    s32 w2850;
    u8 pad2854[0x10];
    f32 f2864;
    u8 pad2868[0x24];
    s16 h288C;
    u8 pad288E[0x3A];
    u8 b28C8;
    u8 b28C9;
} S_004CD998;
extern S_004CD998 hero_us;
extern u8 *hero_pad_us;
extern s32 level_current_us;
extern s32 game_mode_current_holostar_us;
extern s32 frame_counter_holostar;
extern f32 giant_clank_size_scale_us;
extern f32 fight_fade_out_level_holostar_us;
extern f32 D_L23_001DEAD8;
typedef struct {
    u8 pad0[0x40];
    u16 h40;
    u8 pad42[0x36];
    u16 h78;
} U_004CD998;
extern U_004CD998 player_bolts_us;
extern u8 camera_setting_us[];
extern u8 bolt_grabber_v2_owned_us[];
extern u8 *targetable_moby_list_holostar_us[];
typedef struct {
    s32 w0;
    u8 pad4[0x6C];
} T_004CD998;
extern T_004CD998 D_L23_002F5410[];

void hero_update_tilt_us(void);
s32 func_003883C8(s16 *);
s32 func_00388398(s32 *);
s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
void class_sound_play(s32, s32, void *, s32);
void hero_mesh_swap(s32);
s32 game_mode_in_cutscene(void);
s32 challenge_mode_active(void);
void func_003DFF90(s32);
s32 func_0039E928(s32, s32);
void hero_queue_glow_draw(void);
void hero_leave_body(s32);
s32 pad_pressed_within(s32, s32, s32, s32);
void hero_guise_spawn(void);
s32 func_003BF5E0(void *);
s32 func_0037E1D8(s32);
f32 vec_distance_squared(void *, void *);
void func_00388830(void *, void *, f32);
void damage_queue_add(void *, void *, s32, void *, void *, f32);
f32 hero_up_component(void *);
void func_003886E8(void *, void *, f32);
f32 func_00388770(void *);
void hero_death_done_us(void);
void hero_push_off_point(void);
void hero_point_local(void *, s32, f32, f32, f32);
void hero_raise_along_up(void *, void *, f32);

void hero_update_timers_holostar_clank(void) {
    vu0_v4 v;
    vu0_v4 d;
    u8 *m;
    s32 t;
    s32 i;
    s32 n;

    if (hero_us.b25EE == 0) {
        hero_update_tilt_us();
    }
    (hero_us.w1B8)++;
    (hero_us.w1BC)++;
    (hero_us.w1C0)++;
    (hero_us.w1C4)++;
    func_003883C8(&hero_us.h1E0);
    func_003883C8(&hero_us.h1DC);
    func_003883C8(&hero_us.h1D2);
    func_003883C8(&hero_us.h1E4);
    func_003883C8(&hero_us.h1F8);
    func_003883C8(&hero_us.h1FE);
    func_00388398(&hero_us.w1D4);
    func_003883C8(&hero_us.h210);
    func_003883C8(&hero_us.h1D0);
    func_003883C8(&hero_us.h1F4);
    func_003883C8(&hero_us.h1F6);
    func_003883C8(&hero_us.h204);
    func_003883C8(&hero_us.h206);
    func_003883C8(&hero_us.h1F0);
    func_003883C8(&hero_us.h1EC);
    func_003883C8(&hero_us.h1EE);
    func_003883C8(&hero_us.h208);
    func_003883C8(&hero_us.h200);
    func_003883C8(&hero_us.h20E);
    func_003883C8(&hero_us.h20A);
    func_003883C8(&hero_us.h214);
    func_003883C8(&hero_us.h212);
    func_003883C8(&hero_us.h1FC);
    func_003883C8(&hero_us.h216);
    func_003883C8(&hero_us.h1FA);
    func_003883C8(&hero_us.h218);
    func_003883C8(&hero_us.h1F2);
    func_003883C8(&hero_us.h21A);
    func_003883C8(&hero_us.h21C);
    func_003883C8(&hero_us.h1DE);
    func_003883C8(&hero_us.h1E6);
    func_003883C8(&hero_us.h222);
    func_003883C8(&hero_us.h224);
    func_003883C8(&hero_us.h226);
    func_003883C8(&hero_us.h22C);
    func_00388398(&hero_us.w234);
    func_00388398(&hero_us.w238);

    if (level_current_us == 2 || level_current_us == 4) {
        hero_us.h1FE = 10;
    }
    if (hero_us.w2850 <= 0 && hero_us.w234 >= 2) {
        hero_us.w234 = 1;
    }
    if (hero_us.w234 >= 2) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        hero_us.b25E6 = 1;
        hero_us.b28C9 = 1;
    }
    t = hero_us.w234;
    if (t == 300 || t == 240 || t == 180 || t == 120 || t == 60 || t == 1) {
        class_sound_play(1, 0, hero_us.p25C0, 0x1F8);
        if (hero_us.w234 == 1) {
            player_bolts_us.h40 = player_bolts_us.h78;
            hero_mesh_swap(0);
            hero_us.b28C9 = 0;
        }
    }
    if (game_mode_in_cutscene() != 0 && hero_us.w234 != 0) {
        player_bolts_us.h40 = player_bolts_us.h78;
        hero_mesh_swap(0);
        hero_us.b28C9 = 0;
        hero_us.w234 = 1;
    }
    t = hero_us.w230;
    if (t == 300 || t == 240 || t == 180 || t == 120 || t == 60 || t == 1) {
        if (challenge_mode_active() == 0) {
            class_sound_play(1, 0, hero_us.p25C0, 0x1F7);
        }
    }
    if (game_mode_current_holostar_us != 4) {
        func_00388398(&hero_us.w230);
    }
    if (hero_us.w230 == 0) {
        hero_us.b28C8 = 0;
    } else {
        func_003DFF90(0xB4);
    }
    if (!(*(s32 *)(hero_pad_us + 0x1A0) & func_0039E928(4, 0))) {
        hero_us.h20C = 0;
    }
    if (hero_us.h21C != 0) {
        hero_queue_glow_draw();
    }
    if (hero_us.b25E9 != 0) {
        (hero_us.w1D8)++;
    } else {
        hero_us.w1D8 = 0;
    }
    if (camera_setting_us[0] != 0 && (hero_us.w1210 & 0x20)) {
        hero_us.w1210 |= 8;
    } else {
        hero_us.w1210 &= ~8;
    }
    if (hero_us.h288C != 0 && func_003883C8(&hero_us.h288C) != 0
        && hero_us.w2850 != 0 && game_mode_current_holostar_us == 0 && hero_us.h368 == 0) {
        if (hero_us.b25E4 == 3) {
            hero_leave_body(0);
            if (pad_pressed_within(0x80, 0x12, 0, 0) != 0) {
                hero_us.b25E6 = 1;
            }
        } else {
            hero_guise_spawn();
        }
    }
    if (*(s32 *)(hero_pad_us + 0x1D4) != 0) {
        hero_us.w1C8 = 0;
        (hero_us.w1CC)++;
    } else {
        (hero_us.w1C8)++;
        hero_us.w1CC = 0;
    }
    if (hero_us.b25F4 != 0 && hero_us.w25CC == 0 && hero_us.w360 != 0
        && hero_us.f170 < 0.0016666668f && hero_us.f184 < 0.0016666668f) {
        hero_us.u80.q = hero_us.q22E0;
    }
    if (hero_us.h1434 != 0) {
        hero_us.w1E8 = 0;
    } else if (hero_us.w16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0) {
        hero_us.w1E8 = 0;
    } else {
        (hero_us.w1E8)++;
    }
    if (game_mode_current_holostar_us == 0) {
        if (fight_fade_out_level_holostar_us > 0.0f) {
            (hero_us.h22A)++;
        } else {
            hero_us.h22A = 0;
        }
        if (hero_us.h22A > 120) {
            fight_fade_out_level_holostar_us = 0.0f;
            hero_us.h22A = 0;
        }
        if (D_L23_001DEAD8 > 0.0f) {
            (hero_us.h228)++;
        } else {
            hero_us.h228 = 0;
        }
        if (hero_us.h228 > 120) {
            hero_us.h228 = 0;
            D_L23_001DEAD8 = 0.0f;
        }
    }
    if (hero_us.h224 != 0 && hero_us.w1228 == 9) {
        for (i = 0; (m = targetable_moby_list_holostar_us[i]) != 0; i++) {
            if (func_003BF5E0(m) != 0
                || (m != 0 && *(u8 **)(m + 0x24) != 0 && (*(u8 **)(m + 0x24))[0x46] == 0x16)) {
                if (*(s16 *)(m + 0xAA) != 0x1F8) {
                    if ((frame_counter_holostar & 7) == (((s32)m >> 8) & 7) || func_0037E1D8(4) == 0) {
                        if (vec_distance_squared(&hero_us.u80.q, m + 0x10) < 236.23689f) {
                            vec_sub_ab(&v, m + 0x10, &hero_us.u80.q);
                            func_00388830(&v, &v, 1.7f);
                            damage_queue_add(m, hero_us.p25C0, 0x8000000, &hero_us.u80.q, &v, 1.0f);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        func_00388398((s32 *)&D_L23_002F5410[i]);
    }
    hero_us.f2864 = 9999.0f;
    if (hero_us.w25C4 != 0x31 && hero_us.h36E != 0
        && hero_up_component(&hero_us.qF0) < -0.0001f) {
        if (hero_us.w26F8 == 0x20) {
            n = 8;
            qzero(&v);
            for (i = 0; i < n; i++) {
                s32 a = (hero_us.w26F4 - i + 31) % 32;
                s32 b = (hero_us.w26F4 - i + 30) % 32;
                vec_sub_ab(&d, &hero_us.v2040[a], &hero_us.v2040[b]);

                vec_add_ab(&v, &v, &d);
            }
            func_003886E8(&v, &v, 1.0f / n);
            if (func_00388770(&v) < 0.016666668f) {
                (hero_us.h202)++;
            } else {
                hero_us.h202 = 0;
            }
        }
    } else {
        hero_us.h202 = 0;
    }
    if (hero_us.w25C4 == 0x7B || hero_us.w25CC == 2 || hero_us.w25CC == 4) {
        if (hero_us.h202 > 240) {
            hero_death_done_us();
        }
    }
    hero_push_off_point();
    switch (hero_us.b25E4) {
    case 1:
        hero_point_local(&hero_us.qE0, 1, 0.0f, 0.0f, 0.4f);
        break;
    case 2:
        hero_point_local(&hero_us.qE0, 1, 0.0f, 0.0f, giant_clank_size_scale_us * 4.0f);
        break;
    default:
        hero_point_local(&hero_us.qE0, 1, 0.0f, 0.0f, 0.7f);
        break;
    }
    if ((frame_counter_holostar & 3) == 0) {
        switch (hero_us.b25E4) {
        case 1:
            hero_us.f2824 = 2.125f;
            hero_us.f2828 = 1.25f;
            break;
        case 2:
            hero_us.f2824 = 15.0f;
            hero_us.f2828 = 3.0f;
            break;
        default:
            if (bolt_grabber_v2_owned_us[0] != 0) {
                hero_us.f2824 = 17.0f;
                hero_us.f2828 = 4.5f;
            } else {
                hero_us.f2824 = 8.7f;
                hero_us.f2828 = 3.0f;
            }
            break;
        }
    }
    if (hero_us.w19E0 == 0) {
        if (hero_us.f33C < 4.0f) {
            hero_us.qD0 = hero_us.q2F0;
            hero_raise_along_up(&hero_us.qD0, &hero_us.qD0, 0.5f);
        } else {
            hero_us.qD0 = hero_us.qE0;
        }
    }
    if (hero_us.u80.f[2] < 1.0f) {
        hero_death_done_us();
    }
}
/* localdecomp:end func_L23_004DDAA0 */
