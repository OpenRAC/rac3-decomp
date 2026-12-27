#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_mode_eligible_mp.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L39_005794E0 */
__asm__(".extern D_L39_0024B850, 16");
typedef struct {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ u8 priority;
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 ending;
} ActiveCameraState;
typedef struct {
    /* 0x00 */ u32 type;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u8 priority;
    /* 0x09 */ u8 asked_for;
} CameraActivationRule;
typedef struct {
    u8 unk_00[0x74];
    CameraActivationRule g;
    u8 unk_80[0x84 - 0x80];
    s16 record_index;
    s16 cam_class;
    u8 unk_88[4];
    s16 mode_row;
} CameraCandidate;
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 (*unk_04)(void *, void *);
    /* 0x08 */ u8 unk_08[0x14 - 8];
} T_005794E0;
typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u8 point[0x10];
} V_005794E0;
typedef struct {
    /* 0x000 */ u8 unk_00[0x150];
    /* 0x150 */ V_005794E0 unk_150;
    /* 0x1A0 */ u8 unk_1A0[0x24C - 0x1A0];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 unk_250[0x460 - 0x250];
} PlayerCameraViewMp;
extern T_005794E0 camera_mode_table[];
extern struct LevelCamerasMp *level_cameras_mp;
extern PlayerCameraViewMp mp_game_cameras[];
extern s32 point_in_cuboid(void *, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ void *unk_0C;
} CameraModeEligibleMpPvars;


/* Decides whether a camera mode object may take over from the current camera for a player:
   returns 1 if so. Asks the mode's own condition first, then applies the object's activation
   rule (always over a lower priority or an ending camera, only if asked for, inside its cuboid,
   or on a matching request). */
s32 camera_mode_eligible_mp(s32 player, CameraCandidate *candidate, ActiveCameraState *current) {
    CameraActivationRule *activation = &candidate->g;
    s32 answer;
    s32 cam_class;
    CameraModeEligibleMpPvars *pvars;
    PlayerCameraViewMp *camera;

    if (candidate->g.priority == 0) {
        return 0;
    }
    if (camera_mode_table[candidate->mode_row].unk_04 != 0) {
        answer = camera_mode_table[candidate->mode_row].unk_04(candidate, current);
        if (answer == -1) return 0;
        if (answer == 1) return 1;
    }
    switch (activation->type) {
    case 1:
    case 2:
        if (activation->asked_for == 0) break;
    case 0:
        if (current == 0) return 1;
        if (current->ending != 0) return 1;
        if (activation->priority > current->priority) return 1;
        break;
    case 4:
        pvars = (u8 *)level_cameras_mp[candidate->record_index].info;
        if (current != 0 && current->ending == 0 && !(activation->priority > current->priority)) break;
        if (point_in_cuboid(mp_game_cameras[player].unk_150.point, pvars->unk_0C, 0)) return 1;
        break;
    case 7:
        camera = &mp_game_cameras[player];
        cam_class = candidate->cam_class;
        if (cam_class != camera->unk_24C) break;
        if (current->ending == 0 && !(activation->priority > current->priority)) break;
        return cam_class != 3;
    }
    return 0;
}
/* localdecomp:end func_L39_005794E0 */
