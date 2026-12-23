#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00656F28 (src/levels/shared/L39_00656F28.c) */
typedef struct {
    u8 p0[0xA0];
    u8 aA0[0x1A14 - 0xA0];
    u8 b1A14;
    u8 p1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 p24CA[0x2548 - 0x24CA];
    s32 w2548;
} O_00656DB0;

/* localdecomp:start func_L39_00654650 */
typedef int u128_t __attribute__((mode(TI)));

typedef union MpProtectedBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} MpProtectedBuf;

typedef struct MpHeroMethods {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
    u8 pad38[0x44 - 0x38];
    s32 (*f44)(void *);
} MpHeroMethods;

extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u8 hero_value16_decode_table_us[];
extern u8 hero_value16_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern f32 level_death_height_l39_us;
extern u8 mp_request_slots_us[];
typedef struct MpWeaponRow {
    u8 pad0[0xC];
    s16 hC;
    u8 padE[0x21 - 0xE];
    s8 b21;
    u8 pad22[0x80 - 0x22];
} MpWeaponRow;
extern MpWeaponRow mp_weapon_table_us[];
typedef struct MpPlayerCameraSettings {
    u8 pad0[0xA4];
    u8 bA4[4];
} MpPlayerCameraSettings;
extern MpPlayerCameraSettings mp_player_settings_us;
extern s32 D_L39_00242B40;

extern s32 func_0038EB10(s32, s32, void *, void *, void *, s32, s32);
extern void mp_quick_select_open_us(void);
extern void quick_select_update_mp_us(void);
extern void quick_select_draw_mp_us(void);
extern s32 hero_take_hit_mp(void *, s32);
extern void func_L32_004F4E40_00654650(void *);
extern s32 hero_attack_input_mp(void *);
extern s32 hero_pending_state_22_start_mp_us(void *);
extern void hero_weapon_tap_check_mp(void *);
extern void hero_weapon_swap_mp(void *);
extern void hero_loop_sounds_stop_mp(void *);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern void hero_anim_clear_loop_mp(void *);
extern s32 hero_body_anim_id_mp(void *, s32);
extern s32 hero_fire_sequence_mp(void *, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void hero_stick_move_mp(void *, s32, f32);
extern s32 func_L39_0062AFF0(void *, s32, s32);
extern u32 pad_pressed_within(u32, s32, s32 *, void *);
extern s32 pad_buttons_latest_mp(void *);
extern s32 hero_strafe_facing_away_mp(void *, f32);
extern void hero_footstep_sound_mp(void *, s32, s32, s32, s32);
extern s32 func_003883C8(void *);
extern void hero_die_mp(void *, s32);

static __inline__ u32 Dec_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static __inline__ s32 DecEq_00656F28(u8 *q, s32 v) {
    return Dec_00656F28(q) == v;
}

static __inline__ f32 DecF_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.f[1];
}

/* s16 value: step 3 over the 255-stride table, the high half divides the low one */
static __inline__ s16 Dec16_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static __inline__ void Prep_00656F28(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static __inline__ void Set16_00656F28(u8 *q, s16 v) {
    u8 *hk = q;
    MpProtectedBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00656F28(q);
    buf.h[2] = v;
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static __inline__ s32 LeF_00656F28(u8 *q, f32 v) {
    return DecF_00656F28(q) <= v;
}

static __inline__ s32 Busy_00656F28(u8 *s) {
    return DecEq_00656F28(s + 0x19E4, 1) || DecEq_00656F28(s + 0x19E4, 0x1D) ||
           s[0x24FE] != 0 || s[0x2500] != 0;
}

static __inline__ void SetState_00656F28(u8 *s, s32 st) {
    (*(MpHeroMethods **)(s + 0x14))->f34(s, st, 1, 0, 1);
}

#include "vu0.h"

typedef struct V4_00656F28 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V4_00656F28;

__asm__(".extern D_001D5F30_sda_00654650, 4");
__asm__(".extern D_001D5BCC_sda_00654650, 4");
__asm__(".extern D_001D6D98_sda_00654650, 1");
__asm__(".extern D_L39_0024BC44, 4");
__asm__(".extern D_001DAA80_sda_00654650, 8");
__asm__(".extern D_001DAA90_sda_00654650, 8");
extern u8 *D_001D5F30_sda_00654650;
extern s32 D_001D5BCC_sda_00654650;
extern s8 D_001D6D98_sda_00654650;
extern s32 mp_menu_frame_count_l39_us __attribute__((section(".sdata")));
extern u8 D_001DAA80_sda_00654650[8];
extern u8 D_001DAA90_sda_00654650[8];
typedef struct MpHeroAttackRow {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x14 - 0x10];
    s32 f14;
    s32 f18;
    u8 pad1C[0x2C - 0x1C];
} MpHeroAttackRow;
extern MpHeroAttackRow hero_attack_table_l39_us[];
/* lit.data 0x246000: tuning floats, then the s32 pair at 0x246018 */
typedef struct MpHeroStateTuning {
    f32 f0;
    f32 f4[3];
    f32 f10[2];
    s32 t18[2];
} MpHeroStateTuning;
extern MpHeroStateTuning mp_hero_state_tuning_us __attribute__((section(".sdata")));

extern s32 mp_profile_flag_test_us(void *, s32);
extern void help_show_mp_us(void *, s32);
extern void hero_help_tips_mp(void *);
extern void hero_respawn_mp(void *);
extern f32 hero_ticks_to_land_mp(void *, f32, f32, f32);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);
extern s32 hero_crouch_jump_check_mp(void *);
extern void hero_anim_exit_loop_mp_us(void *, s32);
extern s32 hero_ground_ahead_mp(void *);
extern s32 hero_held_item_mp(void *);
extern s32 hero_stand_fire_anim_start_mp(void *);
extern void func_003BF640(void *, f32);
extern void func_L39_0062B258(void *);
extern f32 func_00388770(void *);
extern s32 hero_probe_forward_mp(void *, f32, f32, f32 *);
extern void func_00388830(void *, void *, f32);
extern void fps_cam_reset(void *, void *, f32, f32);
extern void func_003BDA38(void *, s32, void *);
extern void *func_L39_005CD310(void *, void *, void *, void *, s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern f32 func_00389468(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 hero_ledge_search_mp(void *, void *, void *, s32);
extern void hero_take_damage_mp(void *, s32);
extern void func_0019D640(s32);
extern f32 func_L39_005B25C8_00654650(void);
extern void func_00389158(void *, void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, s32, s32);
extern void func_003886E8(void *, void *, f32);
extern void hero_landing_sound_mp(void *);
extern void func_L32_004F9470_00654650(void *, s32, s32, s32, s32, f32, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern s32 hero_flip_window_us(void *);
extern f32 hero_jump_apex_mp(void *, void *, void *, s32 *, f32);
extern void hero_water_splash_mp_us(void *, s32, s32, s32);
extern f32 func_003BEBF8(void *, f32, f32);
extern s32 hero_push_direction_mp(void *);
extern void hero_ground_state_choose_mp_us(void *);
extern f32 hero_up_component_mp(void *, void *);
extern void hero_count_crouch_near_players_mp(O_00656DB0 *o);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern void hero_throw_item_mp(void *);
extern void hero_drop_flag_mp_us(void *, s32);

static __inline__ void Set_00656F28(u8 *q, u32 v) {
    u8 *hk = q;
    MpProtectedBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00656F28(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = v ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* 16-bit flag in the 193-stride table, tested as a word */
static __inline__ s32 Dec3_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value16_decode_table_us[((k + i) & 7) * 193 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}

static __inline__ void Prep3_00656F28(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value16_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value16_spare_handle_us[0];
        hero_value16_spare_handle_us[0] = t;
    }
}

static __inline__ void Set3_00656F28(u8 *q, u32 v) {
    u8 *hk = q;
    MpProtectedBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep3_00656F28(q);
    key = ((u32 *)hero_value16_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 386];
    k = ((u32)q - *q) & 7;
    buf.w[1] = ((v << 16) | v) ^ key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table_us[((k + i) & 7) * 193 + m] = *d++;
    }
}

/* 16-bit flag in the 255-stride table, tested as a word */
static __inline__ s32 DecB_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}


static __inline__ void Push_00656F28(u8 *s) {
    V4_00656F28 p;

    func_00388830(&p, s + 0x40, *(f32 *)(s + 0x132C));
    vec_add_ab(&p, &p, s + 0xA0);
    fps_cam_reset(s + 0x11A0, &p, *(f32 *)(s + 0xB8), 0.0f);
}

static __inline__ s32 Step_00656F28(u8 *s, f32 a) {
    V4_00656F28 v;

    *(u128_t *)&v = *(u128_t *)(s + 0xA0);
    v.x += func_00388960(func_00389380(*(f32 *)(s + 0xB8), a)) * 0.3f;
    v.y += func_00388978(func_00389380(*(f32 *)(s + 0xB8), a)) * 0.3f;
    return hero_ledge_search_mp(s, &v, s + 0xB0, 0);
}

static __inline__ void St19_00656F28(u8 *s) {
    V4_00656F28 v;
    f32 x;

    x = 1.5707964f;
    *(u128_t *)&v = *(u128_t *)(s + 0xA0);
    if (DecEq_00656F28(s + 0x19E4, 0x1A)) {
        x = -1.5707964f;
    }
    v.x += func_00388960(func_00389380(*(f32 *)(s + 0xB8), x)) * 0.3f;
    v.y += func_00388978(func_00389380(*(f32 *)(s + 0xB8), x)) * 0.3f;
    hero_stick_move_mp(s, 0, 1.0f);
    if ((*(f32 *)(s + 0x2468) < 0.5f ||
         func_00389468(*(f32 *)(s + 0xFD0), func_00389380(*(f32 *)(s + 0xB8), x)) > 0.7853982f ||
         hero_ledge_search_mp(s, &v, s + 0xB0, 0) == 0) &&
        (*(s32 *)(s + 0x618) & 2)) {
        SetState_00656F28(s, 0x18);
        return;
    }
    if (*(f32 *)(s + 0x2468) > 0.5f &&
        pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 9, 0,
                          *(void **)(s + 0x2534)) != 0 &&
        func_00389468(*(f32 *)(s + 0xFD0), *(f32 *)(s + 0xB8)) > 2.3561945f) {
        SetState_00656F28(s, 6);
        s[0x1A0B] = 1;
        *(s16 *)(s + 0x308) = 0x28;
        return;
    }
    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 9, 0,
                          *(void **)(s + 0x2534)) != 0) {
        SetState_00656F28(s, 0x1B);
    }
}

void hero_l39_update_state_mp_us(u8 *s) {
    u32 a;
    u32 b;
    u8 *s23;
    u8 fp;
    s32 n30;
    s32 n34;

    s23 = *(u8 **)(s + 0x2524);
    a = Dec_00656F28(s + 0x19E6);
    b = Dec_00656F28(s + 0x19E5);
    fp = s23[0x43];
    if (hero_take_hit_mp(s, 1) == 0) {
        func_L32_004F4E40_00654650(s);
        if ((u8)LeF_00656F28(s + 0x2476, 0.0f) &&
            (Dec_00656F28(s + 0x19E4) == 0 || DecEq_00656F28(s + 0x19E4, 2) ||
             DecEq_00656F28(s + 0x19E4, 0x7D))) {
            SetState_00656F28(s, 0x39);
        } else if (hero_attack_input_mp(s) == 0 && hero_pending_state_22_start_mp_us(s) == 0) {
            if ((*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A4) & 0x10) || (*(s32 *)(*(u8 **)(s + 0x2534) + 0x1C4) & 0x10)) {
                if (s[0x46C] != 2 && *(s32 *)(mp_request_slots_us + *(s32 *)(s + 0x2544) * 0x1C) == 0 &&
                    mp_menu_frame_count_l39_us >= 8) {
                    u8 f = Busy_00656F28(s);
                    if (f == 0) {
                        if (!DecEq_00656F28(s + 0x19E6, 0x14) && s[0x1A13] == 0 &&
                            !(s[0x1A0C] != 0 && *(s16 *)(s + 0x30A) == 0) &&
                            !(s[0x1A0E] != 0 && *(s16 *)(s + 0x30A) == 0)) {
                            if (*(s16 *)(s + 0x24A8) != 0) {
                                *(s16 *)(s + 0x24A4) = 0x1B;
                            } else {
                                *(s16 *)(s + 0x24A4) = 0xF;
                            }
                            func_0038EB10((s[0x24C9] + 8) | 0x20, 0, mp_quick_select_open_us,
                                          quick_select_update_mp_us, quick_select_draw_mp_us, 0, 0);
                            *(s32 *)(s + 0x2514) = 360;
                        }
                    }
                }
            }
            hero_weapon_tap_check_mp(s);
            hero_weapon_swap_mp(s);
            if (*(f32 *)(s + 0xA8) < level_death_height_l39_us && *(f32 *)(s + 0x2AC) > 2.0f && s[0x1A15] == 0 &&
                !DecEq_00656F28(s + 0x19E4, 0x76) && !DecEq_00656F28(s + 0x19E4, 0x90)) {
                SetState_00656F28(s, 0x76);
            } else {
                switch (Dec_00656F28(s + 0x19E4)) {
                case 0x0: {
                    u8 f;
                    s32 v;
                    s32 t;
                    s16 h;
                    if ((*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(4, *(s32 *)(s + 0x2544))) &&
                        *(s32 *)(s + 0x2F0) > 0 &&
                        (mp_player_settings_us.bA4[*(s32 *)(s + 0x2544)] != 2 || *(s32 *)(s + 0x478) == 3)) {
                        if (!DecEq_00656F28(s + 0x19E6, 0x14) &&
                            (*(MpHeroMethods **)(s + 0x14))->f44(s) == 0) {
                            SetState_00656F28(s, 1);
                            break;
                        }
                    }
                    hero_anim_clear_loop_mp(s);
                    s[0x3E6] = 0;
                    if (hero_body_anim_id_mp(s, s23[0x43]) != hero_fire_sequence_mp(s, 0)) {
                        if (*(s32 *)(s + 0x618) & 2) {
                            u8 k = 0;

                            if (s[0x1A07] != 0 && s[0x1A05] != 0 &&
                                ((*(u8 **)(s + 0x2524))[0x43] == *(s32 *)(s + 0x2448) ||
                                 *(s32 *)(s + 0x748) != 0)) {
                                k = 1;
                            }
                            if (k == 0) {
                                s[0x1A07] = 0;
                                hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, -2.0f);
                            }
                        }
                    }
                    if (s[0x1A07] != 0 && *(s32 *)(s + 0x61C) == 0 && s[0x1A05] != 0 && s[0x1A08] == 0) {
                        t = -1;
                        if (*(s32 *)(s + 0x474) == 2) {
                            t = *(s32 *)(s + 0x478);
                        }
                        if (t != *(s32 *)(s + 0x244C)) {
                            hero_fire_anim_stop_mp(s);
                        } else {
                            MpWeaponRow *e;

                            if (hero_weapon_upgraded_mp(s, t) != 0) {
                                e = &mp_weapon_table_us[mp_weapon_table_us[t].b21];
                            } else {
                                e = &mp_weapon_table_us[t];
                            }
                            h = e->hC;
                            if ((*(u8 **)(s + 0x2524))[0x43] != h) {
                                if (*(s32 *)(s + 0x748) != 0) {
                                    *(s32 *)(s + 0x754) = 1;
                                }
                                *(s32 *)(s + 0x2448) = h;
                                hero_anim_set_mp(s, h, 0, 0, -4.0f);
                            }
                        }
                    }
                    hero_stick_move_mp(s, 0, 1.0f);
                    if (s[0x378] != 0 && *(s16 *)(s + 0x2DC) == 0) {
                        SetState_00656F28(s, 0x78);
                    } else if (*(s16 *)(s + 0x2DE) >= 5 && *(f32 *)(s + 0x2AC) > 0.4f) {
                        if (!DecEq_00656F28(s + 0x19E7, 8) || *(s32 *)(s + 0x2F0) >= 0xF) {
                            SetState_00656F28(s, 6);
                        }
                    } else if (*(s16 *)(s + 0x320) == 0) {
                        v = 1;
                        if (DecEq_00656F28(s + 0x19E7, 1) || DecEq_00656F28(s + 0x19E7, 0x1D)) {
                            if (!(*(s32 *)(s + 0x2F0) > 4)) {
                                v = 0;
                            }
                        }
                        if (v != 0 && *(s16 *)(s + 0x2D8) != 1) {
                            if (func_L39_0062AFF0(s, *(s16 *)(s + 0x32C) ? 1 : 7, 0) != 0) {
                                break;
                            }
                        }
                        if (*(s16 *)(s + 0x2D8) == 1 && D_L39_00242B40 == 0 &&
                            pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 7, 0,
                                              *(void **)(s + 0x2534)) != 0) {
                            SetState_00656F28(s, 0x70);
                            break;
                        }
                        if ((*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544))) &&
                            !(pad_buttons_latest_mp(*(u8 **)(s + 0x2534)) & 0x10) && *(s32 *)(s + 0x2D0) != 0 &&
                            ((*(u8 **)(s + 0x2524))[0x43] != 0x1A || !(*(f32 *)(s + 0x628) < 108.0f))) {
                            SetState_00656F28(s, 4);
                            break;
                        }
                        if (DecEq_00656F28(s + 0x19E7, 1) || DecEq_00656F28(s + 0x19E7, 0x1D)) {
                            if (*(s32 *)(s + 0x2F0) < 0x18 && *(s16 *)(s + 0x2D8) != 1) {
                                hero_stick_move_mp(s, 0, 1.0f);
                            }
                        }
                        if (hero_strafe_facing_away_mp(s, 0.17453292f) != 0 || *(f32 *)(s + 0x2468) > 0.22f) {
                            f = s[0x37B];
                            hero_footstep_sound_mp(s, f, 0, 0, 0x1E);
                            hero_footstep_sound_mp(s, f, 1, 0, 0x1E);
                            SetState_00656F28(s, 2);
                        }
                    }
                }
                    break;
                case 0x39:
                case 0x69:
                case 0x7F:
                case 0x81:
                    if ((*(s32 *)(s + 0x618) & 2) || s[0x1A0F] != 0) {
                        if (*(s16 *)(s + 0x344) != 0) {
                            *(f32 *)(s + 0x610) = 0.0f;
                            s[0x1A0F] = 1;
                            func_003883C8(s + 0x344);
                        } else {
                            hero_die_mp(s, 0);
                        }
                        return;
                    }
                    break;
                case 0x7E:
                    if (*(s32 *)(s + 0x2F0) >= 0xDD) {
                        hero_die_mp(s, 1);
                        return;
                    }
                    break;
                case 0x90: {
                    if (s[0x1A14] != 0) {
                        if (D_001D5F30_sda_00654650 != 0 && *(s8 *)(D_001D5F30_sda_00654650 + 0x18F) != 0 && D_001D5BCC_sda_00654650 % 10 < 6) {
                            if (mp_profile_flag_test_us(s, 0x24) == 0) {
                                help_show_mp_us(s, 0x24);
                            }
                        }
                        if (Dec16_00656F28(s + 0x31C) != 0) {
                            if (Dec16_00656F28(s + 0x31C) > 0) {
                                u8 *q = s + 0x31C;

                                s16 c = Dec16_00656F28(q);

                                Set16_00656F28(q, c - 1);
                            } else {
                                Set16_00656F28(s + 0x31C, 0);
                            }
                        } else if (*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A4) & 0x40) {
                            hero_help_tips_mp(s);
                            hero_respawn_mp(s);
                        }
                    }
                }
                    return;
                case 0x14: {
                    s32 t;
                    u8 *r;
                    s32 k;
                    if (DecEq_00656F28(s + 0x19E4, 0x14)) {
                        s32 n = hero_ticks_to_land_mp(s, 60.0f, 0.036111112f, -1.0f);

                        k = 0x1A;
                        if (*(s16 *)(s + 0x2DE) != 0 && n >= 0x10) {
                            *(f32 *)(s + 0x610) = 0.01f;
                        } else {
                            if (*(f32 *)(s + 0x1080) == 0.0f) {
                                *(f32 *)(s + 0x610) = 0.33f;
                            } else if (*(f32 *)(s + 0x1080) != 0.0f && *(s16 *)(s + 0x2DE) != 0 && n != 0 &&
                                       (f32)k - *(f32 *)(s + 0x628) > 1.0f) {
                                hero_anim_speed_to_frame_mp(s, (f32)k, (f32)n, 0.5f, -1.0f);
                                if (*(f32 *)(s + 0x2AC) < 0.7f && *(f32 *)(s + 0x610) < 0.75f) {
                                    *(f32 *)(s + 0x610) = 0.75f;
                                }
                            } else if (*(s16 *)(s + 0x2DE) == 0 && *(f32 *)(s + 0x628) < (f32)k) {
                                *(f32 *)(s + 0x610) = 2.0f;
                            } else {
                                *(f32 *)(s + 0x610) = 1.0f;
                            }
                        }
                    }
                    r = (u8 *)&hero_attack_table_l39_us[*(s16 *)(s + 0x107C)];
                    t = ((s32)*(f32 *)(s + 0x628) - *(s32 *)(r + 0xC)) * 2;
                    if ((f32)*(s32 *)(r + 0x14) < *(f32 *)(s + 0x628)) {
                        if (*(s32 *)(s + 0x61C) != 0) {
                            break;
                        }
                        if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), t, 0,
                                              *(void **)(s + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) &
                                  hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544)))) {
                                SetState_00656F28(s, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(s) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(s + 0x61C) == 0 && (f32)*(s32 *)(r + 0x18) < *(f32 *)(s + 0x628)) {
                        (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                    }
                }
                    break;
                case 0x13:
                case 0x15: {
                    s32 t;
                    u8 *r;
                    r = (u8 *)&hero_attack_table_l39_us[*(s16 *)(s + 0x107C)];
                    t = ((s32)*(f32 *)(s + 0x628) - *(s32 *)(r + 0xC)) * 2;
                    if (DecEq_00656F28(s + 0x19E4, 0x15)) {
                        t = 8;
                    }
                    if (s[0x24FE] == 0 && (f32)*(s32 *)(r + 0x14) < *(f32 *)(s + 0x628) &&
                        *(s32 *)(s + 0x61C) == 0) {
                        if ((!DecEq_00656F28(s + 0x19E4, 0x15) || *(s16 *)(s + 0x2D8) != 1) &&
                            pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), t, 0,
                                              *(void **)(s + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) &
                                  hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544)))) {
                                SetState_00656F28(s, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(s) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(s + 0x61C) == 0 && *(f32 *)(s + 0x628) > 34.0f) {
                        if (s[0x24FE] != 0) {
                            SetState_00656F28(s, 1);
                            break;
                        }
                        if (*(f32 *)(s + 0x2468) > 0.9f) {
                            (*(MpHeroMethods **)(s + 0x14))->f34(s, 2, 0, 0, 1);
                            hero_anim_set_mp(s, 3, mp_hero_state_tuning_us.t18[Dec_00656F28(s + 0x19E5)], 0, 13.0f);
                            break;
                        }
                    }
                    if (*(s32 *)(s + 0x61C) == 0 && (f32)*(s32 *)(r + 0x18) < *(f32 *)(s + 0x628)) {
                        if (*(f32 *)(s + 0x2468) > 0.8f) {
                            SetState_00656F28(s, 2);
                            break;
                        }
                        if ((f32)(*(s32 *)(r + 0x18) + 5) < *(f32 *)(s + 0x628) || (*(s32 *)(s + 0x618) & 2)) {
                            (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                        }
                        break;
                    }
                    if (DecEq_00656F28(s + 0x19E4, 0x15) && *(s32 *)(s + 0x478) != 0xA) {
                        SetState_00656F28(s, 0);
                        break;
                    }
                    if (DecEq_00656F28(s + 0x19E4, 0x15) && *(s32 *)(s + 0x2F0) >= 0x65 &&
                        *(s32 *)(s + 0x634) < 0xD) {
                        hero_anim_exit_loop_mp_us(s, 2);
                        *(s32 *)(s + 0x634) = 0xD;
                    }
                }
                    break;
                case 0x85:
                    if (*(f32 *)(s + 0x628) > 37.0f && *(s32 *)(s + 0x61C) == 0) {
                        if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 7, 0,
                                              *(void **)(s + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) &
                                  hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544)))) {
                                SetState_00656F28(s, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(s) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(s + 0x61C) == 0 && *(f32 *)(s + 0x628) > 37.0f) {
                        (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                        hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, 15.0f);
                        break;
                    }
                    if (DecEq_00656F28(s + 0x19E4, 0x15) && *(s32 *)(s + 0x2F0) >= 0x65 &&
                        *(s32 *)(s + 0x634) < 0xD) {
                        hero_anim_exit_loop_mp_us(s, 2);
                        *(s32 *)(s + 0x634) = 0xD;
                    }
                    break;
                case 0x79:
                    if (*(s32 *)(s + 0x618) & 2) {
                        SetState_00656F28(s, 0);
                    }
                    break;
                case 0x2:
                case 0x2E:
                case 0x72: {
                    s32 t;
                    if (s[0x142E] != 0 && (*(f32 *)(s23 + 0x44) > 0.9f || s23[0x42] != 0xFF)) {
                        s[0x142E] = 0;
                    }
                    if (s[0x378] != 0 && *(s16 *)(s + 0x2DC) == 0) {
                        SetState_00656F28(s, 0x78);
                        break;
                    }
                    if (*(s16 *)(s + 0x2DE) >= 7) {
                        if ((!DecEq_00656F28(s + 0x19E8, 0x12) || s[0x1A09] == 0) &&
                            *(f32 *)(s + 0x2AC) > 1.35f && hero_ground_ahead_mp(s) == 0) {
                            SetState_00656F28(s, 6);
                            break;
                        }
                    }
                    t = *(s16 *)(s + 0x32C) ? 1 : 9;
                    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), t, 0,
                                          *(void **)(s + 0x2534)) != 0 &&
                        !(*(s16 *)(s + 0x2DE) >= 8 && *(s16 *)(s + 0x330) == 0)) {
                        hero_stick_move_mp(s, 0, 1.0f);
                        if (func_L39_0062AFF0(s, t, 1) == 0) {
                            if (*(f32 *)(s + 0x2468) > 0.85f) {
                                if (*(s16 *)(s + 0x3E4) != 0 ||
                                    (*(s32 *)(s + 0x1310) == 1 &&
                                     pad_pressed_within(0x28, 2, 0, *(void **)(s + 0x2534)) != 0 &&
                                     hero_held_item_mp(s) != 0xA)) {
                                    if (!DecEq_00656F28(s + 0x19E4, 0x10)) {
                                        SetState_00656F28(s, 7);
                                        break;
                                    }
                                }
                                SetState_00656F28(s, 9);
                            } else {
                                SetState_00656F28(s, 7);
                            }
                        }
                        break;
                    }
                    if (*(s16 *)(s + 0x2DE) == 0) {
                        s32 n;

                        if (s[0x372] == 0 ||
                            (*(f32 *)(s + 0x1A4) < 0.033333335f && *(f32 *)(s + 0x2B0) < 0.08726646f)) {
                            if ((*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(4, *(s32 *)(s + 0x2544))) &&
                                *(s32 *)(s + 0x2F0) > 0 &&
                                (mp_player_settings_us.bA4[*(s32 *)(s + 0x2544)] != 2 || *(s32 *)(s + 0x478) == 3)) {
                                if (!DecEq_00656F28(s + 0x19E6, 0x14) &&
                                    (*(MpHeroMethods **)(s + 0x14))->f44(s) == 0) {
                                    SetState_00656F28(s, 1);
                                    break;
                                }
                            }
                        }
                        if ((*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544))) &&
                            !(pad_buttons_latest_mp(*(u8 **)(s + 0x2534)) & 0x10)) {
                            SetState_00656F28(s, 4);
                            break;
                        }
                        n = hero_strafe_facing_away_mp(s, 0.034906585f);
                        if (DecEq_00656F28(s + 0x19E4, 2)) {
                            if ((*(f32 *)(s + 0x2468) < 0.17f || *(s16 *)(s + 0x320) != 0) && n == 0 &&
                                (*(s32 *)(s + 0x1430) == 0 || fabs_asm(*(f32 *)(s + 0xFD8)) < 0.017453292f)) {
                                if (hero_stand_fire_anim_start_mp(s) == 0) {
                                    if (s[0x1A07] == 0 || *(s32 *)(s + 0x3FC) >= 3) {
                                        if ((*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1) != 0) {
                                            func_003BF640(s + 0x190, 0.025000002f);
                                            if (*(f32 *)(s + 0xFB4) > 0.025000002f) {
                                                *(f32 *)(s + 0xFB4) = 0.025000002f;
                                            }
                                            hero_anim_set_mp(s, hero_fire_sequence_mp(s, 1), 0, 0, -1.0f);
                                        }
                                    } else {
                                        func_L39_0062B258(s);
                                    }
                                }
                            } else {
                                func_L39_0062B258(s);
                            }
                        }
                    }
                }
                    break;
                case 0x7D: {
                    u8 f;
                    f32 x;
                    f = 0;
                    if (*(s16 *)(s + 0x2D8) != 0) {
                        f = 1;
                    }
                    if (*(s32 *)(s + 0x2F0) >= 0x3D) {
                        f = 1;
                    }
                    if (s[0x1A07] != 0) {
                        f = 1;
                    }
                    if (f != 0) {
                        if (Dec3_00656F28(s + 0x1A26) != 0) {
                            s32 st = 1;

                            Set3_00656F28(s + 0x1A2C, st);
                        }
                        if (mp_player_settings_us.bA4[*(s32 *)(s + 0x2544)] == 1) {
                            Push_00656F28(s);
                        }
                        /* returns func_L39_005F33E0's s32 (a tail call); retail's registers after it show it */
                ((s32 (*)(void *, s32, s32))hero_play_sound_mp)(s, 9, 0);
                        *(s16 *)(s + 0x320) = 0x1E;
                        (*(MpHeroMethods **)(s + 0x14))->f34(s, 3, 0, 0, 1);
                        hero_anim_set_mp(s, 6, 4, 0, 11.0f);
                    } else {
                        V4_00656F28 p0;
                        V4_00656F28 p1;
                        V4_00656F28 c;

                        if (s[0x216] != 0) {
                            x = func_00388770(s + 0x140);
                            if (x < func_00388770(s + 0x120) * 0.75f || hero_probe_forward_mp(s, 1.0f, 1.25f, 0) != 0) {
                                if (mp_player_settings_us.bA4[*(s32 *)(s + 0x2544)] == 1) {
                                    func_00388830(&p0, s + 0x40, *(f32 *)(s + 0x132C));
                                    vec_add_ab(&p0, &p0, s + 0xA0);
                                    fps_cam_reset(s + 0x11A0, &p0, *(f32 *)(s + 0xB8), 0.0f);
                                }
                                SetState_00656F28(s, 0x79);
                                break;
                            }
                        }
                        *(u128_t *)&c = 0;
                        c.x = -0.083333336f;
                        func_003BDA38(*(void **)(s + 0x2524), 0x16, &p0);
                        func_003BDA38(*(void **)(s + 0x2524), 0x17, &p1);
                        func_L39_005CD310(*(void **)(s + 0x2524), &p0, &c, &D_001DAA80_sda_00654650, 1);
                        func_L39_005CD310(*(void **)(s + 0x2524), &p0, &c, &D_001DAA90_sda_00654650, 1);
                        func_L39_005CD310(*(void **)(s + 0x2524), &p1, &c, &D_001DAA80_sda_00654650, 1);
                        func_L39_005CD310(*(void **)(s + 0x2524), &p1, &c, &D_001DAA90_sda_00654650, 1);
                    }
                    }
                    break;
                case 0x64:
                    if (func_00388800(s + 0xA0, s + 0x13C0) < 0.2f) {
                        if (*(f32 *)(s + 0x1A0) < 0.045f &&
                            func_00389468(*(f32 *)(s + 0xB8), *(f32 *)(s + 0x13CC)) < 0.034906585f) {
                            SetState_00656F28(s, 0x66);
                        }
                    } else {
                        func_L39_0062B258(s);
                    }
                    break;
                case 0x65:
                    if (*(s32 *)(s + 0x618) & 2) {
                        SetState_00656F28(s, 0x64);
                    }
                    break;
                case 0x66:
                    if (*(s32 *)(s + 0x13D4) == 0) {
                        if ((*(s32 *)(s + 0x618) & 2) || *(s32 *)(s + 0x13D0) != 0) {
                            (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 1, 0, 1);
                        }
                        if (*(s32 *)(s + 0x13D4) == 0 && func_00388800(s + 0xA0, s + 0x13C0) > 0.2f) {
                            SetState_00656F28(s, 0x64);
                        }
                    }
                    break;
                case 0x7A:
                    if (*(f32 *)(s + 0xA8) < *(f32 *)(s + 0x2C4) - 1.2f || *(s32 *)(s + 0x2F0) >= 0x97) {
                        hero_die_mp(s, 1);
                        return;
                    }
                    break;
                case 0x6F:
                    if ((f32)hero_attack_table_l39_us[*(s16 *)(s + 0x107C)].f18 < *(f32 *)(s + 0x628)) {
                        SetState_00656F28(s, 0);
                    }
                    break;
                case 0x3: {
                    f32 x;
                    if ((*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(4, *(s32 *)(s + 0x2544))) &&
                        *(s32 *)(s + 0x2F0) > 0 &&
                        (mp_player_settings_us.bA4[*(s32 *)(s + 0x2544)] != 2 || *(s32 *)(s + 0x478) == 3)) {
                        if (!DecEq_00656F28(s + 0x19E6, 0x14) &&
                            (*(MpHeroMethods **)(s + 0x14))->f44(s) == 0) {
                            SetState_00656F28(s, 1);
                            break;
                        }
                    }
                    if (*(s16 *)(s + 0x320) == 0 &&
                        (*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A4) & hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)))) {
                        SetState_00656F28(s, 7);
                        break;
                    }
                    if (*(s16 *)(s + 0x320) == 0 && (*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544))) &&
                        !(pad_buttons_latest_mp(*(u8 **)(s + 0x2534)) & 0x10)) {
                        SetState_00656F28(s, 4);
                        break;
                    }
                    if (*(s16 *)(s + 0x2DE) >= 9 && *(f32 *)(s + 0x2AC) > 0.3f) {
                        SetState_00656F28(s, 6);
                        break;
                    }
                    if (*(s32 *)(s + 0x618) & 2) {
                        SetState_00656F28(s, 0);
                        break;
                    }
                    x = *(f32 *)(s + 0x2468);
                    if (x > 0.2f && *(s16 *)(s + 0x320) == 0) {
                        if (*(f32 *)(s + 0xFB4) == 0.0f) {
                            (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                        } else if (x > 0.5f) {
                            SetState_00656F28(s, 2);
                        }
                    }
                }
                    break;
                case 0x4: {
                    if ((*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(4, *(s32 *)(s + 0x2544))) &&
                        *(s32 *)(s + 0x2F0) > 0 &&
                        (mp_player_settings_us.bA4[*(s32 *)(s + 0x2544)] != 2 || *(s32 *)(s + 0x478) == 3)) {
                        if (!DecEq_00656F28(s + 0x19E6, 0x14) &&
                            (*(MpHeroMethods **)(s + 0x14))->f44(s) == 0) {
                            (*(MpHeroMethods **)(s + 0x14))->f34(s, 1, 0, 0, 1);
                            break;
                        }
                    }
                    if (*(s32 *)(s + 0x2F0) >= 0xC &&
                        (!(*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544))) ||
                         *(s16 *)(s + 0x320) != 0)) {
                        (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                        hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, -2.0f);
                    } else {
                        if (s[0x378] != 0 && *(s16 *)(s + 0x2DC) == 0) {
                            SetState_00656F28(s, 0x78);
                            break;
                        }
                        if (hero_crouch_jump_check_mp(s) == 0) {
                            if (pad_pressed_within(0x80, 0xF, 0, *(void **)(s + 0x2534)) != 0 && s[0x46A] == 0 &&
                                *(s32 *)(s + 0x478) == 0xA) {
                                if (*(s32 *)(s + 0x251C) != 0) {
                                    hero_drop_flag_mp_us(s, 0);
                                } else {
                                    SetState_00656F28(s, 0x15);
                                }
                            }
                            if (*(s16 *)(s + 0x2DE) >= 9 &&
                                (!DecEq_00656F28(s + 0x19E7, 8) || *(s32 *)(s + 0x2F0) >= 0xF)) {
                                SetState_00656F28(s, 6);
                            }
                        }
                    }
                }
                    break;
                case 0x2B:
                    if (!(*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & *(s32 *)(s + 0x460)) &&
                        *(s32 *)(s + 0x2F0) >= 0xB) {
                        SetState_00656F28(s, 0x2C);
                        *(f32 *)(s + 0x15C4) = 0.0019444445f;
                        *(f32 *)(s + 0x15C0) = 0.0075000003f;
                    }
                    break;
                case 0x17:
                    if (*(f32 *)(s + 0x628) > 13.5f) {
                        (*(MpHeroMethods **)(s + 0x14))->f34(s, 0x18, 0, 0, 1);
                    }
                    break;
                case 0x18:
                    if ((*(s32 *)(s + 0x618) & 2) && (*(u8 **)(s + 0x2524))[0x43] == 0x20) {
                        hero_anim_set_mp(s, 0x21, 0, 0, 6.0f);
                    }
                    hero_stick_move_mp(s, 0, 1.0f);
                    if (hero_ledge_search_mp(s, s + 0xA0, s + 0xB0, 0) == 0) {
                        SetState_00656F28(s, 6);
                        *(s16 *)(s + 0x308) = 0xA;
                        break;
                    }
                    if ((*(f32 *)(s + 0x2468) > 0.5f &&
                         pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 9, 0,
                                           *(void **)(s + 0x2534)) != 0 &&
                         func_00389468(*(f32 *)(s + 0xFD0), *(f32 *)(s + 0xB8)) > 2.3561945f) ||
                        (*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A4) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544)))) {
                        SetState_00656F28(s, 6);
                        s[0x1A0B] = 1;
                        *(s16 *)(s + 0x308) = 0xA;
                        break;
                    }
                    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 0x11, 0,
                                          *(void **)(s + 0x2534)) != 0) {
                        SetState_00656F28(s, 0x1B);
                        break;
                    }
                    if (*(f32 *)(s + 0x2468) > 0.5f &&
                        func_00389468(*(f32 *)(s + 0xFD0),
                                      func_00389380(*(f32 *)(s + 0xB8), 1.5707964f)) < 0.7853982f) {
                        if (Step_00656F28(s, 1.5707964f) != 0) {
                            SetState_00656F28(s, 0x19);
                            break;
                        }
                    } else if (*(f32 *)(s + 0x2468) > 0.5f &&
                               func_00389468(*(f32 *)(s + 0xFD0),
                                             func_00389380(*(f32 *)(s + 0xB8), -1.5707964f)) < 0.7853982f) {
                        if (Step_00656F28(s, -1.5707964f) != 0) {
                            SetState_00656F28(s, 0x1A);
                            break;
                        }
                    }
                    break;
                case 0x19:
                case 0x1A:
                    St19_00656F28(s);
                    break;
                case 0x78:
                    if (s[0x1A14] != 0 && *(s32 *)(s + 0x2F0) >= 0x12D) {
                        hero_take_damage_mp(s, 0xF);
                        (*(MpHeroMethods **)(s + 0x14))->f34(s, 0x76, 0, 0, 0);
                        hero_die_mp(s, 1);
                    }
                    if (s[0x378] == 0) {
                        if (*(s16 *)(s + 0x2DE) != 0) {
                            SetState_00656F28(s, 6);
                        } else {
                            SetState_00656F28(s, 0);
                        }
                    }
                    break;
                case 0x6:
                case 0x2C: {
                    s32 v;
                    if (Dec_00656F28(s + 0x19E5) == 0 &&
                        (*(s32 *)(s + 0x2F0) >= 0x12 || *(f32 *)(s + 0x2AC) > 1.75f)) {
                        hero_anim_set_mp(s, 0xB, 0, 0, 16.0f);
                        Set_00656F28(s + 0x19E5, 1);
                        if (DecEq_00656F28(s + 0x19E4, 0x2C)) {
                            *(s32 *)(s + 0x2450) = 7;
                        } else {
                            *(s32 *)(s + 0x2450) = 0;
                        }
                    }
                    if (*(s16 *)(s + 0x2DE) == 0) {
                        hero_landing_sound_mp(s);
                        if (*(f32 *)(s + 0x148) < -0.15f) {
                            *(f32 *)(s + 0x148) = -0.15f;
                        }
                        if (*(f32 *)(s + 0x128) < -0.15f) {
                            *(f32 *)(s + 0x128) = -0.15f;
                        }
                        if ((u8)LeF_00656F28(s + 0x2476, 0.0f)) {
                            SetState_00656F28(s, 0x39);
                            break;
                        }
                        v = *(s32 *)(s + 0x2CC) == 0;
                        if (*(s32 *)(s + 0x2F0) >= 0x5A) {
                            if ((*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1) != 0) {
                                hero_anim_set_mp(s, 0xC, 4, 0, 6.0f);
                            }
                            if (v != 0) {
                                *(s16 *)(s + 0x320) = 0x16;
                            }
                            func_L32_004F9470_00654650(s, 0xA, 4, 0, 1, 0.022f, 0.004f);
                        } else if (DecEq_00656F28(s + 0x19E5, 1)) {
                            if ((*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1) != 0) {
                                hero_anim_set_mp(s, 0xC, 9, 0, -1.0f);
                            }
                            hero_set_up_component_mp(s, s + 0x190, s + 0x190, 0.0f);
                            func_003BF640(s + 0x190, 0.116666675f);
                            *(s16 *)(s + 0x320) = 7;
                            if (DecEq_00656F28(s + 0x19E7, 0x2C)) {
                                *(s16 *)(s + 0x320) = 0xA;
                            }
                            if (v != 0 && *(s32 *)(s + 0x2F0) >= 0x33) {
                                *(s16 *)(s + 0x320) = 0x12;
                            }
                            func_L32_004F9470_00654650(s, 0xA, 2, 0, 1, 0.019f, 0.002f);
                        } else {
                            if (*(f32 *)(s + 0x2468) > 0.5f && *(s16 *)(s + 0x320) == 0) {
                                (*(MpHeroMethods **)(s + 0x14))->f34(s, 2, 1, 0, 1);
                                func_L32_004F9470_00654650(s, 7, 2, 0, 1, 0.016f, 0.002f);
                            } else if (*(f32 *)(s + 0x1A4) > 0.050000004f) {
                                if ((*(MpHeroMethods **)(s + 0x14))->f34(s, 3, 0, 0, 1) != 0) {
                                    hero_anim_set_mp(s, 6, 0, 0, 12.0f);
                                    func_003BF640(s + 0x190, 0.12833333f);
                                }
                            } else {
                                (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 1, 0, 1);
                                func_L32_004F9470_00654650(s, 5, 2, 0, 1, 0.016f, 0.002f);
                            }
                        }
                    } else {
                        if (!(u8)LeF_00656F28(s + 0x2476, 0.0f)) {
                            if (*(s16 *)(s + 0x330) >= 0x15) {
                                if (func_L39_0062AFF0(s, *(s16 *)(s + 0x32C) ? 1 : 6, 0) != 0) {
                                    break;
                                }
                                if (s[0x1A14] != 0) {
                                    V4_00656F28 v0;
                                    V4_00656F28 v1;
                                    s32 i;
                                    f32 x;

                                    for (i = 0; i < 10; i++) {
                                        func_0019D640(s[0x44ED]);
                                        if (i < 4) {
                                            x = (f32)i * 1.5707964f;
                                        } else {
                                            x = func_L39_005B25C8_00654650();
                                        }
                                        func_00389158(&v0, s + 0x20, s + 0x40, x);
                                        func_00388830(&v0, &v0, 0.3f);
                                        func_00388830(&v1, &v0, 0.75f);
                                        vec_add_ab(&v1, &v1, s + 0xE0);
                                        if (func_003CE740(s + 0xE0, &v1, 2, 0, 0) == 0) {
                                            func_003886E8(&v0, &v0, -1.0f);
                                            *(u128_t *)(s + 0x15A0) = *(u128_t *)&v0;
                                            break;
                                        }
                                    }
                                }
                            }
                            if (*(s32 *)(s + 0x1568) != 0) {
                                SetState_00656F28(s, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x76:
                    if (*(s32 *)(s + 0x2F0) >= 0x79) {
                        hero_die_mp(s, 1);
                        return;
                    }
                    break;
                case 0x7:
                case 0x9:
                case 0xA:
                case 0xB:
                case 0xC:
                case 0xD:
                case 0xE:
                case 0xF:
                case 0x10:
                case 0x11:
                case 0x12:
                case 0x1B:
                case 0x38:
                case 0x68:
                case 0x70:
                case 0x83: {
                    s32 v;
                    s32 t;
                    s16 h;
                    s32 u;
                    s32 c;
                    s32 e;
                    s32 w;
                    if (s[0x153E] != 0) {
                        s32 n = hero_flip_window_us(s);

                        if (n > 0 && (*(s32 *)(s + 0x2F0) < n || s[0x14AC] != 0) && *(s32 *)(s + 0x2D0) != 0) {
                            if (!DecEq_00656F28(s + 0x19E4, 0xB) ||
                                pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 7, 0,
                                                  *(void **)(s + 0x2534)) != 0) {
                                v = 1;
                                if (DecEq_00656F28(s + 0x19E4, 0x1B) || s[0x14AC] != 0) {
                                    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 7, 0,
                                                          *(void **)(s + 0x2534)) == 0) {
                                        v = 0;
                                    }
                                }
                                if (mp_player_settings_us.bA4[*(s32 *)(s + 0x2544)] == 2) {
                                    if (s[0x3E7] == 3) {
                                        v = 0;
                                    }
                                }
                                if (DecEq_00656F28(s + 0x19E4, 0xB)) {
                                    if (s[0x14AC] == 0) {
                                        v = 0;
                                    }
                                }
                                if (v != 0 && pad_pressed_within(0x1F000, 5, 0, *(void **)(s + 0x2534)) != 0 &&
                                    (*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544)))) {
                                    SetState_00656F28(s, 0xB);
                                    break;
                                }
                            }
                        }
                    }
                    if (DecEq_00656F28(s + 0x19E4, 0x1B) && *(s32 *)(s + 0x2F0) >= 0x15 && *(f32 *)(s + 0x208) > 0.7f) {
                        s[0x1A0B] = 0;
                        s[0x1A0C] = 0;
                    }
                    if (*(s16 *)(s + 0x152A) < *(s32 *)(s + 0x2F0)) {
                        if (s[0x14AC] == 0) {
                            SetState_00656F28(s, 6);
                            break;
                        }
                    } else if (s[0x14AC] == 0 && (DecEq_00656F28(s + 0x19E4, 0xA) || DecEq_00656F28(s + 0x19E4, 0x10))) {
                        if (*(f32 *)(s + 0x208) < 0.9f && s[0x216] != 0 && func_00388770(s + 0x120) > 0.116666675f) {
                            f32 x = func_00388770(s + 0x140);

                            if (x < func_00388770(s + 0x120) * 0.5f && *(s32 *)(s + 0x1568) == 0 &&
                                *(f32 *)(s + 0x2AC) < 2.0f) {
                                SetState_00656F28(s, 0x79);
                                break;
                            }
                        }
                    }
                    w = 0;
                    if (DecEq_00656F28(s + 0x19E4, 0xE) && *(f32 *)(s + 0x628) < 35.0f) {
                        w = 1;
                    }
                    h = *(s16 *)(s + 0x14BC);
                    t = *(s32 *)(s + 0x2F0);
                    if (h < t) {
                        if (t == h + 1) {
                            if (s[0x14AD] != 0) {
                                f32 x = (f32)(*(s32 *)(s + 0x1440) - t);

                                if (x > 0.0f) {
                                    hero_anim_speed_to_frame_mp(s, *(f32 *)(s + 0x1448), x, *(f32 *)(s + 0x1524), -1.0f);
                                }
                            } else if (!DecEq_00656F28(s + 0x19E4, 0xE)) {
                                hero_jump_apex_mp(s, s + 0xA0, s + 0x120, &n30, *(f32 *)(s + 0x1530));
                                hero_anim_speed_to_frame_mp(s, *(f32 *)(s + 0x14D8), (f32)n30, *(f32 *)(s + 0x1524), -1.0f);
                                if (*(f32 *)(s + 0x610) > 1.5f) {
                                    *(f32 *)(s + 0x610) = 1.5f;
                                }
                            }
                            break;
                        }
                        if (s[0x14AD] != 0 && t >= *(s32 *)(s + 0x1440) && t < *(s32 *)(s + 0x1444)) {
                            f32 x = (f32)(*(s32 *)(s + 0x1450) - *(s32 *)(s + 0x1440));
                            if (x > 0.0f) {
                                hero_anim_speed_to_frame_mp(s, *(f32 *)(s + 0x14D8), x, *(f32 *)(s + 0x1524), -1.0f);
                            }
                            break;
                        }
                        if (*(s32 *)(s + 0x2C8) == 1) {
                            hero_water_splash_mp_us(s, 3, 0x18, 1);
                        }
                        if (s[0x14AC] != 0) {
                            s[0x14AC]++;
                        } else if (*(s16 *)(s + 0x2DE) == 0 && s[0x14AE] != 0 && w == 0) {
                            hero_landing_sound_mp(s);
                            s[0x14AC] = 1;
                            if (*(f32 *)(s + 0x2468) < 0.2f && *(f32 *)(s + 0xFB4) > 0.041666668f) {
                                *(f32 *)(s + 0xFB4) = 0.041666668f;
                            }
                            func_L32_004F9470_00654650(s, 5, 2, 0, 1, 0.016f, 0.002f);
                            if (w == 0) {
                                s32 k = (s32)*(f32 *)(s + 0x14E0) + 2;

                                if (*(f32 *)(s + 0x628) < *(f32 *)(s + 0x14DC) - 1.5f) {
                                    hero_anim_set_mp(s, hero_body_anim_id_mp(s, s23[0x43]), k, 0, 7.0f);
                                }
                            }
                        }
                        if (s[0x14AC] != 0) {
                            *(f32 *)(s + 0x610) = 1.0f;
                        } else if (s[0x14AE] != 0) {
                            if (s23[0x41] < (s32)*(f32 *)(s + 0x14E0)) {
                                if (DecEq_00656F28(s + 0x19E4, 0xE) && *(f32 *)(s + 0x628) < 37.0f) {
                                    func_003BEBF8(s + 0x610, 1.0f, 0.15f);
                                } else {
                                    *(s16 *)(s + 0x14BE) = hero_ticks_to_land_mp(s, 60.0f, *(f32 *)(s + 0x1530), -1.0f);
                                    hero_anim_speed_to_frame_mp(s, *(f32 *)(s + 0x14DC), (f32)*(s16 *)(s + 0x14BE),
                                                      *(f32 *)(s + 0x1524), 0.2f);
                                }
                                if (w == 0) {
                                    s32 k = (s32)*(f32 *)(s + 0x14E0) + 2;

                                    if (*(f32 *)(s + 0x610) > 1.8f) {
                                        hero_anim_set_mp(s, hero_body_anim_id_mp(s, s23[0x43]), k, 0,
                                                          (f32)(*(s16 *)(s + 0x14BE) + 3));
                                    }
                                }
                                if (*(f32 *)(s + 0x610) < 0.2f) {
                                    *(f32 *)(s + 0x610) = 0.2f;
                                }
                                if (*(f32 *)(s + 0x610) > 2.7f) {
                                    *(f32 *)(s + 0x610) = 2.7f;
                                }
                            }
                            if (DecEq_00656F28(s + 0x19E4, 9) && *(f32 *)(s + 0x14DC) - *(f32 *)(s + 0x628) > 6.0f &&
                                (hero_body_anim_id_mp(s, s23[0x42]) == 8 || hero_body_anim_id_mp(s, s23[0x42]) == 9) &&
                                s23[0x42] == s23[0x43] &&
                                *(f32 *)(s + 0xFB0) < mp_hero_state_tuning_us.f10[0] * 0.016666668f * 0.1f &&
                                *(f32 *)(s + 0x1A4) < 0.041666668f) {
                                f32 x = 9.0f / *(f32 *)(s + 0x610);

                                if (x > 10.0f) {
                                    x = 10.0f;
                                }
                                hero_anim_set_mp(s, 7, ((s32)*(f32 *)(s + 0x628) + 4) / 2, 0, x);
                                Set_00656F28(s + 0x19E4, 7);
                            }
                            if ((s32)*(f32 *)(s + 0x628) == (s32)*(f32 *)(s + 0x14DC)) {
                                *(f32 *)(s + 0x610) = 0.0f;
                            }
                        }
                        if (s[0x14AC] != 0 && DecEq_00656F28(s + 0x19E4, 0xA)) {
                            if ((*(MpHeroMethods **)(s + 0x14))->f34(s, 3, 0, 0, 1) != 0) {
                                hero_anim_set_mp(s, 5, 0, 0, -2.0f);
                                func_003886E8(s + 0x190, s + 0x190, 0.8f);
                            }
                        } else if (s[0x14AC] != 0 && s[0x378] == 0 && *(s16 *)(s + 0x320) == 0 &&
                                   pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 8, 0,
                                                     *(void **)(s + 0x2534)) != 0 &&
                                   *(s16 *)(s + 0x2DE) < 4) {
                            if (*(s16 *)(s + 0x3E4) != 0 ||
                                (*(s32 *)(s + 0x1310) == 1 && pad_pressed_within(0x28, 2, 0, *(void **)(s + 0x2534)) != 0 &&
                                 hero_held_item_mp(s) != 0xA)) {
                                if (!DecEq_00656F28(s + 0x19E4, 0x10) && *(f32 *)(s + 0x2468) > 0.9f &&
                                    hero_push_direction_mp(s) != 2 &&
                                    (mp_player_settings_us.bA4[*(s32 *)(s + 0x2544)] != 2 || s[0x3E7] != 3)) {
                                    SetState_00656F28(s, 0xB);
                                    break;
                                }
                            }
                            if (*(f32 *)(s + 0xFB0) > mp_hero_state_tuning_us.f4[0] &&
                                func_00389468(*(f32 *)(s + 0xFD0), *(f32 *)(s + 0xB8)) < 1.0471976f &&
                                mp_hero_state_tuning_us.f10[0] * 0.016666668f * 0.85f < *(f32 *)(s + 0x1A4)) {
                                SetState_00656F28(s, 9);
                            } else {
                                SetState_00656F28(s, 7);
                            }
                        } else {
                            if (s[0x14AC] >= 2 && !DecEq_00656F28(s + 0x19E4, 0xA)) {
                                hero_ground_state_choose_mp_us(s);
                            } else if (s[0x14AE] != 0 && *(s32 *)(s + 0x2F0) >= *(s16 *)(s + 0x153A) &&
                                       *(f32 *)(s + 0x2AC) > *(f32 *)(s + 0x1520)) {
                                SetState_00656F28(s, 6);
                            }
                            if (DecEq_00656F28(s + 0x19E4, 0x10) && *(s32 *)(s + 0x2F0) >= 0x3D &&
                                *(f32 *)(s + 0x2AC) > 1.5f) {
                                SetState_00656F28(s, 6);
                                break;
                            }
                            e = 0;
                            if (DecEq_00656F28(s + 0x19E4, 7) || DecEq_00656F28(s + 0x19E4, 9) ||
                                DecEq_00656F28(s + 0x19E4, 0x11)) {
                                e = 1;
                            }
                            if (DecB_00656F28(s + 0x310) && s[0x14AC] == 0 && e != 0 &&
                                (!DecEq_00656F28(s + 0x19E4, 0x11) || *(s32 *)(s + 0x2F0) >= 0x1A)) {
                                u = 7;
                                /* the same value in both cases, on both discs (retail's movz) */
                                if (DecEq_00656F28(s + 0x19E4, 0x11)) {
                                    u = 7;
                                }
                                if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), u, &n34,
                                                      *(void **)(s + 0x2534)) != 0 &&
                                    n34 < *(s32 *)(s + 0x2F0)) {
                                    SetState_00656F28(s, 0x11);
                                    break;
                                }
                            }
                            if (DecEq_00656F28(s + 0x19E4, 0xA) || DecEq_00656F28(s + 0x19E4, 0x10)) {
                                if (*(s32 *)(s + 0x2F0) >= 0x1A && *(s16 *)(s + 0x2DA) != 0) {
                                    *(s16 *)(s + 0x1536) = 0x14;
                                }
                            }
                            /* retail evaluates a state test here whose body has no effect */
                            if (DecEq_00656F28(s + 0x19E4, 0xD)) {
                                c = 0;
                            }
                            if (DecEq_00656F28(s + 0x19E4, 0xE) && *(f32 *)(s + 0x2AC) > 4.0f) {
                                if (s[0x14AE] == 0 && *(f32 *)(s + 0x610) < 1.3f) {
                                    func_003BEBF8(s + 0x610, 1.3f, 0.1f);
                                }
                                *(s16 *)(s + 0x1536) = 0x11;
                            }
                            c = *(s32 *)(s + 0x2F0) - 4;
                            if (c <= 1) {
                                c = 2;
                            }
                            if (c >= 0x1F) {
                                c = 0x1E;
                            }
                            if (!(*(unsigned long *)(s + 0x14A8) & ((unsigned long)0xFF0000FF << 32))) {
                                if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), c, 0,
                                                      *(void **)(s + 0x2534)) != 0 ||
                                    DecEq_00656F28(s + 0x19E4, 0xE) || DecEq_00656F28(s + 0x19E4, 0xF) ||
                                    DecEq_00656F28(s + 0x19E4, 0xD)) {
                                    if (!DecEq_00656F28(s + 0x19E4, 0xE) && s[0x1A07] == 0 &&
                                        (s[0x378] == 0 || !(*(f32 *)(s + 0x2AC) < 0.4f)) && s[0x153F] != 0 &&
                                        *(s32 *)(s + 0x2F0) >= 0xF &&
                                        (s[0x14AE] == 0 ||
                                         (*(f32 *)(s + 0x2AC) > 0.7f &&
                                          fabs_asm(hero_up_component_mp(s, s + 0x120)) < 0.0966666713f))) {
                                        SetState_00656F28(s, 0xE);
                                    }
                                }
                            }
                            if (*(s32 *)(s + 0x1568) != 0 && !DecEq_00656F28(s + 0x19E4, 0xB)) {
                                SetState_00656F28(s, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x16:
                    if (*(f32 *)(s + 0x628) > 12.5f && *(s16 *)(s + 0x2DE) != 0 && *(f32 *)(s + 0x2AC) > 1.0f) {
                        SetState_00656F28(s, 6);
                        break;
                    }
                    if (*(s32 *)(s + 0x2F0) >= 0x1C) {
                        if ((u8)LeF_00656F28(s + 0x2476, 0.0f)) {
                            SetState_00656F28(s, 0x39);
                        } else if (s[0x2500] != 0) {
                            SetState_00656F28(s, 0x1D);
                        } else {
                            (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                        }
                    }
                    break;
                case 0x8E:
                    if (*(s32 *)(s + 0x618) & 2) {
                        hero_anim_set_mp(s, 0x41, 0, 0, 2.0f);
                    }
                    if (*(s32 *)(s + 0x2F0) >= 0x3D) {
                        hero_die_mp(s, 0);
                    }
                    break;
                case 0x1:
                case 0x1D: {
                    u8 f;
                    u8 g;
                    u8 h;
                    s32 t;
                    if (s[0x24FE] != 0) {
                        if (*(f32 *)(s + 0x628) > 34.0f) {
                            s[0x24FE] = 0;
                        }
                        if (s[0x1A14] != 0 && hero_anim_passed_frame_mp(s, 32.0f) != 0) {
                            hero_throw_item_mp(s);
                        }
                    } else {
                        if (hero_body_anim_id_mp(s, s23[0x43]) != hero_fire_sequence_mp(s, 0) && (*(s32 *)(s + 0x618) & 2)) {
                            f = 0;
                            if (s[0x1A07] != 0 && s[0x1A05] != 0 &&
                                ((*(u8 **)(s + 0x2524))[0x43] == *(s32 *)(s + 0x2448) || *(s32 *)(s + 0x748) != 0)) {
                                f = 1;
                            }
                            if (f == 0) {
                                s[0x1A07] = 0;
                                if (s[0x24FD] != 0) {
                                    hero_anim_set_mp(s, 0xD, 0, 0, 8.0f);
                                } else {
                                    hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, -2.0f);
                                }
                            }
                        }
                        if (s[0x1A05] == 0 || s[0x1A0A] != 0) {
                            if (s[0x24FD] == 0 &&
                                (*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544))) &&
                                *(s16 *)(s + 0x320) == 0) {
                                hero_anim_set_mp(s, 0xD, 0, 0, 8.0f);
                                s[0x24FD] = 1;
                                hero_count_crouch_near_players_mp((O_00656DB0 *)s);
                            } else if (!(*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) &
                                         hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544)))) {
                                g = (*(u8 **)(s + 0x2524))[0x43];
                                if (g != 0 && g != 3) {
                                    s[0x24FD] = 0;
                                }
                            }
                        }
                        if (!(*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(4, *(s32 *)(s + 0x2544)))) {
                            if ((*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544))) &&
                                !(pad_buttons_latest_mp(*(u8 **)(s + 0x2534)) & 0x10) && *(s16 *)(s + 0x320) == 0) {
                                SetState_00656F28(s, 4);
                            } else {
                                (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                                if (s[0x1A07] == 0 || (hero_held_item_mp(s) != 6 && hero_held_item_mp(s) != 0xC)) {
                                    s32 k;

                                    t = hero_fire_sequence_mp(s, 1);
                                    k = (*(u8 **)(s + 0x2524))[0x43] == 0x1A ? 12 : 8;
                                    if ((*(u8 **)(s + 0x2524))[0x43] != t) {
                                        hero_anim_set_mp(s, t, 0, 0, (f32)k);
                                    }
                                }
                            }
                            D_001D6D98_sda_00654650 = 0;
                        }
                    }
                }
                    break;
                case 0x1F:
                    if (*(s32 *)(s + 0x450) != 0 && *(s32 *)(s + 0x61C) == 0 && *(f32 *)(s + 0x628) > 20.0f) {
                        (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                    }
                    break;
                case 0x22:
                    if (*(f32 *)(s + 0x628) > 19.0f &&
                        pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)(s + 0x2544)), 0xB, 0, *(void **)(s + 0x2534)) != 0) {
                        if (*(s32 *)(*(u8 **)(s + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544))) {
                            hero_crouch_jump_check_mp(s);
                        } else {
                            SetState_00656F28(s, 7);
                        }
                    } else if (*(f32 *)(s + 0x628) >= 21.0f) {
                        (*(MpHeroMethods **)(s + 0x14))->f34(s, 0, 0, 0, 1);
                    }
                    break;
                }
            }
        }
    }
    if (a != Dec_00656F28(s + 0x19E6)) {
        hero_loop_sounds_stop_mp(s);
    }
    if (b != Dec_00656F28(s + 0x19E5)) {
        *(s32 *)(s + 0x2F8) = 0;
    }
    if (fp != s23[0x43]) {
        *(s32 *)(s + 0x2FC) = 0;
    }
}
/* localdecomp:end func_L39_00654650 */
