#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L39_00637EC8 (src/levels/shared/L39_00637EC8.c): data at NTSC-U addresses (`mp_player_settings_us`, `mp_network_state_us`) */
/* localdecomp:start func_L39_00635680 */

typedef struct V4_00635680 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00635680;

typedef union HeroPlaceDecodeBuf {
    V4_00635680 v;
    u8 b[8];
    u32 w[2];
} HeroPlaceDecodeBuf;

typedef struct HeroPlaceMessage {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    f32 pos[3];
    f32 rot[3];
    s16 h1C;
    u8 b1E;
} HeroPlaceMessage;

typedef struct HeroPlaceMethods {
    u8 pad0[0x30];
    void (*f30)(void *);
    void (*f34)(void *, s32, s32, s32, s32);
} HeroPlaceMethods;

typedef struct HeroPlaceMoby {
    u8 pad0[0x10];
    V4_00635680 v10;
    u8 pad20[0x41 - 0x20];
    u8 b41;
    u8 pad42;
    u8 b43;
    u8 pad44[0xC0 - 0x44];
    u8 bC0[0x40];
} HeroPlaceMoby;

typedef struct P50_00635680 {
    u8 pad0[0x94];
    s32 w94;
} P50_00635680;

typedef struct HeroPlaceCamera {
    u8 pad0[0x50];
    P50_00635680 *p50;
    u8 pad54[0x458 - 0x54];
    s32 w458;
} HeroPlaceCamera;

typedef struct HeroPlaceViewMp {
    u8 pad0[0x14];
    HeroPlaceMethods *vt;
    u8 pad18[0x20 - 0x18];
    V4_00635680 v20;
    u8 pad30[0x40 - 0x30];
    V4_00635680 v40;
    u8 pad50[0xA0 - 0x50];
    V4_00635680 vA0;
    V4_00635680 vB0;
    u8 padC0[0xE0 - 0xC0];
    f32 fE0[4];
    u8 padF0[0x260 - 0xF0];
    V4_00635680 v260;
    u8 pad270[0x2DE - 0x270];
    s16 h2DE;
    u8 pad2E0[0x424 - 0x2E0];
    s32 w424;
    u8 pad428[0x11A0 - 0x428];
    u8 b11A0[0x40];
    f32 f11E0;
    u8 pad11E4[0x1200 - 0x11E4];
    s32 w1200;
    u8 pad1204[0x1280 - 0x1204];
    u16 h1280;
    u8 pad1282[0x1290 - 0x1282];
    V4_00635680 v1290;
    u8 pad12A0[0x12C0 - 0x12A0];
    f32 f12C0;
    u8 pad12C4[0x12CC - 0x12C4];
    s32 w12CC;
    u8 pad12D0[0x12D8 - 0x12D0];
    s32 w12D8;
    u8 pad12DC[0x132C - 0x12DC];
    f32 f132C;
    u8 pad1330[0x1334 - 0x1330];
    s32 w1334;
    u8 pad1338[0x1630 - 0x1338];
    u8 b1630[0x150];
    u8 b1780[4];
    u8 pad1784[0x19E6 - 0x1784];
    u8 b19E6;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 b1A06;
    u8 pad1A07[0x1A14 - 0x1A07];
    u8 b1A14;
    u8 b1A15;
    u8 pad1A16[0x24C9 - 0x1A16];
    u8 b24C9;
    u8 pad24CA[0x251C - 0x24CA];
    s32 w251C;
    u8 pad2520[0x2524 - 0x2520];
    HeroPlaceMoby *p2524;
    u8 pad2528[0x2530 - 0x2528];
    HeroPlaceCamera *p2530;
    s32 w2534;
    f32 f2538;
    f32 f253C;
    f32 f2540;
    s32 w2544;
    u8 pad2548[0x44ED - 0x2548];
    u8 b44ED;
} HeroPlaceViewMp;

typedef struct Tab_00635680 {
    u8 pad0[0xA4];
    u8 bA4[0x100];
} Tab_00635680;

typedef struct HeroPlaceNetState {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x170 - 8];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} HeroPlaceNetState;

extern void hero_drop_flag_mp_us(void *, s32);
extern void pad_history_clear(s32);
extern void func_00388BF0(void *, void *);
extern void func_00388BD0(void *, void *);
extern s32 hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void clear_moby_transform_history(void *);
extern void hero_fire_anim_stop_mp(void *);
extern void hero_joint_springs_reset_mp(void *);
extern void hero_anim_snap_mp(void *, s32, s32);
extern void hero_l39_ground_probe_mp(void *);
extern f32 func_003887C8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void fps_cam_init_us(void *, V4_00635680 *, f32, f32, s32);
extern void fps_cam_reset(void *, V4_00635680 *, f32, f32);
extern void hero_eye_update_mp_us(void *);
extern void camera_reset_follow_mp(s32, s32);
extern void moby_apply_nearest_environment_mp(void *);
extern void func_00388550(void *, void *, s32);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern u8 hero_value_decode_table_us[];
typedef struct HeroPlaceGameCameras {
    u8 pad0[0x450];
    s32 w450;
} HeroPlaceGameCameras;

extern HeroPlaceGameCameras mp_game_cameras_us;
__asm__(".extern D_L39_0024DF80, 16");
extern Tab_00635680 mp_player_settings_us;
extern HeroPlaceNetState mp_network_state_us;
extern s32 net_app_channel_10_us;

void hero_place_mp_us(void *self, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    HeroPlaceViewMp *s = self;
    V4_00635680 *pos = a1;
    V4_00635680 *rot = a2;
    f32 save;
    HeroPlaceDecodeBuf buf;
    u8 *q;
    u32 r;
    s32 eq;

    if (s->b1A14 != 0 && s->w251C != 0) {
        hero_drop_flag_mp_us(s, 1);
    }
    if (a5 != 0) {
        pad_history_clear(s->w2534);
    }
    if (pos->x < 2.0f || pos->x > 1021.0f || pos->y < 2.0f || pos->y > 1021.0f ||
        pos->z < 2.0f || pos->z > 1021.0f) {
        if (pos->x < 2.0f) pos->x = 2.0f;
        if (pos->x > 1021.0f) pos->x = 1021.0f;
        if (pos->y < 2.0f) pos->y = 2.0f;
        if (pos->y > 1021.0f) pos->y = 1021.0f;
        if (pos->z < 2.0f) pos->z = 2.0f;
        if (pos->z > 1021.0f) pos->z = 1021.0f;
    }
    s->vA0 = *pos;
    s->p2524->v10 = *pos;
    s->vB0 = *rot;
    func_00388BF0(&s->v20, &s->vB0);
    func_00388BD0(s->p2524->bC0, &s->vB0);
    s->v1290 = s->v20;
    s->f11E0 = s->vB0.z;
    s->w1200 = 0;
    if (s->v40.z < 0.866f) {
        s->b1A06 = 1;
    }
    hero_point_local_mp((u8 *)s, s->fE0, 1, 0.0f, 0.0f, 0.7f);
    s->vt->f30(s);
    clear_moby_transform_history(s->b1630);
    clear_moby_transform_history(s->b1780);
    s->h2DE = 1;
    hero_fire_anim_stop_mp(s);
    hero_joint_springs_reset_mp(s);
    if (a3 != -1) {
        s->vt->f34(s, a3, 1, 1, 1);
    }
    hero_anim_snap_mp(s, s->p2524->b43, s->p2524->b41);

    q = &s->b19E6;
    if (*q == 0) {
        r = 0;
    } else {
        s32 n, k, m, i;
        u8 *d;
        u32 x, y;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        y = buf.w[1] ^ x;
        buf.w[0] = x;
        buf.w[1] = y;
        r = y;
    }
    eq = (r == 0x11);
    if (eq) {
        mp_game_cameras_us.w450 = 1;
    } else {
        mp_game_cameras_us.w450 = 0;
    }
    hero_l39_ground_probe_mp(s);
    if (func_003887C8(&s->vA0, &s->v260) < 1.0f) {
        s->vA0 = s->v260;
    }
    {
        save = s->f12C0;
        if (mp_player_settings_us.bA4[s->w2544] == 1) {
            s->f132C = 2.0f;
        } else {
            s->f132C = 1.15f;
        }
        func_00388830(&buf.v, &s->v40, s->f132C);
        vec_add_ab(&buf.v, &buf.v, &s->vA0);
        fps_cam_init_us(s->b11A0, &buf.v, s->vB0.z, 0.0f, s->w424);
        if (s->b1A14 != 0) {
            s->w12CC = s->b24C9;
        } else {
            s->w12CC = 0;
        }
        s->w1334 = 0;
        s->w12D8 = s->w2544;
        if (s->v40.z > 0.99f) {
            s->h1280 |= 2;
        } else {
            s->h1280 &= ~2;
        }
        fps_cam_reset(s->b11A0, &buf.v, s->vB0.z, 0.0f);
    }
    hero_eye_update_mp_us(s);
    s->p2530->w458 = 1;
    s->f12C0 = save;
    if (a4 != 0 && s->b1A14 != 0) {
        camera_reset_follow_mp(s->p2530->p50->w94, 1);
    }
    moby_apply_nearest_environment_mp(s->p2524);
    if (s->b1A14 != 0) {
        HeroPlaceMessage m;

        m.b0 = s->w2544;
        func_00388550(m.pos, pos, 12);
        func_00388550(m.rot, rot, 12);
        m.b2 = a5;
        m.h1C = a3;
        m.b1E = a6;
        m.b1 = s->b1A15;
        m.b3 = s->b44ED;
        if (mp_network_state_us.w170 == 0) {
            func_0014AD08(mp_network_state_us.b7D4 | 0x40, mp_network_state_us.w4, -1, net_app_channel_10_us, 0x20, &m);
        }
        s->f2538 = s->vA0.x;
        s->f253C = s->vA0.y;
        s->f2540 = s->vA0.z;
    }
}
/* localdecomp:end func_L39_00635680 */
