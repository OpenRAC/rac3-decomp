#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_spawn_local_mp.h"

/* localdecomp:start func_L39_00661A40 */
#include "vu0.h"

typedef union HeroSpawnScrambleBuf {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} HeroSpawnScrambleBuf;

typedef struct HeroSpawnVec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) HeroSpawnVec4;

typedef struct HeroSpawnMethods {
    u8 pad0[0x24];
    void (*f24)(void *, void *, void *, void *, s32);
} HeroSpawnMethods;

typedef struct HeroSpawnMatchSettings {
    u8 pad0[0xC0];
    s16 hC0[8];
    s16 hD0[8];
    s16 hE0[8];
    u8 pad1[0x19A - 0xF0];
    s8 b19A;
    u8 pad2;
    s8 b19C;
} HeroSpawnMatchSettings;

typedef struct E_00661A40 {
    u8 pad[0x28];
} E_00661A40;

typedef struct HeroSpawnMobyVars {
    void *p0;
    u8 pad4[0x2C];
    f32 f30;
    s16 h34;
    u8 pad36[0x2];
    u8 b38;
    u8 pad39[0x5];
    u8 b3E;
    u8 pad3F[0x1];
    f32 f40;
    u8 pad44[0x2C];
    void *p70;
} HeroSpawnMobyVars;

typedef struct HeroSpawnMoby {
    u8 pad0[0x10];
    HeroSpawnVec4 v10;
    u8 pad20[0x4];
    u8 *p24;
    u8 pad28[0x8];
    u8 b30;
    u8 pad31[0x3];
    u16 h34;
    u8 pad36[0x2C];
    u8 b62;
    u8 pad63[0x5];
    HeroSpawnMobyVars *p68;
    u8 pad6C[0x12];
    u8 b7E;
    u8 pad7F[0x3F];
    s8 bBE;
    u8 padBF[0x1];
    u8 oC0[0x30];
    HeroSpawnVec4 vF0;
} HeroSpawnMoby;

typedef struct O2534_00661A40 {
    u8 pad0[0x56C];
    void *p56C;
    u8 *p570;
} O2534_00661A40;

typedef struct HeroSpawnCamera {
    u8 pad0[0x10];
    HeroSpawnVec4 v10;
    u8 pad20[0x360];
    u8 o380[0x10];
    u8 pad390[0xD0];
} HeroSpawnCamera;

typedef struct O4_00661A40 {
    u8 pad0[0x38];
    s32 w38;
} O4_00661A40;

typedef struct O2558_00661A40 {
    u8 pad0[0x4];
    O4_00661A40 *p4;
    u8 pad8[0x8];
    u8 o10[0x10];
    u8 pad20[0xC40];
    s32 wC60;
    s32 wC64;
} O2558_00661A40;

typedef struct HeroSpawnRecord {
    s32 w0;
    u8 pad4[0x10];
    void *vt;
    u8 pad18[0x8];
    HeroSpawnVec4 v20;
    u8 pad30[0x10];
    HeroSpawnVec4 v40;
    u8 pad50[0x50];
    HeroSpawnVec4 vA0;
    HeroSpawnVec4 vB0;
    u8 padC0[0x20];
    f32 fE0[4];
    u8 padF0[0xF0];
    f32 f1E0;
    f32 f1E4;
    u8 pad1E8[0xC];
    f32 f1F4;
    u8 pad1F8[0x134];
    s16 h32C;
    u8 pad32E[0xF6];
    u8 *p424;
    u8 pad428[0x50];
    s32 w478;
    u8 pad47C[0xD24];
    u8 o11A0[0x40];
    f32 f11E0;
    u8 pad11E4[0x1C];
    f32 f1200;
    u8 pad1204[0x8C];
    HeroSpawnVec4 v1290;
    u8 pad12A0[0x2C];
    s32 w12CC;
    u8 pad12D0[0x8];
    s32 w12D8;
    u8 pad12DC[0x50];
    f32 f132C;
    u8 pad1330[0x6D6];
    u8 b1A06;
    u8 pad1A07[0xA];
    u8 b1A11;
    u8 pad1A12[0x2E];
    u8 o1A40[0x10];
    u8 pad1A50[0xA00];
    s32 w2450;
    u8 pad2454[0x22];
    u8 b2476;
    u8 pad2477[0x4D];
    u8 b24C4;
    u8 b24C5;
    u8 pad24C6[0x3];
    u8 b24C9;
    u8 pad24CA[0x50];
    u8 b251A;
    u8 pad251B[0x5];
    f32 *p2520;
    HeroSpawnMoby *mob;
    s32 w2528;
    u8 pad252C[0x4];
    HeroSpawnCamera *p2530;
    O2534_00661A40 *p2534;
    f32 f2538;
    f32 f253C;
    f32 f2540;
    s32 w2544;
    s32 w2548;
    s32 w254C;
    u8 pad2550[0x4];
    u8 b2554;
    u8 pad2555[0x3];
    O2558_00661A40 *p2558;
    u8 pad255C[0x3];
    u8 b255F;
    u8 pad2560[0x1DAC];
    u8 o430C[0x10];
    u8 pad431C[0x1E4];
} HeroSpawnRecord;

extern HeroSpawnRecord mp_local_heroes[];
extern u8 mp_local_hero_vtable[];

typedef struct HeroSpawnNetState {
    s32 w0;
    s32 w4;
    s32 w8;
} HeroSpawnNetState;

extern HeroSpawnNetState mp_network_state;
extern HeroSpawnMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern s32 D_001D5A50_sda;
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern u8 mp_player_profiles[];
extern s32 mp_local_profile_indices[] __attribute__((section(".sdata")));

typedef struct HeroSpawnLocalPrefs {
    u8 pad0[0x14];
    s32 a14[3][4];
    s32 a44[3][4];
    s32 a74[3][4];
    u8 aA4[8];
} HeroSpawnLocalPrefs;

extern HeroSpawnLocalPrefs mp_player_settings;
extern s32 mp_player_moby_classes[];
extern HeroSpawnRecord *mp_player_objects[] __attribute__((section(".sdata")));
extern s32 camera_requested_mode[] __attribute__((section(".sdata")));
extern f32 mp_hero_size_table[];
extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;
extern HeroSpawnCamera mp_game_cameras[];
extern O2534_00661A40 *mp_local_player_pads[] __attribute__((section(".sdata")));
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_speeds[][8];
extern E_00661A40 mp_hero_net_smooth_params[] __attribute__((section(".sdata")));
__asm__(".extern D_001DAAA0_sda, 8");

extern void *hero_construct_base_mp(u8 *p);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void func_L39_0061C1E0(void *, s32);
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
    ratchet->w2544 = -1;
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
    HeroSpawnMoby *moby;
    HeroSpawnVec4 scale;
    HeroSpawnVec4 v1;

    local_count = 0;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr->hE0[i] == mp_network_state.w8) {
            if (local_count == local_index) {
                player = i;
                break;
            }
            local_count++;
        }
    }
    mp_player_settings.aA4[player] = mp_player_profiles[mp_local_profile_indices[local_index] * 0x1F0 + 0x1C];
    moby = (HeroSpawnMoby *)moby_spawn(mp_player_moby_classes[mp_match_settings_ptr->hC0[player]], 0x80);
    moby_follow_parent((u8 *)moby, 0);
    moby->b7E = (moby->b7E | 0x80) & 0x8F | mp_match_settings_ptr->hD0[player] * 16;
    *(vu0_q *)&scale = 0;
    qzero(&v1);
    scale.x = 25.0f;
    scale.y = 25.0f;
    scale.z = 25.0f;
    ((HeroSpawnMethods *)ratchet->vt)->f24(ratchet, moby, &scale, &v1, player);
    ratchet->w2548 = mp_match_settings_ptr->hD0[ratchet->w2544];
    mp_player_objects[ratchet->w2544] = ratchet;
    func_L39_0061C1E0(ratchet->mob, ratchet->w2544);
    if (ratchet->w2548 == 0) {
        ratchet->mob->bBE |= 0x10;
        ratchet->mob->bBE &= ~8;
    } else if (ratchet->w2548 == 1) {
        ratchet->mob->bBE |= 8;
        ratchet->mob->bBE &= ~0x10;
    }
    camera_requested_mode[player] = mp_player_settings.aA4[player];
    ratchet->p2520 = mp_hero_size_table;
    ratchet->b251A = 0;
    SetF_00661A40(&ratchet->b2476, 15.0f);
    SetF_00661A40(&ratchet->b2554, 15.0f);
    ratchet->b255F = 0xFF;
    ratchet->b1A11 = 0;
    ratchet->b24C4 = 0;
    ratchet->b24C5 = 0;
    ratchet->p2530 = &mp_game_cameras[local_index];
    ratchet->b24C9 = local_index;
    ratchet->w2528 = 0;
    ratchet->w254C = 0;
    ratchet->p2534 = mp_local_player_pads[local_index];
    if (*mp_local_player_count >= 3) {
        pad_set_input_delay_mp(ratchet->p2534, 2);
    } else {
        pad_set_input_delay_mp(ratchet->p2534, D_001D5A50_sda);
    }
    ratchet->p2534->p56C = pad_history_push;
    ratchet->p2534->p570 = ratchet->o430C;
    ratchet->h32C = 10;
    if (*mp_local_player_count >= 2) {
        ratchet->mob->b62 = 0;
    }
    {
        HeroSpawnVec4 v20;
        HeroSpawnVec4 v30;
        HeroSpawnVec4 v40;
        f32 *p = ratchet->p2520;

        ratchet->f1F4 = p[4];
        ratchet->f1E0 = p[5];
        ratchet->f1E4 = p[6];
        mp_spawn_point_choose(ratchet, &v20, &v30, 1);
        ratchet->vA0 = v20;
        ratchet->vB0 = v30;
        ratchet->p2530->v10 = v30;
        matrix_from_angles(&ratchet->v20, &ratchet->vB0);
        mat3_from_euler_vu0(ratchet->mob->oC0, &ratchet->vB0);
        if (ratchet->v40.z < 0.866f) {
            ratchet->b1A06 = 1;
        }
        hero_l39_ground_probe_mp(ratchet);
        ratchet->f1200 = 0.0f;
        ratchet->v1290 = ratchet->v20;
        ratchet->f11E0 = ratchet->vB0.z;
        hero_point_local_mp((u8 *)ratchet, ratchet->fE0, 1, ratchet->f1200, ratchet->f1200, 0.7f);
        mat3_from_euler_vu0(ratchet->p2530->o380, &v30);
        if (mp_player_settings.aA4[ratchet->w2544] == 1) {
            ratchet->f132C = 2.0f;
        } else {
            ratchet->f132C = 1.15f;
        }
        vec_set_length(&v40, &ratchet->v40, ratchet->f132C);
        vec_add_ab(&v40, &v40, &ratchet->vA0);
        fps_cam_init(ratchet->o11A0, &v40, ratchet->vB0.z, ratchet->p424, 0.0f);
        ratchet->w12CC = local_index;
        ratchet->w12D8 = ratchet->w2544;
        dir_from_angles(&ratchet->v1290, 1.0f, ratchet->f11E0, -ratchet->f1200);
        fps_cam_reset(ratchet->o11A0, &v40, ratchet->vB0.z, 0.0f);
        hero_eye_update_mp(ratchet);
        if (ratchet->mob != 0) {
            ratchet->mob->b30 = 0xFF;
            ratchet->mob->v10 = v20;
            ratchet->mob->vF0 = v30;
            ratchet->mob->h34 |= 0x1000;
            ratchet->mob->h34 |= 0x66;
            ratchet->mob->p68->p70 = ratchet;
            ratchet->mob->p68->p0 = &ratchet->mob->p68->f30;
            ratchet->mob->p68->f30 = GetF_00661A40(&ratchet->b2476);
            ratchet->mob->p68->h34 = 0xF;
            ratchet->mob->p68->f40 = 0.65f;
            ratchet->mob->p68->b38 = ratchet->w2548;
            ratchet->mob->p68->b3E = 1;
            ratchet->mob->p24[0x46] = 5;
            ratchet->mob->b7E |= 2;
            moby_update_bounds(ratchet->mob);
        }
        for (i = 0; i < 3; i++) {
            net_camera_invert_y[i][player] = mp_player_settings.a14[i][local_index];
            net_camera_invert_x[i][player] = mp_player_settings.a44[i][local_index];
            net_camera_speeds[i][player] = mp_player_settings.a74[i][local_index];
        }
        net_create_player_data(ratchet->w2544, &v20, &v30, &mp_hero_net_smooth_params[ratchet->b251A], ratchet->b251A, ratchet->w2548,
                      GetF_00661A40(&ratchet->b2476), ratchet->w478, &ratchet->p2558);
        net_smooth_reset(ratchet->p2558->o10, &v20, 0);
    }
    ratchet->w0 = ratchet->p2558->p4->w38;
    mp_weapon_give(ratchet->o1A40, 0xB, 0);
    mp_weapon_give(ratchet->o1A40, 0xE, 0);
    if (current_level_mp == 0x7F9) {
        mp_weapon_give(ratchet->o1A40, 9, 0);
    }
    if (mp_match_settings_ptr->b19C != 0) {
        hero_give_random_weapons_mp(ratchet, 3);
    } else {
        s32 weapon = first_allowed_weapon_mp(ratchet);
        mp_weapon_give(ratchet->o1A40, weapon, 0);
        mp_weapon_request_if_owned(ratchet->o1A40, weapon);
    }
    if (mp_match_settings_ptr->b19A != 0) {
        mp_weapon_give(ratchet->o1A40, 0xF, 0);
    }
    ratchet->w2450 = 0;
    hero_camera_publish_mp(ratchet);
    camera_reset_follow_mp(local_index, 1);
    hero_reset_body_mp((u8 *)ratchet);
    ratchet->p2558->wC60 = -1;
    ratchet->p2558->wC64 = -1;
    ratchet->f2538 = ratchet->vA0.x;
    ratchet->f253C = ratchet->vA0.y;
    ratchet->f2540 = ratchet->vA0.z;
}
/* localdecomp:end func_L39_00661A40 */
