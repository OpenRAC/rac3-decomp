#include "common.h"
#include "names/boot_elf.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void widget3d_set_aspect_correction(u8);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AA060 */
extern u8 widget3d_aspect_correction_on;
/* Sets the flag that makes 3D widgets scale themselves by the aspect correction factors (1.18
   horizontally, 1.126 vertically). */
void widget3d_set_aspect_correction(u8 enabled) { widget3d_aspect_correction_on = enabled; }
/* localdecomp:end func_003AA060 */

/* localdecomp:start func_003AA068 */
/* Returns the 3D widget aspect correction flag. */
u8 widget3d_get_aspect_correction(void) {
    return widget3d_aspect_correction_on;
}
/* localdecomp:end func_003AA068 */

/* localdecomp:start func_003AA070 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 x, y, w, h;
} Widget3dTextureSource;
typedef struct { long z; s16 y, x, w, log2_h; } Widget3dSetAspectCorrectionWidget3dTexture;
typedef struct {
    /* 0x00 */ u8 unk_00[6];
    /* 0x06 */ s16 texture_count;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 scale;
    /* 0x10 */ u8 *unk_10;
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ Widget3dSetAspectCorrectionWidget3dTexture *textures;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *unk_20;
} Widget3dModelHeader;
/* Prepares a loaded 3D widget model in place: turns its offsets into pointers, rescales it, and
   rewrites each texture entry as integer position and log2 width and height. Returns the model. */
Widget3dModelHeader *widget3d_fix_up(Widget3dModelHeader *model) {
    Widget3dTextureSource *source;
    s32 i;
    model->unk_10 += (s32)model;
    model->unk_14 += (s32)model;
    model->textures = (Widget3dSetAspectCorrectionWidget3dTexture *)((u8 *)model->textures + (s32)model);
    model->unk_1C += (s32)model;
    if (model->unk_20 != 0) model->unk_20 += (s32)model;
    model->scale *= 0.0032116016f;
    source = (Widget3dTextureSource *)model->textures;
    for (i = 0; i < model->texture_count; i++, source++) {
        s32 x = source->x >> 4;
        s32 y = source->y >> 4;
        s32 log2_w = 30 - plzcw_asm(source->w);
        s32 log2_h = 30 - plzcw_asm(source->h);
        model->textures[i].x = x;
        model->textures[i].y = y;
        model->textures[i].w = log2_w;
        model->textures[i].log2_h = log2_h;
        model->textures[i].z = 0;
    }
    return model;
}
/* localdecomp:end func_003AA070 */

extern void anim_joint_key_unpack();
extern void anim_joint_key_blend(void *, void *, void *, f32);
extern void matrix_from_quat_scale_pos();
extern void mat4_multiply();
/* localdecomp:start func_003AA168 */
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
/* localdecomp:end func_003AA168 */
