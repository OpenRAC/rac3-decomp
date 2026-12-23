#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */
extern void hero_face_camera_mp(void *);

/* localdecomp:start func_L39_00637EC8 */
#include "vu0.h"

typedef struct HeroPlaceVec {
    f32 x, y, z, w;
} __attribute__((aligned(16))) HeroPlaceVec;

typedef union HeroPlaceDecodeBuf {
    HeroPlaceVec v;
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
    HeroPlaceVec v10;
    u8 pad20[0x41 - 0x20];
    u8 b41;
    u8 pad42;
    u8 b43;
    u8 pad44[0xC0 - 0x44];
    u8 bC0[0x40];
} HeroPlaceMoby;

typedef struct P50_00637EC8 {
    u8 pad0[0x94];
    s32 w94;
} P50_00637EC8;

typedef struct HeroPlaceCamera {
    u8 pad0[0x50];
    P50_00637EC8 *p50;
    u8 pad54[0x458 - 0x54];
    s32 w458;
} HeroPlaceCamera;

typedef struct HeroPlaceViewMp {
    u8 pad0[0x14];
    HeroPlaceMethods *vt;
    u8 pad18[0x20 - 0x18];
    HeroPlaceVec v20;
    u8 pad30[0x40 - 0x30];
    HeroPlaceVec v40;
    u8 pad50[0xA0 - 0x50];
    HeroPlaceVec vA0;
    HeroPlaceVec vB0;
    u8 padC0[0xE0 - 0xC0];
    f32 fE0[4];
    u8 padF0[0x260 - 0xF0];
    HeroPlaceVec v260;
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
    HeroPlaceVec v1290;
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

typedef struct Tab_00637EC8 {
    u8 pad0[0xA4];
    u8 bA4[0x100];
} Tab_00637EC8;

typedef struct HeroPlaceNetState {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x170 - 8];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} HeroPlaceNetState;

extern void hero_drop_flag_mp(void *, s32);
extern void pad_history_clear(s32);
extern void matrix_from_angles(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void clear_moby_transform_history(void *);
extern void hero_fire_anim_stop_mp(void *);
extern void hero_joint_springs_reset_mp(void *);
extern void hero_anim_snap_mp(void *, s32, s32);
extern void hero_l39_ground_probe_mp(void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fps_cam_init(void *, HeroPlaceVec *, f32, f32, s32);
extern void fps_cam_reset(void *, HeroPlaceVec *, f32, f32);
extern void hero_eye_update_mp(void *);
extern void camera_reset_follow_mp(s32, s32);
extern void moby_apply_nearest_environment_mp(void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern u8 hero_value_decode_table[];
typedef struct HeroPlaceGameCameras {
    u8 pad0[0x450];
    s32 w450;
} HeroPlaceGameCameras;

extern HeroPlaceGameCameras mp_game_cameras;
__asm__(".extern D_L39_0024DE80, 16");
extern Tab_00637EC8 mp_player_settings;
extern HeroPlaceNetState mp_network_state;
extern s32 net_app_channel_10;

/* Places the multiplayer hero at a position (clamped into 2..1021 on each axis) and rotation and
   resets his matrices, trails, camera and movement; new_state other than -1 is entered through
   the hero's vtable. A local hero also sends the placement to the network on the first client
   that may. */
void hero_place_mp(void *hero_ptr, void *position, void *rotation, s32 new_state, s32 reset_camera, s32 clear_pad, s32 extra) {
    HeroPlaceViewMp *ratchet = hero_ptr;
    HeroPlaceVec *pos = position;
    HeroPlaceVec *rot = rotation;
    f32 save;
    HeroPlaceDecodeBuf buf;
    u8 *q;
    u32 r;
    s32 in_state_type_11;

    if (ratchet->b1A14 != 0 && ratchet->w251C != 0) {
        hero_drop_flag_mp(ratchet, 1);
    }
    if (clear_pad != 0) {
        pad_history_clear(ratchet->w2534);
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
    ratchet->vA0 = *pos;
    ratchet->p2524->v10 = *pos;
    ratchet->vB0 = *rot;
    matrix_from_angles(&ratchet->v20, &ratchet->vB0);
    mat3_from_euler_vu0(ratchet->p2524->bC0, &ratchet->vB0);
    ratchet->v1290 = ratchet->v20;
    ratchet->f11E0 = ratchet->vB0.z;
    ratchet->w1200 = 0;
    if (ratchet->v40.z < 0.866f) {
        ratchet->b1A06 = 1;
    }
    hero_point_local_mp((u8 *)ratchet, ratchet->fE0, 1, 0.0f, 0.0f, 0.7f);
    ratchet->vt->f30(ratchet);
    clear_moby_transform_history(ratchet->b1630);
    clear_moby_transform_history(ratchet->b1780);
    ratchet->h2DE = 1;
    hero_fire_anim_stop_mp(ratchet);
    hero_joint_springs_reset_mp(ratchet);
    if (new_state != -1) {
        ratchet->vt->f34(ratchet, new_state, 1, 1, 1);
    }
    hero_anim_snap_mp(ratchet, ratchet->p2524->b43, ratchet->p2524->b41);

    q = &ratchet->b19E6;
    if (*q == 0) {
        r = 0;
    } else {
        s32 n, k, msg, i;
        u8 *d;
        u32 x, y;

        n = *q;
        k = ((u32)q - n) & 7;
        msg = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[msg + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        y = buf.w[1] ^ x;
        buf.w[0] = x;
        buf.w[1] = y;
        r = y;
    }
    in_state_type_11 = (r == 0x11);
    if (in_state_type_11) {
        mp_game_cameras.w450 = 1;
    } else {
        mp_game_cameras.w450 = 0;
    }
    hero_l39_ground_probe_mp(ratchet);
    /* Keeps the earlier position when the new one is within 1 unit of it. */
    if (vec_distance(&ratchet->vA0, &ratchet->v260) < 1.0f) {
        ratchet->vA0 = ratchet->v260;
    }
    {
        save = ratchet->f12C0;
        if (mp_player_settings.bA4[ratchet->w2544] == 1) {
            ratchet->f132C = 2.0f;
        } else {
            ratchet->f132C = 1.15f;
        }
        vec_set_length(&buf.v, &ratchet->v40, ratchet->f132C);
        vec_add_ab(&buf.v, &buf.v, &ratchet->vA0);
        fps_cam_init(ratchet->b11A0, &buf.v, ratchet->vB0.z, 0.0f, ratchet->w424);
        if (ratchet->b1A14 != 0) {
            ratchet->w12CC = ratchet->b24C9;
        } else {
            ratchet->w12CC = 0;
        }
        ratchet->w1334 = 0;
        ratchet->w12D8 = ratchet->w2544;
        if (ratchet->v40.z > 0.99f) {
            ratchet->h1280 |= 2;
        } else {
            ratchet->h1280 &= ~2;
        }
        fps_cam_reset(ratchet->b11A0, &buf.v, ratchet->vB0.z, 0.0f);
    }
    hero_eye_update_mp(ratchet);
    ratchet->p2530->w458 = 1;
    ratchet->f12C0 = save;
    if (reset_camera != 0 && ratchet->b1A14 != 0) {
        camera_reset_follow_mp(ratchet->p2530->p50->w94, 1);
    }
    moby_apply_nearest_environment_mp(ratchet->p2524);
    if (ratchet->b1A14 != 0) {
        HeroPlaceMessage msg;

        msg.b0 = ratchet->w2544;
        copy_memory_aligned(msg.pos, pos, 12);
        copy_memory_aligned(msg.rot, rot, 12);
        msg.b2 = clear_pad;
        msg.h1C = new_state;
        msg.b1E = extra;
        msg.b1 = ratchet->b1A15;
        msg.b3 = ratchet->b44ED;
        if (mp_network_state.w170 == 0) {
            dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.w4, -1, net_app_channel_10, 0x20, &msg);
        }
        ratchet->f2538 = ratchet->vA0.x;
        ratchet->f253C = ratchet->vA0.y;
        ratchet->f2540 = ratchet->vA0.z;
    }
}
/* localdecomp:end func_L39_00637EC8 */
