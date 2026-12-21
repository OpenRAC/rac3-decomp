#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0027BD70);
/* localdecomp:start mp_set_camera_fov */
typedef struct CameraFov {
    u8 pad0[0x424];
    f32 target;
    f32 current;
    f32 rate;
    f32 limit;
    f32 bias;
    u8 mode;
    u8 dirty;
    s16 frames;
    f32 inverseDuration;
    f32 start;
    u8 pad444[0x460 - 0x444];
} CameraFov;
extern CameraFov mp_camera_table[];

/* mp_set_camera_fov: Set a camera's field of view. Modes 1 and 2 time a transition over frames.
   Mode 3 stores three extra tuning values with the target. */
void mp_set_camera_fov(s32 cameraIndex, s32 frames, s32 mode, f32 target, f32 rate, f32 limit, f32 bias)
{
    CameraFov *camera = &mp_camera_table[cameraIndex];

    switch (mode) {
    case 0:
        camera->target = target;
        camera->dirty = 1;
        camera->mode = 0;
        break;
    case 1:
    case 2:
        if (frames == 0) {
            camera->target = target;
            camera->mode = 0;
        } else {
            camera->mode = mode;
            camera->start = camera->current;
            camera->frames = frames;
            camera->inverseDuration = 1.0f / (f32)frames;
        }
        camera->dirty = 1;
        break;
    case 3:
        camera->mode = mode;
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
typedef struct { s32 slot0, canOverride, slot2, slot3, slot4; } CameraClass;
extern CameraClass mp_camera_class_table[];
typedef struct { u8 p0[0xC]; s32 volumeIndex; } VolumeTrigger;
typedef struct { u8 p0[0x1C]; VolumeTrigger *trigger; } TriggerRef;
typedef struct { u8 p0[0x24C]; s32 mode; u8 p250[0x460 - 0x250]; } PlayerCamera;
extern u8 *mp_camera_trigger_refs;
extern PlayerCamera mp_camera_table_short[];
extern u8 mp_camera_player_states[];
extern s32 mp_point_in_volume(void *, s32, void *);
/* mp_camera_can_override: Return 1 if the candidate may replace the current camera for this
   player, else 0. Consult the class callback before checking priority, volume or mode. */
s32 func_0027BE90(s32 player, u8 *candidate, u8 *current) {
    u8 *settings = candidate + 0x74;
    s32 (*canOverride)(u8 *, u8 *);
    s32 decision;
    if (candidate[0x7C] == 0) return 0;
    canOverride = (s32 (*)(u8 *, u8 *))mp_camera_class_table[*(s16 *)(candidate + 0x8C)].canOverride;
    if (canOverride != 0) {
        decision = canOverride(candidate, current);
        if (decision == -1) return 0;
        if (decision == 1) return 1;
    }
    switch (*(s32 *)settings) {
    case 1:
    case 2:
        if (settings[9] == 0) break;
    case 0:
        if (current == 0) return 1;
        if (*(s16 *)(current + 0x7E) != 0) return 1;
        if (settings[8] > current[0x7C]) return 1;
        break;
    case 4: {
        VolumeTrigger *trigger = ((TriggerRef *)(mp_camera_trigger_refs + *(s16 *)(candidate + 0x84) * 32))->trigger;
        if (current != 0 && *(s16 *)(current + 0x7E) == 0 && !(settings[8] > current[0x7C])) break;
        { u8 *playerState = mp_camera_player_states + player * 0x460; if (mp_point_in_volume(playerState + 0x40, trigger->volumeIndex, 0) != 0) return 1; }
        break;
    }
    case 7: {
        s32 requiredMode = *(s16 *)(candidate + 0x86);
        if (requiredMode != ((PlayerCamera *)(player * 0x460 + (s32)mp_camera_table_short))->mode) break;
        if (*(s16 *)(current + 0x7E) == 0 && !(settings[8] > current[0x7C])) break;
        return requiredMode != 3;
    }
    }
    return 0;
}
/* localdecomp:end func_0027BE90 */
LINKER_REMNANT("asm/mp_core/remnants", func_0027C038);

/* localdecomp:start mp_build_view_matrices */
typedef int u128_t __attribute__((mode(TI)));
extern void mp_scale_vector_xyz(f32 *, void *, f32);
extern void func_00280920();
typedef struct { f32 x, y, z, w; } CameraAxis;
typedef union { u128_t bits; CameraAxis axis; } AxisWord;
extern u8 mp_active_camera_0027C118[];
extern u8 mp_view_parameters_0027C118[];
extern u8 mp_scaled_view_matrix[];
extern u8 mp_mirror_input_0027C118;
extern void mp_cross_product();
extern void mp_scale_vector_xyzw_0027C118(void *, void *, f32);
/* mp_build_view_matrices: Turn the camera axes into a view rotation and compose it with the
   projection matrices. Save the rotation and scaled eye position for the vector unit. */
void mp_build_view_matrices(void) {
    AxisWord axes[4];
    f32 *matrix;
    f32 biasX, biasY, biasZ;
    u8 *view;
    if (mp_mirror_input_0027C118 != 0) {
        mp_cross_product(mp_active_camera_0027C118 + 0x170, mp_active_camera_0027C118 + 0x180, mp_active_camera_0027C118 + 0x160);
    }
    axes[0].bits = *(u128_t *)(mp_active_camera_0027C118 + 0x160);
    axes[1].bits = *(u128_t *)(mp_active_camera_0027C118 + 0x170);
    axes[2].bits = *(u128_t *)(mp_active_camera_0027C118 + 0x180);
    matrix = (f32 *)mp_active_camera_0027C118;
    matrix[0] = -axes[1].axis.x;
    matrix[4] = -axes[1].axis.y;
    matrix[8] = -axes[1].axis.z;
    matrix[1] = -axes[2].axis.x;
    matrix[5] = -axes[2].axis.y;
    matrix[9] = -axes[2].axis.z;
    matrix[2] = axes[0].axis.x;
    matrix[6] = axes[0].axis.y;
    matrix[10] = axes[0].axis.z;
    matrix[15] = 1.0f;
    matrix[12] = 0;
    matrix[13] = 0;
    matrix[14] = 0;
    matrix[3] = 0;
    matrix[7] = 0;
    matrix[11] = 0;
    func_00280920(mp_active_camera_0027C118 + 0x40, mp_view_parameters_0027C118 + 0xC0, matrix);
    func_00280920(mp_active_camera_0027C118 + 0x80, mp_view_parameters_0027C118 + 0x100, matrix);
    view = mp_view_parameters_0027C118;
    biasX = *(f32 *)(view + 0x1A0);
    biasY = *(f32 *)(view + 0x1A4);
    biasZ = *(f32 *)(view + 0x1A8);
    matrix[32] += matrix[35] * biasX;
    matrix[33] += matrix[35] * biasY;
    matrix[34] += matrix[35] * biasZ;
    matrix[36] += matrix[39] * biasX;
    matrix[37] += matrix[39] * biasY;
    matrix[38] += matrix[39] * biasZ;
    matrix[40] += matrix[43] * biasX;
    matrix[41] += matrix[43] * biasY;
    matrix[42] += matrix[43] * biasZ;
    matrix[44] += matrix[47] * biasX;
    matrix[45] += matrix[47] * biasY;
    matrix[46] += matrix[47] * biasZ;
    func_00280920(mp_active_camera_0027C118 + 0xC0, mp_view_parameters_0027C118 + 0x140, matrix);
    mp_scale_vector_xyzw_0027C118(mp_active_camera_0027C118 + 0x100, mp_view_parameters_0027C118 + 0x140, *(f32 *)(view + 0x1C0));
    mp_scale_vector_xyzw_0027C118(mp_active_camera_0027C118 + 0x110, mp_view_parameters_0027C118 + 0x150, *(f32 *)(view + 0x1C4));
    *(u128_t *)((u8 *)matrix + 0x120) = *(u128_t *)(view + 0x160);
    *(u128_t *)((u8 *)matrix + 0x130) = *(u128_t *)(view + 0x170);
    func_00280920(mp_active_camera_0027C118 + 0x100, mp_active_camera_0027C118 + 0x100, matrix);
    *(u128_t *)(mp_scaled_view_matrix + 0x00) = *(u128_t *)(mp_active_camera_0027C118 + 0x00);
    *(u128_t *)(mp_scaled_view_matrix + 0x10) = *(u128_t *)(mp_active_camera_0027C118 + 0x10);
    *(u128_t *)(mp_scaled_view_matrix + 0x20) = *(u128_t *)(mp_active_camera_0027C118 + 0x20);
    mp_scale_vector_xyz((f32 *)(mp_scaled_view_matrix + 0x30), mp_active_camera_0027C118 + 0x140, 1024.0f);
    *(f32 *)(mp_scaled_view_matrix + 0x3C) = 1024.0f;
}
/* localdecomp:end mp_build_view_matrices */
