#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/globals_hero.h"
#include "structs/globals_ui.h"
#include "structs/hero_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0065F168 */


typedef struct O2534_00661A40 {
    u8 pad0[0x56C];
    void (*unk_56C)(void *, u8 *, s32, void *);
    u8 *unk_570;
} O2534_00661A40;


typedef struct O4_00661A40 {
    u8 pad0[0x38];
    s32 unk_38;
} O4_00661A40;


typedef struct HeroSpawnRecord {
    s32 unk_00;
    u8 pad4[0x10];
    void *vt;
    u8 pad18[0x8];
    vu0_v4 unk_20;
    u8 pad30[0x10];
    vu0_v4 unk_40;
    u8 pad50[0x50];
    vu0_v4 unk_A0;
    vu0_v4 unk_B0;
    u8 padC0[0x20];
    f32 unk_E0[4];
    u8 padF0[0xF0];
    f32 unk_1E0;
    f32 unk_1E4;
    u8 pad1E8[0xC];
    f32 unk_1F4;
    u8 pad1F8[0x134];
    s16 unk_32C;
    u8 pad32E[0xF6];
    u8 *unk_424;
    u8 pad428[0x50];
    s32 unk_478;
    u8 pad47C[0xD24];
    u8 o11A0[0x40];
    f32 unk_11E0;
    u8 pad11E4[0x1C];
    f32 unk_1200;
    u8 pad1204[0x8C];
    vu0_v4 unk_1290;
    u8 pad12A0[0x2C];
    s32 unk_12CC;
    u8 pad12D0[0x8];
    s32 unk_12D8;
    u8 pad12DC[0x50];
    f32 unk_132C;
    u8 pad1330[0x6D6];
    u8 unk_1A06;
    u8 pad1A07[0xA];
    u8 unk_1A11;
    u8 pad1A12[0x2E];
    u8 o1A40[0x10];
    u8 pad1A50[0xA00];
    s32 unk_2450;
    u8 pad2454[0x22];
    u8 unk_2476;
    u8 pad2477[0x4D];
    u8 unk_24C4;
    u8 unk_24C5;
    u8 pad24C6[0x3];
    u8 unk_24C9;
    u8 pad24CA[0x50];
    u8 unk_251A;
    u8 pad251B[0x5];
    f32 *unk_2520;
    struct MpLocalHeroesUnk2524 *mob;
    s32 unk_2528;
    u8 pad252C[0x4];
    HeroSpawnCamera *unk_2530;
    O2534_00661A40 *unk_2534;
    f32 unk_2538;
    f32 unk_253C;
    f32 unk_2540;
    s32 unk_2544;
    s32 unk_2548;
    s32 unk_254C;
    u8 pad2550[0x4];
    u8 unk_2554;
    u8 pad2555[0x3];
    struct MpLocalHeroesUnk2558 *unk_2558;
    u8 pad255C[0x3];
    u8 unk_255F;
    u8 pad2560[0x1DAC];
    u8 o430C[0x10];
    u8 pad431C[0x1E4];
} HeroSpawnRecord;

extern HeroSpawnRecord mp_local_heroes_us[];
extern u8 D_L39_0047B3A0[];


extern HeroSpawnNetState mp_network_state_us;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 D_001D5A50_sda;
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern u8 mp_player_profiles_us_l39[];
extern s32 mp_local_profile_indices_us[] __attribute__((section(".sdata")));


extern HeroSpawnLocalPrefs mp_player_settings_us;
extern s32 mp_player_moby_classes_us[];
extern HeroSpawnRecord *mp_player_objects_us[] __attribute__((section(".sdata")));
extern s32 camera_requested_mode_us[] __attribute__((section(".sdata")));
extern f32 mp_hero_size_table_us[];
extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern HeroSpawnCamera mp_game_cameras_us[];
extern O2534_00661A40 *mp_local_player_pads_us[] __attribute__((section(".sdata")));
extern s32 net_camera_invert_y_us[][8];
extern s32 net_camera_invert_x_us[][8];
extern s32 net_camera_speeds_us[][8];
extern HeroSpawnLocalView D_001DAAA0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DAAA0_sda, 8");

extern void *hero_construct_base_mp(u8 *p);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void autoaim_table_add(u32, s32);
extern void pad_set_input_delay_mp(void *, s32);
extern void pad_history_push(void *, u8 *, s32, void *);
extern void mp_spawn_point_choose(void *, void *, void *, s32);
extern void matrix_from_angles_us(void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void fps_cam_init_us(u8 *, vu0_q *, s32, f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void fps_cam_reset(void *, void *, f32, f32);
extern void hero_eye_update_mp_us(void *);
extern void moby_update_bounds_us(void *);
extern void net_create_player_data_us(s32, void *, void *, void *, s32, s32, f32, s32, void *);
extern void net_smooth_reset(void *, void *, s32);
extern void mp_weapon_give(void *, s32, s32);
extern void hero_give_random_weapons_mp(void *, s32);
extern s32 first_allowed_weapon_mp(void *);
extern s32 mp_weapon_request_if_owned(void *, s32);
extern void hero_camera_publish_mp(void *);
extern void camera_reset_follow_mp(s32, s32);
extern void hero_reset_body_mp(u8 *);

/* Runs the base hero constructor, marks the player index as unset and installs the local hero
   method table. Returns the record. */
static __inline__ HeroSpawnRecord *Ctor_00661A40(HeroSpawnRecord *p) {
    hero_construct_base_mp((u8 *)p);
    p->unk_2544 = -1;
    p->vt = D_L39_0047B3A0;
    return p;
}

static __inline__ void SetF_00661A40(u8 *q, f32 v) {
    u8 *hk = q;
    HeroSpawnScrambleBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        s32 t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.f[1] = v;
    buf.w[1] ^= key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static __inline__ f32 GetF_00661A40(u8 *q) {
    HeroSpawnScrambleBuf buf;
    u32 a;

    if (*q == 0) {
        return 0.0f;
    } else {
        s32 n = *q;
        s32 k = ((u32)q - n) & 7;
        s32 m = n + 1;
        s32 i;
        u8 *d = buf.b;

        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        buf.w[1] ^= a;
        buf.w[0] = a;
        return buf.f[1];
    }
}

/* Spawns the hero of local player idx at the start of a multiplayer match: builds the record and
   its moby, places it, sets up camera, pad, health and network data, and hands out the starting
   weapons. */
void hero_spawn_local_mp_us(s32 idx) {
    HeroSpawnRecord *g = Ctor_00661A40(&mp_local_heroes_us[idx]);
    s32 slot = 0;
    s32 n;
    s32 i;
    struct MpLocalHeroesUnk2524 *m;
    vu0_v4 v0;
    vu0_v4 v1;

    n = 0;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->clients[i] == mp_network_state_us.unk_08) {
            if (n == idx) {
                slot = i;
                break;
            }
            n++;
        }
    }
    mp_player_settings_us.unk_A4[slot] = mp_player_profiles_us_l39[mp_local_profile_indices_us[idx] * 0x1F0 + 0x1C];
    m = (struct MpLocalHeroesUnk2524 *)moby_spawn_us(mp_player_moby_classes_us[mp_match_settings_ptr_us->skins[slot]], 0x80);
    moby_follow_parent((u8 *)m, 0);
    m->unk_7E = (m->unk_7E | 0x80) & 0x8F | mp_match_settings_ptr_us->teams[slot] * 16;
    *(vu0_q *)&v0 = 0;
    qzero(&v1);
    v0.x = 25.0f;
    v0.y = 25.0f;
    v0.z = 25.0f;
    ((HeroSpawnMethods *)g->vt)->unk_24(g, m, &v0, &v1, slot);
    g->unk_2548 = mp_match_settings_ptr_us->teams[g->unk_2544];
    mp_player_objects_us[g->unk_2544] = g;
    autoaim_table_add((u32)g->mob, g->unk_2544);
    if (g->unk_2548 == 0) {
        g->mob->unk_BE |= 0x10;
        g->mob->unk_BE &= ~8;
    } else if (g->unk_2548 == 1) {
        g->mob->unk_BE |= 8;
        g->mob->unk_BE &= ~0x10;
    }
    camera_requested_mode_us[slot] = mp_player_settings_us.unk_A4[slot];
    g->unk_2520 = mp_hero_size_table_us;
    g->unk_251A = 0;
    SetF_00661A40(&g->unk_2476, 15.0f);
    SetF_00661A40(&g->unk_2554, 15.0f);
    g->unk_255F = 0xFF;
    g->unk_1A11 = 0;
    g->unk_24C4 = 0;
    g->unk_24C5 = 0;
    g->unk_2530 = &mp_game_cameras_us[idx];
    g->unk_24C9 = idx;
    g->unk_2528 = 0;
    g->unk_254C = 0;
    g->unk_2534 = mp_local_player_pads_us[idx];
    if (*mp_local_player_count_us >= 3) {
        pad_set_input_delay_mp(g->unk_2534, 2);
    } else {
        pad_set_input_delay_mp(g->unk_2534, D_001D5A50_sda);
    }
    g->unk_2534->unk_56C = pad_history_push;
    g->unk_2534->unk_570 = g->o430C;
    g->unk_32C = 12;
    if (*mp_local_player_count_us >= 2) {
        g->mob->unk_62 = 0;
    }
    {
        vu0_v4 v20;
        vu0_v4 v30;
        vu0_v4 v40;
        struct HeroSpawnLocalRecord *p = g->unk_2520;

        g->unk_1F4 = p->unk_10;
        g->unk_1E0 = p->unk_14;
        g->unk_1E4 = p->unk_18;
        mp_spawn_point_choose(g, &v20, &v30, 1);
        g->unk_A0 = v20;
        g->unk_B0 = v30;
        g->unk_2530->unk_10 = v30;
        matrix_from_angles_us(&g->unk_20, &g->unk_B0);
        mat3_from_euler_vu0_us(g->mob->unk_C0, &g->unk_B0);
        if (g->unk_40.z < 0.866f) {
            g->unk_1A06 = 1;
        }
        hero_l39_ground_probe_mp(g);
        g->unk_1200 = 0.0f;
        g->unk_1290 = g->unk_20;
        g->unk_11E0 = g->unk_B0.z;
        hero_point_local_mp((u8 *)g, g->unk_E0, 1, g->unk_1200, g->unk_1200, 0.7f);
        mat3_from_euler_vu0_us(g->unk_2530->o380, &v30);
        if (mp_player_settings_us.unk_A4[g->unk_2544] == 1) {
            g->unk_132C = 2.0f;
        } else {
            g->unk_132C = 1.15f;
        }
        vec_set_length_us(&v40, &g->unk_40, g->unk_132C);
        vec_add_ab(&v40, &v40, &g->unk_A0);
        fps_cam_init_us(g->o11A0, (vu0_q *)&v40, (s32)g->unk_424, g->unk_B0.z, 0.0f);
        g->unk_12CC = idx;
        g->unk_12D8 = g->unk_2544;
        dir_from_angles_us(&g->unk_1290, 1.0f, g->unk_11E0, -g->unk_1200);
        fps_cam_reset(g->o11A0, &v40, g->unk_B0.z, 0.0f);
        hero_eye_update_mp_us(g);
        if (g->mob != 0) {
            g->mob->unk_30 = 0xFF;
            g->mob->unk_10 = v20;
            g->mob->unk_F0 = v30;
            g->mob->unk_34 |= 0x1000;
            g->mob->unk_34 |= 0x66;
            g->mob->unk_68->ratchet = g;
            g->mob->unk_68->unk_00 = &g->mob->unk_68->unk_30;
            g->mob->unk_68->unk_30 = GetF_00661A40(&g->unk_2476);
            g->mob->unk_68->unk_34 = 0xF;
            g->mob->unk_68->unk_40 = 0.65f;
            g->mob->unk_68->unk_38 = g->unk_2548;
            g->mob->unk_68->unk_3E = 1;
            g->mob->unk_24[0x46] = 5;
            g->mob->unk_7E |= 2;
            moby_update_bounds_us(g->mob);
        }
        for (i = 0; i < 3; i++) {
            net_camera_invert_y_us[i][slot] = mp_player_settings_us.unk_14[i][idx];
            net_camera_invert_x_us[i][slot] = mp_player_settings_us.unk_44[i][idx];
            net_camera_speeds_us[i][slot] = mp_player_settings_us.unk_74[i][idx];
        }
        net_create_player_data_us(g->unk_2544, &v20, &v30, &D_001DAAA0_sda[g->unk_251A], g->unk_251A, g->unk_2548,
                      GetF_00661A40(&g->unk_2476), g->unk_478, &g->unk_2558);
        net_smooth_reset(g->unk_2558->track, &v20, 0);
    }
    g->unk_00 = ((struct O4_00661A40 *)g->unk_2558->unk_04)->unk_38;
    mp_weapon_give(g->o1A40, 0xB, 0);
    mp_weapon_give(g->o1A40, 0xE, 0);
    if (current_level_mp_us == 0x7F9) {
        mp_weapon_give(g->o1A40, 9, 0);
    }
    if (mp_match_settings_ptr_us->options.spawn_with_weapons != 0) {
        hero_give_random_weapons_mp(g, 3);
    } else {
        s32 r = first_allowed_weapon_mp(g);
        mp_weapon_give(g->o1A40, r, 0);
        mp_weapon_request_if_owned(g->o1A40, r);
    }
    if (mp_match_settings_ptr_us->options.charge_boots != 0) {
        mp_weapon_give(g->o1A40, 0xF, 0);
    }
    g->unk_2450 = 0;
    hero_camera_publish_mp(g);
    camera_reset_follow_mp(idx, 1);
    hero_reset_body_mp((u8 *)g);
    g->unk_2558->unk_C60 = -1;
    g->unk_2558->unk_C64 = -1;
    g->unk_2538 = g->unk_A0.x;
    g->unk_253C = g->unk_A0.y;
    g->unk_2540 = g->unk_A0.z;
}
/* localdecomp:end func_L39_0065F168 */
