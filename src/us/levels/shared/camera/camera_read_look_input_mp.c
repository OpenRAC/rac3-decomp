#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0056DF80 (src/levels/shared/L39_0056DF80.c) */
/* localdecomp:start func_L39_0056D288 */
typedef struct { u8 p0[0x100]; f32 f100; f32 f104; } CameraPadStick;
typedef struct { u8 p0[0x134]; CameraPadStick *w134; u8 p138[0x460 - 0x138]; } MpCameraHeroEntry;
typedef struct { u8 p0[0x10]; s32 w10; f32 f14; u8 p18[4]; f32 f1C; u8 p20[4]; f32 f24; } CameraStickState;
typedef struct { u8 p0[0x1E0]; CameraStickState q; } MpLookFollowData;
typedef struct { u8 p0[0x70]; MpLookFollowData *w70; u8 p74[0x20]; s32 w94; } MpLookCamera;
typedef struct { u8 pad[0xA4]; u8 flags[0x100]; } Tab_0056DF80;
extern MpCameraHeroEntry mp_game_camera_heroes_us[];
extern Tab_0056DF80 mp_player_settings_us;
extern s32 net_camera_invert_x_us[][8];
extern s32 net_camera_invert_y_us[][8];
extern f32 D_L39_00242518[];
extern u8 *hero_local_get(s32);

void camera_read_look_input_mp(MpLookCamera *o, f32 *a1, f32 *a2) {
    CameraStickState *q = &o->w70->q;
    MpCameraHeroEntry *e = &mp_game_camera_heroes_us[o->w94];
    s32 idx = *(s32 *)(hero_local_get(o->w94) + 0x2544);
    f32 f;
    f32 k = 0.6981317f;

    if (q->w10 & 1) {
        *a1 = 0;
    } else {
        *a1 = e->w134->f100;
        if (net_camera_invert_x_us[mp_player_settings_us.flags[idx]][idx] == 0) *a1 = -*a1;
    }
    if (*a1 == 0) {
        if (q->f1C != 0) *a1 = q->f1C;
    } else {
        q->f14 = D_L39_00242518[o->w94];
    }
    if (q->w10 & 2) {
        *a2 = 0;
        if (*a2 == 0) *a2 = q->f24 / k;
    } else {
        f = e->w134->f104;
        *a2 = -f;
        if (net_camera_invert_y_us[mp_player_settings_us.flags[idx]][idx] == 0) *a2 = f;
        if (*a2 == 0) *a2 = q->f24 / 0.6981317f;
    }
}
/* localdecomp:end func_L39_0056D288 */
