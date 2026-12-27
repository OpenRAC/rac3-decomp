#include "common.h"
#include "structs/mp_core_records.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0027BD70);
/* localdecomp:start mp_set_camera_fov */
extern struct MpCameraTable mp_camera_table[];

/*
 * Set a camera's field of view. Modes 1 and 2 time a transition over frames. Mode 3 stores three
 * extra tuning values with the target.
 */
void mp_set_camera_fov(s32 cameraIndex, s32 frames, s32 mode, f32 target, f32 rate, f32 limit, f32 bias)
{
    struct MpCameraTable *camera = &mp_camera_table[cameraIndex];

    switch (mode) {
    case 0:
        camera->target = target;
        camera->dirty = 1;
        camera->unk_438 = 0;
        break;
    case 1:
    case 2:
        if (frames == 0) {
            camera->target = target;
            camera->unk_438 = 0;
        } else {
            camera->unk_438 = mode;
            camera->start = camera->current;
            camera->frames = frames;
            camera->inverse_duration = 1.0f / (f32)frames;
        }
        camera->dirty = 1;
        break;
    case 3:
        camera->unk_438 = mode;
        camera->target = target;
        camera->dirty = 1;
        camera->rate = rate;
        camera->limit = limit;
        camera->bias = bias;
        break;
    }
}
/* localdecomp:end mp_set_camera_fov */
LINKER_REMNANT("asm/mp_core/remnants", func_0027BE58);
/* localdecomp:start func_0027BE90 */
typedef struct {
    /* 0x00 */ s32 slot0;
    /* 0x04 */ s32 canOverride;
    /* 0x08 */ s32 slot2;
    /* 0x0C */ s32 slot3;
    /* 0x10 */ s32 slot4;
} CameraClass;
extern CameraClass mp_camera_class_table[];
typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 volumeIndex;
} VolumeTrigger;
typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ VolumeTrigger *trigger;
} TriggerRef;
extern u8 *mp_camera_trigger_refs;
extern struct MpCameraTable mp_camera_table_short[];
extern u8 mp_camera_player_states[];
extern s32 mp_point_in_volume(void *, s32, void *);
/*
 * Return 1 if the candidate may replace the current camera for this player, else 0. Consult the
 * class callback before checking priority, volume or mode.
 */
s32 func_0027BE90(s32 player, struct Class0027be90Candidate *candidate, struct CameraCurrent *current) {
    struct Class0027be90Settings *settings = &candidate->unk_00[116];
    s32 (*canOverride)(u8 *, u8 *);
    s32 decision;
    if (candidate->unk_7C == 0) return 0;
    canOverride = (s32 (*)(u8 *, u8 *))mp_camera_class_table[candidate->mp_camera_class_index].canOverride;
    if (canOverride != 0) {
        decision = canOverride(candidate, current);
        if (decision == -1) return 0;
        if (decision == 1) return 1;
    }
    switch (settings->state) {
    case 1:
    case 2:
        if (settings->unk_09 == 0) break;
    case 0:
        if (current == 0) return 1;
        if (current->unk_7E != 0) return 1;
        if (settings->unk_08 > current->unk_7C) return 1;
        break;
    case 4: {
        VolumeTrigger *trigger = ((TriggerRef *)(mp_camera_trigger_refs + candidate->unk_84 * 32))->trigger;
        if (current != 0 && current->unk_7E == 0 && !(settings->unk_08 > current->unk_7C)) break;
        { u8 *playerState = mp_camera_player_states + player * 0x460; if (mp_point_in_volume(playerState + 0x40, trigger->volumeIndex, 0) != 0) return 1; }
        break;
    }
    case 7: {
        s32 requiredMode = candidate->required_mode;
        if (requiredMode != ((struct MpCameraTable *)(player * 0x460 + (s32)mp_camera_table_short))->unk_24C) break;
        if (current->unk_7E == 0 && !(settings->unk_08 > current->unk_7C)) break;
        return requiredMode != 3;
    }
    }
    return 0;
}
/* localdecomp:end func_0027BE90 */
LINKER_REMNANT("asm/mp_core/remnants", func_0027C038);

/* localdecomp:start mp_build_view_matrices */
extern void mp_scale_vector_xyz(f32 *, void *, f32);
extern void func_00280920();
typedef union {
    vu0_q bits;
    Vec4f axis;
} AxisWord;
extern u8 mp_active_camera_0027C118[];
extern u8 mp_view_parameters_0027C118[];
extern u8 mp_scaled_view_matrix[];
extern u8 mp_mirror_input_0027C118;
extern void mp_cross_product();
extern void mp_scale_vector_xyzw_0027C118(void *, void *, f32);

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
} MpScaledViewMatrixData;

typedef struct {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ vu0_q unk_20;
    /* 0x030 */ u8 pad_30[0x130];
    /* 0x160 */ vu0_q unk_160;
    /* 0x170 */ vu0_q unk_170;
    /* 0x180 */ vu0_q unk_180;
} MpActiveCameraData;


/*
 * Turn the camera axes into a view rotation and compose it with the projection matrices. Save the
 * rotation and scaled eye position for the vector unit.
 */
void mp_build_view_matrices(void) {
    AxisWord axes[4];
    struct MpActiveCamera *matrix;
    f32 biasX, biasY, biasZ;
    struct MpViewParameter *view;
    if (mp_mirror_input_0027C118 != 0) {
        mp_cross_product(mp_active_camera_0027C118 + 0x170, mp_active_camera_0027C118 + 0x180, mp_active_camera_0027C118 + 0x160);
    }
    axes[0].bits = *(vu0_q *)&((MpActiveCameraData *)mp_active_camera_0027C118)->unk_160;
    axes[1].bits = *(vu0_q *)&((MpActiveCameraData *)mp_active_camera_0027C118)->unk_170;
    axes[2].bits = *(vu0_q *)&((MpActiveCameraData *)mp_active_camera_0027C118)->unk_180;
    matrix = (struct MpActiveCamera *)mp_active_camera_0027C118;
    matrix->unk_00 = -axes[1].axis.x;
    matrix->unk_10 = -axes[1].axis.y;
    matrix->unk_20 = -axes[1].axis.z;
    matrix->unk_04 = -axes[2].axis.x;
    matrix->unk_14 = -axes[2].axis.y;
    matrix->unk_24 = -axes[2].axis.z;
    matrix->axis_x = axes[0].axis.x;
    matrix->axis_y = axes[0].axis.y;
    matrix->axis_z = axes[0].axis.z;
    matrix->unk_3C = 1.0f;
    matrix->unk_30 = 0;
    matrix->unk_34 = 0;
    matrix->unk_38 = 0;
    matrix->unk_0C = 0;
    matrix->unk_1C = 0;
    matrix->unk_2C = 0;
    func_00280920(mp_active_camera_0027C118 + 0x40, mp_view_parameters_0027C118 + 0xC0, matrix);
    func_00280920(mp_active_camera_0027C118 + 0x80, mp_view_parameters_0027C118 + 0x100, matrix);
    view = mp_view_parameters_0027C118;
    biasX = view->bias_x;
    biasY = view->bias_y;
    biasZ = view->bias_z;
    matrix->unk_80 += matrix->unk_8C * biasX;
    matrix->unk_84 += matrix->unk_8C * biasY;
    matrix->unk_88 += matrix->unk_8C * biasZ;
    matrix->unk_90 += matrix->unk_9C * biasX;
    matrix->unk_94 += matrix->unk_9C * biasY;
    matrix->unk_98 += matrix->unk_9C * biasZ;
    matrix->unk_A0 += matrix->unk_AC * biasX;
    matrix->unk_A4 += matrix->unk_AC * biasY;
    matrix->unk_A8 += matrix->unk_AC * biasZ;
    matrix->unk_B0 += matrix->unk_BC * biasX;
    matrix->unk_B4 += matrix->unk_BC * biasY;
    matrix->unk_B8 += matrix->unk_BC * biasZ;
    func_00280920(mp_active_camera_0027C118 + 0xC0, mp_view_parameters_0027C118 + 0x140, matrix);
    mp_scale_vector_xyzw_0027C118(mp_active_camera_0027C118 + 0x100, mp_view_parameters_0027C118 + 0x140, view->scale_1C0);
    mp_scale_vector_xyzw_0027C118(mp_active_camera_0027C118 + 0x110, mp_view_parameters_0027C118 + 0x150, view->scale_1C4);
    matrix->unk_120 = view->unk_160;
    matrix->unk_130 = view->unk_170;
    func_00280920(mp_active_camera_0027C118 + 0x100, mp_active_camera_0027C118 + 0x100, matrix);
    ((MpScaledViewMatrixData *)mp_scaled_view_matrix)->unk_00 = ((MpActiveCameraData *)mp_active_camera_0027C118)->unk_00;
    ((MpScaledViewMatrixData *)mp_scaled_view_matrix)->unk_10 = ((MpActiveCameraData *)mp_active_camera_0027C118)->unk_10;
    ((MpScaledViewMatrixData *)mp_scaled_view_matrix)->unk_20 = ((MpActiveCameraData *)mp_active_camera_0027C118)->unk_20;
    mp_scale_vector_xyz((f32 *)(mp_scaled_view_matrix + 0x30), mp_active_camera_0027C118 + 0x140, 1024.0f);
    ((struct MpBuildViewMatricesMpScaledViewMatrix *)mp_scaled_view_matrix)->unk_3C = 1024.0f;
}
/* localdecomp:end mp_build_view_matrices */
