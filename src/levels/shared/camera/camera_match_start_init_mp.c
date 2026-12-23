#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

typedef struct Ent_00573C58 {
    u8 pad0[0x18];
    u8 f18;
    u8 pad19[7];
} Ent_00573C58;

/* localdecomp:start func_L39_00573208 */
typedef struct {
    u8 pad0[0x7E];
    s16 ending;
    u8 pad80[6];
    s16 cam_class;
    u8 pad88[0xC];
    s32 player;
} Obj_00573208;

typedef struct {
    u8 pad0[0xFC];
    s32 requested_class;
    s32 w100;
    s32 state_type;
} Sub_00573208;

typedef struct {
    u8 pad0[0x150];
    Sub_00573208 sub;
    u8 pad25C[0x2A3 - 0x150 - 0x108];
    u8 blend_kind;
    u8 pad2A4[0x2B8 - 0x2A4];
    f32 next_rot_rate;
    u8 pad2BC[0x2C8 - 0x2BC];
    f32 next_pos_rate;
    u8 pad2CC[0x458 - 0x2CC];
    s32 reset_timer;
    u8 pad45C[4];
} Cam_00573208;

extern Cam_00573208 mp_game_cameras[];
extern s32 mp_current_mode;
extern s32 mp_pending_game_mode;
extern f32 D_L39_0024B790;
extern f32 D_L39_0024B794;
__asm__(".extern D_L39_0024B790, 4");
__asm__(".extern D_L39_0024B794, 4");

/* Per-frame check of a camera mode: leaves it once another camera class is requested. Requests 4
   and 0x51 cut straight out; any other blends back, with a different ending kind for hero state
   type 0x1C. */
void func_L39_00573208(Obj_00573208 *camera_object) {
    Cam_00573208 *camera = &mp_game_cameras[camera_object->player];
    Sub_00573208 *hero_copy = &camera->sub;
    if (hero_copy->requested_class == camera_object->cam_class && mp_current_mode == 0 &&
        (mp_pending_game_mode == 0 || mp_pending_game_mode == -2)) return;
    if (hero_copy->requested_class != 4 && hero_copy->requested_class != 0x51) {
        camera->blend_kind = 0;
        if (hero_copy->state_type == 0x1C) camera_object->ending = 3; else camera_object->ending = 2;
        (mp_game_cameras + camera_object->player)->next_pos_rate = D_L39_0024B794;
        mp_game_cameras[camera_object->player].next_rot_rate = D_L39_0024B790;
    } else {
        camera->reset_timer = 2;
        camera_object->ending = 1;
    }
}
/* localdecomp:end func_L39_00573208 */

/* localdecomp:start func_L39_005732E0 */
typedef int Q_005732E0 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x84];
    s16 h84;
    u8 pad86[0x94 - 0x86];
    s32 w94;
} Obj_005732E0;

typedef struct {
    u8 pad0[0x1C];
    u8 *p1C;
    u8 pad20[0x20 - 0x20];
} Slot_005732E0;

typedef struct {
    u8 pad0[0x20];
    s32 arr[9];
    u8 pad44[0x44 - 0x44];
    s16 h44;
    s16 h46;
    s16 h48;
} CameraMatchStartVars;

extern Slot_005732E0 *level_cameras_mp;
extern u8 *mp_level_cuboids;
extern s32 rand_int_mp(s32 a, s32 b);
extern void copy_memory_aligned(void *, void *, s32);

/* Initialises the camera of class 0x21 (probably an overview shot) for player 0: picks one of
   its settings' cuboids at random, takes position and angles from it and starts a 25-frame
   fade-in timer. */
void camera_match_start_init_mp(Obj_005732E0 *camera_object) {
    CameraMatchStartVars *pvars;
    s32 *cuboids;
    u8 *q;
    u8 *cuboid;
    s32 count;
    s32 i;
    if (camera_object->w94 > 0) return;
    pvars = (CameraMatchStartVars *)level_cameras_mp[camera_object->h84].p1C;
    cuboids = pvars->arr;
    count = 0;
    q = (u8 *)camera_object + 0x74;
    for (i = 0; i < 9; i++) {
        if (cuboids[i] != -1) count++;
    }
    if (count == 1) {
        i = 0;
    } else {
        i = rand_int_mp(0, count - 1);
    }
    if (*(s32 *)((u8 *)cuboids + (i << 2)) == -1) i = 0;
    if (*(s32 *)((u8 *)cuboids + (i << 2)) != -1) {
        cuboid = mp_level_cuboids + (*(s32 *)((u8 *)cuboids + (i << 2)) << 7);
        *(Q_005732E0 *)((u8 *)camera_object + 0x30) = *(Q_005732E0 *)(cuboid + 0x30);
        *(Q_005732E0 *)((u8 *)camera_object + 0x40) = *(Q_005732E0 *)(cuboid + 0x70);
        copy_memory_aligned(camera_object, cuboid, 0x30);
    }
    *(s16 *)(q + 0xA) = 0;
    pvars->h44 = 0x19;
    pvars->h48 = 0;
    pvars->h46 = 0;
}
/* localdecomp:end func_L39_005732E0 */

/* localdecomp:start func_L39_005733F8 */
typedef struct { u8 p0[0x46]; s16 h46; } Info_005733F8;
extern u8 *camera_find_by_class(s32, s32);
/* Starts the 25-frame fade-out of player 0's class 0x21 camera. */
void camera_match_start_fade_out_mp(void) {
    u8 *camera_object = camera_find_by_class(0, 0x21);
    ((Info_005733F8 *)level_cameras_mp[*(s16 *)(camera_object + 0x84)].p1C)->h46 = 0x19;
}
/* localdecomp:end func_L39_005733F8 */

/* localdecomp:start func_L39_00573438 */
typedef struct {
    u8 pad00[0x46];
    s16 fade_out_frames;
    s16 frames_run;
} CameraMatchStartTimers;
extern u8 *camera_find_by_class(s32, s32);

/* Returns 1 when player 0's class 0x21 camera has run for at least 126 frames; with a zero
   argument its fade-out must also have finished. */
s32 camera_match_start_is_done_mp(s32 ignore_fade) {
    CameraMatchStartTimers *pvars = (CameraMatchStartTimers *)level_cameras_mp[*(s16 *)(camera_find_by_class(0, 0x21) + 0x84)].p1C;
    s32 done = 0;
    if (ignore_fade != 0 ? pvars->frames_run >= 0x7E : (pvars->frames_run >= 0x7E && pvars->fade_out_frames <= 0)) done = 1;
    return done;
}
/* localdecomp:end func_L39_00573438 */

/* localdecomp:start func_L39_005734C0 */
extern s32 mp_last_local_player_index;
extern f32 screen_fade_mp;

/* Condition of the class 0x21 camera for player 0: returns 1 while the game mode is non-zero,
   else -1; other players get -1. Without split screen it also advances the fade-in. */
s32 camera_match_start_check_mp(Obj_005732E0 *camera_object) {
    u8 *pvars;
    f32 fade;

    if (camera_object->w94 > 0) {
        return -1;
    }
    pvars = level_cameras_mp[camera_object->h84].p1C;
    if (mp_last_local_player_index == 0) {
        if (*(s16 *)(pvars + 0x44) > 0) {
            fade = (f32)*(s16 *)(pvars + 0x44) / 25.0f;
            if (1.0f < fade) {
                fade = 1.0f;
            }
            if (fade < 0.0f) {
                fade = 0.0f;
            }
            screen_fade_mp = fade;
            *(u16 *)(pvars + 0x44) -= 1;
        }
    }
    return mp_current_mode ? 1 : -1;
}
/* localdecomp:end func_L39_005734C0 */
