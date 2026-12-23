#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L39_00661A40 (src/levels/shared/L39_00661A40.c). */
/* localdecomp:start func_L39_0065F168 */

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
    void (*p56C)(void *, u8 *, s32, void *);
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

extern HeroSpawnRecord mp_local_heroes_us[];
extern u8 D_L39_0047B3A0[];

typedef struct HeroSpawnNetState {
    s32 w0;
    s32 w4;
    s32 w8;
} HeroSpawnNetState;

extern HeroSpawnNetState mp_network_state_us;
extern HeroSpawnMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 D_001D5A50_sda;
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern u8 mp_player_profiles_us_l39[];
extern s32 mp_local_profile_indices_us[] __attribute__((section(".sdata")));

typedef struct HeroSpawnLocalPrefs {
    u8 pad0[0x14];
    s32 a14[3][4];
    s32 a44[3][4];
    s32 a74[3][4];
    u8 aA4[8];
} HeroSpawnLocalPrefs;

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
extern E_00661A40 D_001DAAA0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DAAA0_sda, 8");

extern void *hero_construct_base_mp(u8 *p);
extern u8 *func_003BCFB0(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void func_L39_00619A68(u32, s32);
extern void pad_set_input_delay_mp(void *, s32);
extern void pad_history_push(void *, u8 *, s32, void *);
extern void mp_spawn_point_choose(void *, void *, void *, s32);
extern void func_00388BF0(void *, void *);
extern void func_00388BD0(void *, void *);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void func_00388830(void *, void *, f32);
extern void fps_cam_init_us(u8 *, vu0_q *, s32, f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern void fps_cam_reset(void *, void *, f32, f32);
extern void hero_eye_update_mp_us(void *);
extern void func_003C26C8(void *);
extern void func_0019A2C0(s32, void *, void *, void *, s32, s32, f32, s32, void *);
extern void net_smooth_reset(void *, void *, s32);
extern void mp_weapon_give(void *, s32, s32);
extern void hero_give_random_weapons_mp(void *, s32);
extern s32 first_allowed_weapon_mp(void *);
extern s32 mp_weapon_request_if_owned(void *, s32);
extern void hero_camera_publish_mp(void *);
extern void camera_reset_follow_mp(s32, s32);
extern void hero_reset_body_mp(u8 *);

static __inline__ HeroSpawnRecord *Ctor_00661A40(HeroSpawnRecord *p) {
    hero_construct_base_mp((u8 *)p);
    p->w2544 = -1;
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

void func_L39_0065F168(s32 idx) {
    HeroSpawnRecord *g = Ctor_00661A40(&mp_local_heroes_us[idx]);
    s32 slot = 0;
    s32 n;
    s32 i;
    HeroSpawnMoby *m;
    HeroSpawnVec4 v0;
    HeroSpawnVec4 v1;

    n = 0;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->hE0[i] == mp_network_state_us.w8) {
            if (n == idx) {
                slot = i;
                break;
            }
            n++;
        }
    }
    mp_player_settings_us.aA4[slot] = mp_player_profiles_us_l39[mp_local_profile_indices_us[idx] * 0x1F0 + 0x1C];
    m = (HeroSpawnMoby *)func_003BCFB0(mp_player_moby_classes_us[mp_match_settings_ptr_us->hC0[slot]], 0x80);
    moby_follow_parent((u8 *)m, 0);
    m->b7E = (m->b7E | 0x80) & 0x8F | mp_match_settings_ptr_us->hD0[slot] * 16;
    *(vu0_q *)&v0 = 0;
    qzero(&v1);
    v0.x = 25.0f;
    v0.y = 25.0f;
    v0.z = 25.0f;
    ((HeroSpawnMethods *)g->vt)->f24(g, m, &v0, &v1, slot);
    g->w2548 = mp_match_settings_ptr_us->hD0[g->w2544];
    mp_player_objects_us[g->w2544] = g;
    func_L39_00619A68((u32)g->mob, g->w2544);
    if (g->w2548 == 0) {
        g->mob->bBE |= 0x10;
        g->mob->bBE &= ~8;
    } else if (g->w2548 == 1) {
        g->mob->bBE |= 8;
        g->mob->bBE &= ~0x10;
    }
    camera_requested_mode_us[slot] = mp_player_settings_us.aA4[slot];
    g->p2520 = mp_hero_size_table_us;
    g->b251A = 0;
    SetF_00661A40(&g->b2476, 15.0f);
    SetF_00661A40(&g->b2554, 15.0f);
    g->b255F = 0xFF;
    g->b1A11 = 0;
    g->b24C4 = 0;
    g->b24C5 = 0;
    g->p2530 = &mp_game_cameras_us[idx];
    g->b24C9 = idx;
    g->w2528 = 0;
    g->w254C = 0;
    g->p2534 = mp_local_player_pads_us[idx];
    if (*mp_local_player_count_us >= 3) {
        pad_set_input_delay_mp(g->p2534, 2);
    } else {
        pad_set_input_delay_mp(g->p2534, D_001D5A50_sda);
    }
    g->p2534->p56C = pad_history_push;
    g->p2534->p570 = g->o430C;
    g->h32C = 12;
    if (*mp_local_player_count_us >= 2) {
        g->mob->b62 = 0;
    }
    {
        HeroSpawnVec4 v20;
        HeroSpawnVec4 v30;
        HeroSpawnVec4 v40;
        f32 *p = g->p2520;

        g->f1F4 = p[4];
        g->f1E0 = p[5];
        g->f1E4 = p[6];
        mp_spawn_point_choose(g, &v20, &v30, 1);
        g->vA0 = v20;
        g->vB0 = v30;
        g->p2530->v10 = v30;
        func_00388BF0(&g->v20, &g->vB0);
        func_00388BD0(g->mob->oC0, &g->vB0);
        if (g->v40.z < 0.866f) {
            g->b1A06 = 1;
        }
        hero_l39_ground_probe_mp(g);
        g->f1200 = 0.0f;
        g->v1290 = g->v20;
        g->f11E0 = g->vB0.z;
        hero_point_local_mp((u8 *)g, g->fE0, 1, g->f1200, g->f1200, 0.7f);
        func_00388BD0(g->p2530->o380, &v30);
        if (mp_player_settings_us.aA4[g->w2544] == 1) {
            g->f132C = 2.0f;
        } else {
            g->f132C = 1.15f;
        }
        func_00388830(&v40, &g->v40, g->f132C);
        vec_add_ab(&v40, &v40, &g->vA0);
        fps_cam_init_us(g->o11A0, (vu0_q *)&v40, (s32)g->p424, g->vB0.z, 0.0f);
        g->w12CC = idx;
        g->w12D8 = g->w2544;
        func_0037E4B8(&g->v1290, 1.0f, g->f11E0, -g->f1200);
        fps_cam_reset(g->o11A0, &v40, g->vB0.z, 0.0f);
        hero_eye_update_mp_us(g);
        if (g->mob != 0) {
            g->mob->b30 = 0xFF;
            g->mob->v10 = v20;
            g->mob->vF0 = v30;
            g->mob->h34 |= 0x1000;
            g->mob->h34 |= 0x66;
            g->mob->p68->p70 = g;
            g->mob->p68->p0 = &g->mob->p68->f30;
            g->mob->p68->f30 = GetF_00661A40(&g->b2476);
            g->mob->p68->h34 = 0xF;
            g->mob->p68->f40 = 0.65f;
            g->mob->p68->b38 = g->w2548;
            g->mob->p68->b3E = 1;
            g->mob->p24[0x46] = 5;
            g->mob->b7E |= 2;
            func_003C26C8(g->mob);
        }
        for (i = 0; i < 3; i++) {
            net_camera_invert_y_us[i][slot] = mp_player_settings_us.a14[i][idx];
            net_camera_invert_x_us[i][slot] = mp_player_settings_us.a44[i][idx];
            net_camera_speeds_us[i][slot] = mp_player_settings_us.a74[i][idx];
        }
        func_0019A2C0(g->w2544, &v20, &v30, &D_001DAAA0_sda[g->b251A], g->b251A, g->w2548,
                      GetF_00661A40(&g->b2476), g->w478, &g->p2558);
        net_smooth_reset(g->p2558->o10, &v20, 0);
    }
    g->w0 = g->p2558->p4->w38;
    mp_weapon_give(g->o1A40, 0xB, 0);
    mp_weapon_give(g->o1A40, 0xE, 0);
    if (current_level_mp_us == 0x7F9) {
        mp_weapon_give(g->o1A40, 9, 0);
    }
    if (mp_match_settings_ptr_us->b19C != 0) {
        hero_give_random_weapons_mp(g, 3);
    } else {
        s32 r = first_allowed_weapon_mp(g);
        mp_weapon_give(g->o1A40, r, 0);
        mp_weapon_request_if_owned(g->o1A40, r);
    }
    if (mp_match_settings_ptr_us->b19A != 0) {
        mp_weapon_give(g->o1A40, 0xF, 0);
    }
    g->w2450 = 0;
    hero_camera_publish_mp(g);
    camera_reset_follow_mp(idx, 1);
    hero_reset_body_mp((u8 *)g);
    g->p2558->wC60 = -1;
    g->p2558->wC64 = -1;
    g->f2538 = g->vA0.x;
    g->f253C = g->vA0.y;
    g->f2540 = g->vA0.z;
}
/* localdecomp:end func_L39_0065F168 */
