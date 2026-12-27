#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L39_00572798 */
extern struct LevelCamerasMp *level_cameras_mp_us;
extern s32 mp_last_local_player_index_us;
extern f32 screen_fade_mp_us;
extern s32 D_L39_002412A8;

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s16 unk_44;
} CameraMatchStartInitMp4Data;


/*
 * Returns -1 when a counter is positive; otherwise fades a global value from the entry's timer
 * (/30, clamped 0..1), decrements that timer, and returns 1 or -1 depending on a global flag.
 */
s32 camera_match_start_check_mp_us(struct CameraMatchStartCheckSelf *self) {
    CameraMatchStartInitMp4Data *p;
    f32 f;
    if (self->unk_94 > 0) return -1;
    p = (u8 *)level_cameras_mp_us[self->level_cameras_index].info;
    if (!mp_last_local_player_index_us && (*(s16 *)&p->unk_44) > 0) {
            f = (p->unk_44) / 30.0f;
            if (f > 1.0f) f = 1.0f;
            if (f < 0.0f) f = 0.0f;
            screen_fade_mp_us = f;
            (*(s16 *)&p->unk_44)--;
    }
    return D_L39_002412A8 ? 1 : -1;
}
/* localdecomp:end func_L39_00572798 */
