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
#include "structs/moby.h"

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
    s32 collector_uid;
    u8 pad4[0x10];
    void *vt;
    u8 pad18[0x8];
    vu0_v4 matrix_x;
    u8 pad30[0x10];
    vu0_v4 matrix_z;
    u8 pad50[0x50];
    vu0_v4 position;
    vu0_v4 rotation;
    u8 padC0[0x20];
    f32 unk_E0[4];
    u8 padF0[0xF0];
    f32 capsule_top;
    f32 capsule_bottom;
    u8 pad1E8[0xC];
    f32 radius;
    u8 pad1F8[0x134];
    s16 timer;
    u8 pad32E[0xF6];
    u8 *unk_424;
    u8 pad428[0x50];
    s32 item_in_hand;
    u8 pad47C[0xD24];
    u8 o11A0[0x40];
    f32 look_cam_yaw;
    u8 pad11E4[0x1C];
    f32 look_cam_pitch;
    u8 pad1204[0x8C];
    vu0_v4 look_cam_facing;
    u8 pad12A0[0x2C];
    s32 unk_12CC;
    u8 pad12D0[0x8];
    s32 unk_12D8;
    u8 pad12DC[0x50];
    f32 look_eye_height;
    u8 pad1330[0x6D6];
    u8 gravity_mode;
    u8 pad1A07[0xA];
    u8 pickup_instant;
    u8 pad1A12[0x2E];
    u8 o1A40[0x10];
    u8 pad1A50[0xA00];
    s32 camera_request;
    u8 pad2454[0x22];
    u8 unk_2476;
    u8 pad2477[0x4D];
    u8 unk_24C4;
    u8 unk_24C5;
    u8 pad24C6[0x3];
    u8 local_player;
    u8 pad24CA[0x50];
    u8 unk_251A;
    u8 pad251B[0x5];
    f32 *unk_2520;
    struct MpLocalHeroesUnk2524 *mob;
    s32 unk_2528;
    u8 pad252C[0x4];
    HeroSpawnCamera *own_camera;
    O2534_00661A40 *unk_2534;
    f32 unk_2538;
    f32 unk_253C;
    f32 unk_2540;
    s32 player_index;
    s32 team;
    s32 vehicle_mode;
    u8 pad2550[0x4];
    u8 unk_2554;
    u8 pad2555[0x3];
    struct MpLocalHeroesUnk2558 *net_data;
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
extern struct Moby *moby_spawn_us(s32, s32);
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
    p->player_index = -1;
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
    struct Moby *m;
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
    m = moby_spawn_us(mp_player_moby_classes_us[mp_match_settings_ptr_us->skins[slot]], 0x80);
    moby_follow_parent((u8 *)m, 0);
    m->armor_tint = (m->armor_tint | 0x80) & 0x8F | mp_match_settings_ptr_us->teams[slot] * 16;
    *(vu0_q *)&v0 = 0;
    qzero(&v1);
    v0.x = 25.0f;
    v0.y = 25.0f;
    v0.z = 25.0f;
    ((HeroSpawnMethods *)g->vt)->unk_24(g, m, &v0, &v1, slot);
    g->team = mp_match_settings_ptr_us->teams[g->player_index];
    mp_player_objects_us[g->player_index] = g;
    autoaim_table_add((u32)g->mob, g->player_index);
    if (g->team == 0) {
        g->mob->unk_BE |= 0x10;
        g->mob->unk_BE &= ~8;
    } else if (g->team == 1) {
        g->mob->unk_BE |= 8;
        g->mob->unk_BE &= ~0x10;
    }
    camera_requested_mode_us[slot] = mp_player_settings_us.unk_A4[slot];
    g->unk_2520 = mp_hero_size_table_us;
    g->unk_251A = 0;
    SetF_00661A40(&g->unk_2476, 15.0f);
    SetF_00661A40(&g->unk_2554, 15.0f);
    g->unk_255F = 0xFF;
    g->pickup_instant = 0;
    g->unk_24C4 = 0;
    g->unk_24C5 = 0;
    g->own_camera = &mp_game_cameras_us[idx];
    g->local_player = idx;
    g->unk_2528 = 0;
    g->vehicle_mode = 0;
    g->unk_2534 = mp_local_player_pads_us[idx];
    if (*mp_local_player_count_us >= 3) {
        pad_set_input_delay_mp(g->unk_2534, 2);
    } else {
        pad_set_input_delay_mp(g->unk_2534, D_001D5A50_sda);
    }
    g->unk_2534->unk_56C = pad_history_push;
    g->unk_2534->unk_570 = g->o430C;
    g->timer = 12;
    if (*mp_local_player_count_us >= 2) {
        g->mob->unk_62 = 0;
    }
    {
        vu0_v4 v20;
        vu0_v4 v30;
        vu0_v4 v40;
        struct HeroSpawnLocalRecord *p = g->unk_2520;

        g->radius = p->unk_10;
        g->capsule_top = p->unk_14;
        g->capsule_bottom = p->unk_18;
        mp_spawn_point_choose(g, &v20, &v30, 1);
        g->position = v20;
        g->rotation = v30;
        g->own_camera->unk_10 = v30;
        matrix_from_angles_us(&g->matrix_x, &g->rotation);
        mat3_from_euler_vu0_us(g->mob->unk_C0, &g->rotation);
        if (g->matrix_z.z < 0.866f) {
            g->gravity_mode = 1;
        }
        hero_l39_ground_probe_mp(g);
        g->look_cam_pitch = 0.0f;
        g->look_cam_facing = g->matrix_x;
        g->look_cam_yaw = g->rotation.z;
        hero_point_local_mp((u8 *)g, g->unk_E0, 1, g->look_cam_pitch, g->look_cam_pitch, 0.7f);
        mat3_from_euler_vu0_us(g->own_camera->o380, &v30);
        if (mp_player_settings_us.unk_A4[g->player_index] == 1) {
            g->look_eye_height = 2.0f;
        } else {
            g->look_eye_height = 1.15f;
        }
        vec_set_length_us(&v40, &g->matrix_z, g->look_eye_height);
        vec_add_ab(&v40, &v40, &g->position);
        fps_cam_init_us(g->o11A0, (vu0_q *)&v40, (s32)g->unk_424, g->rotation.z, 0.0f);
        g->unk_12CC = idx;
        g->unk_12D8 = g->player_index;
        dir_from_angles_us(&g->look_cam_facing, 1.0f, g->look_cam_yaw, -g->look_cam_pitch);
        fps_cam_reset(g->o11A0, &v40, g->rotation.z, 0.0f);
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
            g->mob->unk_68->unk_38 = g->team;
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
        net_create_player_data_us(g->player_index, &v20, &v30, &D_001DAAA0_sda[g->unk_251A], g->unk_251A, g->team,
                      GetF_00661A40(&g->unk_2476), g->item_in_hand, &g->net_data);
        net_smooth_reset(g->net_data->track, &v20, 0);
    }
    g->collector_uid = ((struct O4_00661A40 *)g->net_data->unk_04)->unk_38;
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
    g->camera_request = 0;
    hero_camera_publish_mp(g);
    camera_reset_follow_mp(idx, 1);
    hero_reset_body_mp((u8 *)g);
    g->net_data->unk_C60 = -1;
    g->net_data->unk_C64 = -1;
    g->unk_2538 = g->position.x;
    g->unk_253C = g->position.y;
    g->unk_2540 = g->position.z;
}
/* localdecomp:end func_L39_0065F168 */
