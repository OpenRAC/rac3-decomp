#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_spawn_local_mp.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_hero.h"
#include "structs/globals_ui.h"
#include "structs/hero_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00661A40 */
#include "vu0.h"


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
    struct MpLocalHeroesUnk2534 *unk_2534;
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

extern HeroSpawnRecord mp_local_heroes[];
extern u8 mp_local_hero_vtable[];


extern HeroSpawnNetState mp_network_state;
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern s32 D_001D5A50_sda;
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern u8 mp_player_profiles[];
extern s32 mp_local_profile_indices[] __attribute__((section(".sdata")));


extern HeroSpawnLocalPrefs mp_player_settings;
extern s32 mp_player_moby_classes[];
extern HeroSpawnRecord *mp_player_objects[] __attribute__((section(".sdata")));
extern s32 camera_requested_mode[] __attribute__((section(".sdata")));
extern f32 mp_hero_size_table[];
extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;
extern HeroSpawnCamera mp_game_cameras[];
extern struct MpLocalHeroesUnk2534 *mp_local_player_pads[] __attribute__((section(".sdata")));
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_speeds[][8];
extern HeroSpawnLocalView mp_hero_net_smooth_params[] __attribute__((section(".sdata")));
__asm__(".extern D_001DAAA0_sda, 8");

extern void *hero_construct_base_mp(u8 *p);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void autoaim_table_add(void *, s32);
extern void pad_set_input_delay_mp(void *, s32);
extern void pad_history_push(void);
extern void mp_spawn_point_choose(void *, void *, void *, s32);
extern void matrix_from_angles(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void fps_cam_init(void *, void *, f32, u8 *, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void fps_cam_reset(void *, void *, f32, f32);
extern void hero_eye_update_mp(void *);
extern void moby_update_bounds(void *);
extern void net_create_player_data(s32, void *, void *, void *, s32, s32, f32, s32, void *);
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
static __inline__ HeroSpawnRecord *Ctor_00661A40(HeroSpawnRecord *ratchet) {
    hero_construct_base_mp((u8 *)ratchet);
    ratchet->unk_2544 = -1;
    ratchet->vt = mp_local_hero_vtable;
    return ratchet;
}

/* Stores value as a scrambled float at scrambled: moves it to another table slot, masks it with
   a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void SetF_00661A40(u8 *scrambled, f32 value) {
    u8 *address = scrambled;
    HeroSpawnScrambleBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    if (*scrambled == 0) {
        *scrambled = ++hero_value_decode_table[0];
    } else {
        s32 t = *scrambled;
        *scrambled = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = t;
    }
    key = ((u32 *)hero_value_decode_table)[((u32)address * mp_menu_frame_count) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.f[1] = value;
    work.w[1] ^= key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *in_byte++;
    }
}

/* Decodes the scrambled float kept at scrambled. Returns 0 when its slot byte is 0. */
static __inline__ f32 GetF_00661A40(u8 *scrambled) {
    HeroSpawnScrambleBuf work;
    u32 a;

    if (*scrambled == 0) {
        return 0.0f;
    } else {
        s32 index = *scrambled;
        s32 k = ((u32)scrambled - index) & 7;
        s32 m = index + 1;
        s32 i;
        u8 *out_byte = work.b;

        for (i = 0; i < 40; i += 5) {
            *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = work.w[0] ^ (u32)scrambled;
        work.w[1] ^= a;
        work.w[0] = a;
        return work.f[1];
    }
}

/* Spawns the hero of local player idx at the start of a multiplayer match: builds the record and
   its moby, places it, sets up camera, pad, health and network data, and hands out the starting
   weapons. */
void hero_spawn_local_mp(s32 local_index) {
    HeroSpawnRecord *ratchet = Ctor_00661A40(&mp_local_heroes[local_index]);
    s32 player = 0;
    s32 local_count;
    s32 i;
    struct MpLocalHeroesUnk2524 *moby;
    vu0_v4 scale;
    vu0_v4 v1;

    local_count = 0;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr->clients[i] == mp_network_state.unk_08) {
            if (local_count == local_index) {
                player = i;
                break;
            }
            local_count++;
        }
    }
    mp_player_settings.unk_A4[player] = mp_player_profiles[mp_local_profile_indices[local_index] * 0x1F0 + 0x1C];
    moby = (struct MpLocalHeroesUnk2524 *)moby_spawn(mp_player_moby_classes[mp_match_settings_ptr->skins[player]], 0x80);
    moby_follow_parent((u8 *)moby, 0);
    moby->unk_7E = (moby->unk_7E | 0x80) & 0x8F | mp_match_settings_ptr->teams[player] * 16;
    *(vu0_q *)&scale = 0;
    qzero(&v1);
    scale.x = 25.0f;
    scale.y = 25.0f;
    scale.z = 25.0f;
    ((HeroSpawnMethods *)ratchet->vt)->unk_24(ratchet, moby, &scale, &v1, player);
    ratchet->unk_2548 = mp_match_settings_ptr->teams[ratchet->unk_2544];
    mp_player_objects[ratchet->unk_2544] = ratchet;
    autoaim_table_add(ratchet->mob, ratchet->unk_2544);
    if (ratchet->unk_2548 == 0) {
        ratchet->mob->unk_BE |= 0x10;
        ratchet->mob->unk_BE &= ~8;
    } else if (ratchet->unk_2548 == 1) {
        ratchet->mob->unk_BE |= 8;
        ratchet->mob->unk_BE &= ~0x10;
    }
    camera_requested_mode[player] = mp_player_settings.unk_A4[player];
    ratchet->unk_2520 = mp_hero_size_table;
    ratchet->unk_251A = 0;
    SetF_00661A40(&ratchet->unk_2476, 15.0f);
    SetF_00661A40(&ratchet->unk_2554, 15.0f);
    ratchet->unk_255F = 0xFF;
    ratchet->unk_1A11 = 0;
    ratchet->unk_24C4 = 0;
    ratchet->unk_24C5 = 0;
    ratchet->unk_2530 = &mp_game_cameras[local_index];
    ratchet->unk_24C9 = local_index;
    ratchet->unk_2528 = 0;
    ratchet->unk_254C = 0;
    ratchet->unk_2534 = mp_local_player_pads[local_index];
    if (*mp_local_player_count >= 3) {
        pad_set_input_delay_mp(ratchet->unk_2534, 2);
    } else {
        pad_set_input_delay_mp(ratchet->unk_2534, D_001D5A50_sda);
    }
    ratchet->unk_2534->unk_56C = pad_history_push;
    ratchet->unk_2534->unk_570 = ratchet->o430C;
    ratchet->unk_32C = 10;
    if (*mp_local_player_count >= 2) {
        ratchet->mob->unk_62 = 0;
    }
    {
        vu0_v4 v20;
        vu0_v4 v30;
        vu0_v4 v40;
        struct HeroSpawnLocalRecord *p = ratchet->unk_2520;

        ratchet->unk_1F4 = p->unk_10;
        ratchet->unk_1E0 = p->unk_14;
        ratchet->unk_1E4 = p->unk_18;
        mp_spawn_point_choose(ratchet, &v20, &v30, 1);
        ratchet->unk_A0 = v20;
        ratchet->unk_B0 = v30;
        ratchet->unk_2530->unk_10 = v30;
        matrix_from_angles(&ratchet->unk_20, &ratchet->unk_B0);
        mat3_from_euler_vu0(ratchet->mob->unk_C0, &ratchet->unk_B0);
        if (ratchet->unk_40.z < 0.866f) {
            ratchet->unk_1A06 = 1;
        }
        hero_l39_ground_probe_mp(ratchet);
        ratchet->unk_1200 = 0.0f;
        ratchet->unk_1290 = ratchet->unk_20;
        ratchet->unk_11E0 = ratchet->unk_B0.z;
        hero_point_local_mp((u8 *)ratchet, ratchet->unk_E0, 1, ratchet->unk_1200, ratchet->unk_1200, 0.7f);
        mat3_from_euler_vu0(ratchet->unk_2530->o380, &v30);
        if (mp_player_settings.unk_A4[ratchet->unk_2544] == 1) {
            ratchet->unk_132C = 2.0f;
        } else {
            ratchet->unk_132C = 1.15f;
        }
        vec_set_length(&v40, &ratchet->unk_40, ratchet->unk_132C);
        vec_add_ab(&v40, &v40, &ratchet->unk_A0);
        fps_cam_init(ratchet->o11A0, &v40, ratchet->unk_B0.z, ratchet->unk_424, 0.0f);
        ratchet->unk_12CC = local_index;
        ratchet->unk_12D8 = ratchet->unk_2544;
        dir_from_angles(&ratchet->unk_1290, 1.0f, ratchet->unk_11E0, -ratchet->unk_1200);
        fps_cam_reset(ratchet->o11A0, &v40, ratchet->unk_B0.z, 0.0f);
        hero_eye_update_mp(ratchet);
        if (ratchet->mob != 0) {
            ratchet->mob->unk_30 = 0xFF;
            ratchet->mob->unk_10 = v20;
            ratchet->mob->unk_F0 = v30;
            ratchet->mob->unk_34 |= 0x1000;
            ratchet->mob->unk_34 |= 0x66;
            ratchet->mob->unk_68->ratchet = ratchet;
            ratchet->mob->unk_68->unk_00 = &ratchet->mob->unk_68->unk_30;
            ratchet->mob->unk_68->unk_30 = GetF_00661A40(&ratchet->unk_2476);
            ratchet->mob->unk_68->unk_34 = 0xF;
            ratchet->mob->unk_68->unk_40 = 0.65f;
            ratchet->mob->unk_68->unk_38 = ratchet->unk_2548;
            ratchet->mob->unk_68->unk_3E = 1;
            ratchet->mob->unk_24[0x46] = 5;
            ratchet->mob->unk_7E |= 2;
            moby_update_bounds(ratchet->mob);
        }
        for (i = 0; i < 3; i++) {
            net_camera_invert_y[i][player] = mp_player_settings.unk_14[i][local_index];
            net_camera_invert_x[i][player] = mp_player_settings.unk_44[i][local_index];
            net_camera_speeds[i][player] = mp_player_settings.unk_74[i][local_index];
        }
        net_create_player_data(ratchet->unk_2544, &v20, &v30, &mp_hero_net_smooth_params[ratchet->unk_251A], ratchet->unk_251A, ratchet->unk_2548,
                      GetF_00661A40(&ratchet->unk_2476), ratchet->unk_478, &ratchet->unk_2558);
        net_smooth_reset(ratchet->unk_2558->track, &v20, 0);
    }
    ratchet->unk_00 = ((struct O4_00661A40 *)ratchet->unk_2558->unk_04)->unk_38;
    mp_weapon_give(ratchet->o1A40, 0xB, 0);
    mp_weapon_give(ratchet->o1A40, 0xE, 0);
    if (current_level_mp == 0x7F9) {
        mp_weapon_give(ratchet->o1A40, 9, 0);
    }
    if (mp_match_settings_ptr->options.spawn_with_weapons != 0) {
        hero_give_random_weapons_mp(ratchet, 3);
    } else {
        s32 weapon = first_allowed_weapon_mp(ratchet);
        mp_weapon_give(ratchet->o1A40, weapon, 0);
        mp_weapon_request_if_owned(ratchet->o1A40, weapon);
    }
    if (mp_match_settings_ptr->options.charge_boots != 0) {
        mp_weapon_give(ratchet->o1A40, 0xF, 0);
    }
    ratchet->unk_2450 = 0;
    hero_camera_publish_mp(ratchet);
    camera_reset_follow_mp(local_index, 1);
    hero_reset_body_mp((u8 *)ratchet);
    ratchet->unk_2558->unk_C60 = -1;
    ratchet->unk_2558->unk_C64 = -1;
    ratchet->unk_2538 = ratchet->unk_A0.x;
    ratchet->unk_253C = ratchet->unk_A0.y;
    ratchet->unk_2540 = ratchet->unk_A0.z;
}
/* localdecomp:end func_L39_00661A40 */
