#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/camera/camera_moby_hide_update_mp.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"


extern struct GameCamera mp_game_cameras[];
extern s32 mp_current_mode;
extern struct LevelCamerasMp *level_cameras_mp;
extern void copy_memory_aligned(void *, void *, s32);

/* localdecomp:start func_L39_00573580 */


typedef struct {
    u8 pad0[0x44];
    s16 fade_in_frames;
    s16 fade_out_frames;
    u16 frames_run;
} CameraMobyHideVarsMp;


extern struct Moby *mp_moby_instances;
extern struct Moby *mp_moby_instances_last;
extern f32 screen_fade_mp[] __attribute__((section(".sdata")));
extern f32 angle_add(f32, f32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void matrix_from_angles(void *, void *);

/* Update of the class 0x21 camera: hides a fixed list of moby classes (sets mode bit 1), slowly
   turns, applies the fade-in or fade-out level and rebuilds the camera basis from its angles. */
void camera_moby_hide_update_mp(CameraMobyHideObjectMp *camera_object) {
    f32 matrix[16];
    CameraMobyHideVarsMp *pvars;
    struct Moby *moby;
    f32 fade_in;
    f32 fade_out;
    if (camera_object->unk_94 > 0) return;
    pvars = (CameraMobyHideVarsMp *)level_cameras_mp[camera_object->unk_84].info;
    for (moby = mp_moby_instances; moby < mp_moby_instances_last; moby++) {
        s16 moby_class = moby->oclass;
        if (moby_class == 0x171C || moby_class == 0x18CB || moby_class == 0x18CC || moby_class == 0x18CF || moby_class == 0x18CD ||
            moby_class == 0x1ADC || moby_class == 0x16DB || moby_class == 0x1CFC || moby_class == 0x1E68 || moby_class == 0x1E07 ||
            moby_class == 0x1CFB || moby_class == 0x1E77 || moby_class == 0x1E78 || moby_class == 0x1CFD || moby_class == 0x1CFE ||
            moby_class == 0x1E4C || moby_class == 0x1E65 || moby_class == 0x1E4D || moby_class == 0x1E69 || moby_class == 0x1E59 ||
            moby_class == 0x1E7A || moby_class == 0x1E83 || moby_class == 0x109D || moby_class == 0x109A || moby_class == 0x109E ||
            moby_class == 0x109F || moby_class == 0x1A1B || moby_class == 0x1A91 || moby_class == 0x1094 || moby_class == 0x1087 ||
            moby_class == 0x1096 || moby_class == 0x1089 || moby_class == 0x108A || moby_class == 0x18AB || moby_class == 0x18DF ||
            moby_class == 0x1098 || moby_class == 0x1099 || moby_class == 0x10A4 || moby_class == 0x10A5 || moby_class == 0x10A7 ||
            moby_class == 0x1BDD || moby_class == 0x1BDE) {
            moby->mode_flags |= 1;
        }
    }
    camera_object->angle = angle_add(camera_object->angle, 0.005235988f);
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
    matrix_from_angles(matrix, camera_object->unk_40);
    copy_memory_aligned(camera_object, matrix, 0x30);
}
/* localdecomp:end func_L39_00573580 */

/* localdecomp:start func_L39_00573948 */
typedef struct {
    u8 pad0[0x7E];
    s16 ending;
    u8 pad80[4];
    s16 level_camera_index;
    u8 pad86[0xE];
    s32 player;
} CameraMobyHideCheckObjectMp;


extern s32 mp_last_local_player_index;
extern f32 screen_fade_mp_00573948;

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s16 unk_44;
} CameraMobyHideUpdateMpPvars;


/* Check of the class 0x21 camera: once the game mode is 0 again, restores the field of view,
   ends the camera with a cut and unhides the moby classes its update hid. */
void camera_moby_hide_check_mp(CameraMobyHideCheckObjectMp *camera_object) {
    struct Moby *moby;
    CameraMobyHideUpdateMpPvars *pvars;
    struct Moby *end;
    if (camera_object->player > 0) return;
    if (mp_current_mode != 0) return;
    pvars = (u8 *)level_cameras_mp[camera_object->level_camera_index].info;
    if (mp_last_local_player_index != 0) {
        screen_fade_mp_00573948 = 0.0f;
    } else {
        pvars->unk_44 = 0x19;
    }
    camera_fov_set(0, 0, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
    camera_object->ending = 4;
    (mp_game_cameras + camera_object->player)->reset_timer = 3;
    for (moby = mp_moby_instances; moby < mp_moby_instances_last; moby++) {
        s32 moby_class = moby->oclass;
        if (moby_class == 0x171C || moby_class == 0x18CB || moby_class == 0x18CC || moby_class == 0x18CF || moby_class == 0x18CD ||
            moby_class == 0x1ADC || moby_class == 0x16DB || moby_class == 0x1CFC || moby_class == 0x1E68 || moby_class == 0x1E07 ||
            moby_class == 0x1CFB || moby_class == 0x1E77 || moby_class == 0x1E78 || moby_class == 0x1CFD || moby_class == 0x1CFE ||
            moby_class == 0x1E4C || moby_class == 0x1E65 || moby_class == 0x1E4D || moby_class == 0x1E69 || moby_class == 0x1E59 ||
            moby_class == 0x1E7A || moby_class == 0x1E83 || moby_class == 0x109D || moby_class == 0x109A || moby_class == 0x109E ||
            moby_class == 0x109F || moby_class == 0x1A1B || moby_class == 0x1A91 || moby_class == 0x1094 || moby_class == 0x1087 ||
            moby_class == 0x1096 || moby_class == 0x1089 || moby_class == 0x108A || moby_class == 0x18AB || moby_class == 0x18DF ||
            moby_class == 0x1098 || moby_class == 0x1099 || moby_class == 0x10A4 || moby_class == 0x10A5 || moby_class == 0x10A7 ||
            moby_class == 0x1BDD || moby_class == 0x1BDE) {
            if ((*(unsigned long *)&moby->update_dist & 0x104000000000L) != 0x4000000000L) {
                moby->mode_flags &= 0xFFFE;
            }
        }
    }
}
/* localdecomp:end func_L39_00573948 */
