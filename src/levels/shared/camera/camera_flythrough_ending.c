#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003D0D08 */
extern u8 *current_camera_aquatos[];
extern u8 *level_cameras_aquatos;
extern f32 screen_fade_level;

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s16 unk_14;
} CameraFlythroughEndingRecord;

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CurrentCameraAquatosData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x68];
    /* 0x70 */ s32 unk_70;
} CameraFlythroughEndingLevelCamerasAquatos;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ s32 unk_70;
} CameraFlythroughEndingLevelCamerasAquatosUnk04;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} LevelCamerasAquatoEntry;






/*
 * Returns 1 unless the halfword of the first record of `current_camera_aquatos` is 0x13; in that
 * case follows entry index of the table at `level_cameras_aquatos` to a record and returns 1 when
 * its +0x14 is 3, or is 1 while `screen_fade_level` is 1.0.
 */
s32 camera_flythrough_ending(s32 index) {
    CameraFlythroughEndingRecord *record;

    if (((CurrentCameraAquatosData *)current_camera_aquatos[0])->unk_86 != 0x13) {
        return 1;
    }
    record = (u8 *)(((CameraFlythroughEndingLevelCamerasAquatosUnk04 *)((CameraFlythroughEndingLevelCamerasAquatos *)(((LevelCamerasAquatoEntry *)level_cameras_aquatos)[index].unk_1C))->unk_04)->unk_70 + 0x40);
    if (record->unk_14 == 1 && 1.0f == screen_fade_level) {
        return 1;
    }
    return record->unk_14 == 3;
}
/* localdecomp:end func_L08_003D0D08 */
