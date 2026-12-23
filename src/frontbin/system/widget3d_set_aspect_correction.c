#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/widget3d_set_aspect_correction.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void widget3d_set_aspect_correction(u8);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003A9CA8 */
extern u8 front_widget3d_aspect_correction_on;
/* Sets the flag that makes 3D widgets scale themselves by the aspect correction factors (1.18
   horizontally, 1.126 vertically). */
void widget3d_set_aspect_correction(u8 enabled) { front_widget3d_aspect_correction_on = enabled; }
/* localdecomp:end func_003A9CA8 */

/* localdecomp:start func_003A9CB0 */
extern u8 front_widget3d_aspect_correction_on;
/* Returns the 3D widget aspect correction flag. */
u8 widget3d_get_aspect_correction(void) {
    return front_widget3d_aspect_correction_on;
}
/* localdecomp:end func_003A9CB0 */

/* localdecomp:start func_003A9CB8 */
#include "vu0.h"

typedef struct {
    unsigned long x0;
    s16 x8;
    s16 xA;
    s16 xC;
    s16 xE;
} Widget3dTextureEntry;

typedef struct {
    s32 w[4];
} Widget3dTextureSource;

typedef struct {
    u8 p0[6];
    s16 texture_count;
    u8 p8[4];
    f32 fC;
    u32 x10;
    u32 x14;
    u32 textures;
    u32 x1C;
    u32 x20;
} Widget3dModel;

/* from rac2-decomp's func_00300618 */
/* Prepares a loaded 3D widget model in place: turns its offsets into pointers, rescales it, and
   rewrites each texture entry as integer position and log2 width and height. Returns the model. */
Widget3dModel *widget3d_fix_up(Widget3dModel *model) {
    u32 base = (u32)model;
    Widget3dTextureSource *source;
    s32 i;
    model->x10 += base;
    model->x14 += base;
    model->textures += base;
    model->x1C += base;
    if (model->x20 != 0) model->x20 += base;
    i = 0;
    source = (Widget3dTextureSource *)model->textures;
    model->fC *= 0.0032116016f;
    if (model->texture_count > 0) {
        do {
            s32 a = source->w[0];
            s32 b = source->w[1];
            s32 c = source->w[2];
            s32 d = source->w[3];
            ((Widget3dTextureEntry *)model->textures)[i].xA = a >> 4;
            source++;
            ((Widget3dTextureEntry *)model->textures)[i].x8 = b >> 4;
            ((Widget3dTextureEntry *)model->textures)[i].xC = 30 - plzcw_asm(c);
            ((Widget3dTextureEntry *)model->textures)[i].xE = 30 - plzcw_asm(d);
            ((Widget3dTextureEntry *)model->textures)[i].x0 = 0;
            i++;
        } while (i < model->texture_count);
    }
    return model;
}
/* localdecomp:end func_003A9CB8 */

typedef struct { u8 p0[0x16]; s16 parent; } Widget3dJoint;
typedef struct { u8 p0[4]; s16 bone_count; u8 p6[2]; s16 frame_count; s16 frame_size; u8 pC[0x14]; u8 *frames; } Widget3dModelPose;
typedef struct { f32 m[16]; } Widget3dBoneMatrix;
extern void anim_joint_key_unpack();
extern void anim_joint_key_blend(void *, void *, void *, f32);
extern void matrix_from_quat_scale_pos();
extern void mat4_multiply();
/* localdecomp:start func_003A9DB0 */
/* Builds the bone matrices of a widget model at animation time `time` (in frames), blending
   towards the following frame and then composing each bone with its parent. */
void widget3d_pose_bones(Widget3dModelPose *model, Widget3dBoneMatrix *bones, f32 time) {
    f32 tmp[12];
    s32 i;
    s32 frame = (s32)time;
    f32 blend;
    u8 *key = model->frames + frame * model->frame_size;
    for (i = 0; i < model->bone_count; i++, key += 0x18) {
        anim_joint_key_unpack(key, &bones[i]);
    }
    blend = time - cvtsw_asm(cvtws_asm(time));
    if (0.001f < blend) {
        s32 next_frame = frame + 1;
        if (!(next_frame < model->frame_count)) next_frame = 0;
        key = model->frames + next_frame * model->frame_size;
        for (i = 0; i < model->bone_count; i++, key += 0x18) {
            anim_joint_key_unpack(key, tmp);
            anim_joint_key_blend(&bones[i], &bones[i], tmp, blend);
        }
    }
    {
        Widget3dJoint *joint = (Widget3dJoint *)(model->frames + (s32)time * model->frame_size);
        s32 j;
        for (j = 0; j < model->bone_count; j++, joint++) {
            matrix_from_quat_scale_pos(&bones[j], &bones[j].m[4], &bones[j].m[8], &bones[j]);
            if (joint->parent >= 0) mat4_multiply(&bones[j], &bones[joint->parent], &bones[j]);
        }
    }
}
/* localdecomp:end func_003A9DB0 */
