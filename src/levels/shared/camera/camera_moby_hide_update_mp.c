#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/camera/camera_moby_hide_update_mp.h"

typedef struct SphereEmitterSoundDef {
    u8 pad0[0x18];
    u8 f18;
    u8 pad19[7];
} SphereEmitterSoundDef;

/* declared by functions of L39_00573208.c, which this file was cut from */
typedef struct {
    u8 pad0[0xFC];
    s32 wFC;
    s32 w100;
    s32 w104;
} CameraModeHeroViewMp;
typedef struct {
    u8 pad0[0x150];
    CameraModeHeroViewMp sub;
    u8 pad25C[0x2A3 - 0x150 - 0x108];
    u8 b2A3;
    u8 pad2A4[0x2B8 - 0x2A4];
    f32 f2B8;
    u8 pad2BC[0x2C8 - 0x2BC];
    f32 f2C8;
    u8 pad2CC[0x458 - 0x2CC];
    s32 w458;
    u8 pad45C[4];
} CameraModeViewSlotMp;
extern CameraModeViewSlotMp mp_game_cameras[];
extern s32 mp_current_mode;
typedef struct {
    u8 pad0[0x1C];
    u8 *p1C;
    u8 pad20[0x20 - 0x20];
} CameraModeRecordMp;
extern CameraModeRecordMp *level_cameras_mp;
extern void copy_memory_aligned(void *, void *, s32);

/* localdecomp:start func_L39_00573580 */
/* LOG: matches (instruction for instruction; only branch offsets differ) with --flags="-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division" plus a config/levels/divs_nops.txt row ``camera_moby_hide_update_mp` 2 2` (retail has 2 nops before each div.s).
   Levers: D_B9D0 declared as an unsized sdata array (keeps the lhu decrement after the swc1), two float temps v/w (second block gets its own reg), o->h48++ before `camera_fov_set`, struct-field store p->h34 |= 1. */
typedef struct {
    u8 pad0[0x40];
    u8 f40[8];
    f32 f48;
    u8 pad4C[0x84 - 0x4C];
    s16 h84;
    u8 pad86[0x94 - 0x86];
    s32 w94;
} CameraMobyHideObjectMp;


typedef struct {
    u8 pad0[0x44];
    s16 fade_in_frames;
    s16 fade_out_frames;
    u16 frames_run;
} CameraMobyHideVarsMp;

typedef struct {
    u8 pad0[0x34];
    u16 mode_bits;
    u8 pad36[0xAA - 0x36];
    s16 moby_class;
    u8 padAC[0x100 - 0xAC];
} CameraHiddenMobyViewMp;

extern CameraHiddenMobyViewMp *mp_moby_instances;
extern CameraHiddenMobyViewMp *mp_moby_instances_last;
extern f32 screen_fade_mp[] __attribute__((section(".sdata")));
extern f32 angle_add(f32, f32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void matrix_from_angles(void *, void *);
extern void copy_memory_aligned(void *, void *, s32);

/* Update of the class 0x21 camera: hides a fixed list of moby classes (sets mode bit 1), slowly
   turns, applies the fade-in or fade-out level and rebuilds the camera basis from its angles. */
void camera_moby_hide_update_mp(CameraMobyHideObjectMp *camera_object) {
    f32 matrix[16];
    CameraMobyHideVarsMp *pvars;
    CameraHiddenMobyViewMp *moby;
    f32 fade_in;
    f32 fade_out;
    if (camera_object->w94 > 0) return;
    pvars = (CameraMobyHideVarsMp *)level_cameras_mp[camera_object->h84].p1C;
    for (moby = mp_moby_instances; moby < mp_moby_instances_last; moby++) {
        s16 moby_class = moby->moby_class;
        if (moby_class == 0x171C || moby_class == 0x18CB || moby_class == 0x18CC || moby_class == 0x18CF || moby_class == 0x18CD ||
            moby_class == 0x1ADC || moby_class == 0x16DB || moby_class == 0x1CFC || moby_class == 0x1E68 || moby_class == 0x1E07 ||
            moby_class == 0x1CFB || moby_class == 0x1E77 || moby_class == 0x1E78 || moby_class == 0x1CFD || moby_class == 0x1CFE ||
            moby_class == 0x1E4C || moby_class == 0x1E65 || moby_class == 0x1E4D || moby_class == 0x1E69 || moby_class == 0x1E59 ||
            moby_class == 0x1E7A || moby_class == 0x1E83 || moby_class == 0x109D || moby_class == 0x109A || moby_class == 0x109E ||
            moby_class == 0x109F || moby_class == 0x1A1B || moby_class == 0x1A91 || moby_class == 0x1094 || moby_class == 0x1087 ||
            moby_class == 0x1096 || moby_class == 0x1089 || moby_class == 0x108A || moby_class == 0x18AB || moby_class == 0x18DF ||
            moby_class == 0x1098 || moby_class == 0x1099 || moby_class == 0x10A4 || moby_class == 0x10A5 || moby_class == 0x10A7 ||
            moby_class == 0x1BDD || moby_class == 0x1BDE) {
            moby->mode_bits |= 1;
        }
    }
    camera_object->f48 = angle_add(camera_object->f48, 0.005235988f);
    pvars->frames_run++;
    camera_fov_set(0, 0, 0, 1.2217305f, 0.005f, 0.2f, 0.0f);
    if (pvars->fade_in_frames >= 0) {
        fade_in = (f32)pvars->fade_in_frames / 25.0f;
        if (fade_in > 1.0f) fade_in = 1.0f;
        if (fade_in < 0.0f) fade_in = 0.0f;
        screen_fade_mp[0] = fade_in;
        pvars->fade_in_frames--;
    }
    if (pvars->fade_out_frames >= 0) {
        fade_out = (f32)pvars->fade_out_frames / 25.0f;
        if (fade_out > 1.0f) fade_out = 1.0f;
        if (fade_out < 0.0f) fade_out = 0.0f;
        screen_fade_mp[0] = 1.0f - fade_out;
        pvars->fade_out_frames--;
    }
    matrix_from_angles(matrix, camera_object->f40);
    copy_memory_aligned(camera_object, matrix, 0x30);
}
/* localdecomp:end func_L39_00573580 */

/* localdecomp:start func_L39_00573948 */
typedef struct {
    u8 pad0[0x7E];
    s16 ending;
    u8 pad80[4];
    s16 h84;
    u8 pad86[0xE];
    s32 player;
} CameraMobyHideCheckObjectMp;



extern s32 mp_last_local_player_index;
extern f32 screen_fade_mp_00573948;

/* Check of the class 0x21 camera: once the game mode is 0 again, restores the field of view,
   ends the camera with a cut and unhides the moby classes its update hid. */
void camera_moby_hide_check_mp(CameraMobyHideCheckObjectMp *camera_object) {
    CameraHiddenMobyViewMp *moby;
    u8 *pvars;
    CameraHiddenMobyViewMp *end;
    if (camera_object->player > 0) return;
    if (mp_current_mode != 0) return;
    pvars = level_cameras_mp[camera_object->h84].p1C;
    if (mp_last_local_player_index != 0) {
        screen_fade_mp_00573948 = 0.0f;
    } else {
        *(s16 *)(pvars + 0x44) = 0x19;
    }
    camera_fov_set(0, 0, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
    camera_object->ending = 4;
    (mp_game_cameras + camera_object->player)->w458 = 3;
    for (moby = mp_moby_instances; moby < mp_moby_instances_last; moby++) {
        s32 moby_class = moby->moby_class;
        if (moby_class == 0x171C || moby_class == 0x18CB || moby_class == 0x18CC || moby_class == 0x18CF || moby_class == 0x18CD ||
            moby_class == 0x1ADC || moby_class == 0x16DB || moby_class == 0x1CFC || moby_class == 0x1E68 || moby_class == 0x1E07 ||
            moby_class == 0x1CFB || moby_class == 0x1E77 || moby_class == 0x1E78 || moby_class == 0x1CFD || moby_class == 0x1CFE ||
            moby_class == 0x1E4C || moby_class == 0x1E65 || moby_class == 0x1E4D || moby_class == 0x1E69 || moby_class == 0x1E59 ||
            moby_class == 0x1E7A || moby_class == 0x1E83 || moby_class == 0x109D || moby_class == 0x109A || moby_class == 0x109E ||
            moby_class == 0x109F || moby_class == 0x1A1B || moby_class == 0x1A91 || moby_class == 0x1094 || moby_class == 0x1087 ||
            moby_class == 0x1096 || moby_class == 0x1089 || moby_class == 0x108A || moby_class == 0x18AB || moby_class == 0x18DF ||
            moby_class == 0x1098 || moby_class == 0x1099 || moby_class == 0x10A4 || moby_class == 0x10A5 || moby_class == 0x10A7 ||
            moby_class == 0x1BDD || moby_class == 0x1BDE) {
            if ((*(unsigned long *)((u8 *)moby + 0x30) & 0x104000000000L) != 0x4000000000L) {
                moby->mode_bits &= 0xFFFE;
            }
        }
    }
}
/* localdecomp:end func_L39_00573948 */
