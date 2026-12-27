#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006445F8 */
/* from this repo's `build_pose_frame` (same code in level 1) */
typedef unsigned long u64l;
typedef struct {
    u64l a;
    u64l b;
    u64l c;
    u64l d;
} PackedJointPoseMp;
typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 rotation_bytes;
    s16 scale_count;
    s16 unk_0C;
    s16 translation_count;
    u64l unk_10;
    u64l data[1];
} PackedPoseFrameMp;
extern PackedJointPoseMp mp_packed_joint_poses[];
extern PackedJointPoseMp mp_packed_joint_scales[];
extern PackedJointPoseMp mp_packed_joint_translations[];
extern u64l pack_vector_s16(u8 *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 *joint_offsets;
} BuildPoseFrameMpClassData;


/* Builds a one-frame animation pose in out from the joints in a negative-terminated list (read
   from entry 1): rotations first, followed by extra_rotations identity rotations, then the
   scales that are not 1 and the translations that differ from the class's joint offsets. */
void build_pose_frame_mp(s32 a0, s32 *joints, PackedPoseFrameMp *out, BuildPoseFrameMpClassData *class_data, s32 extra_rotations) {
    u64l *p;
    u64l *q;
    s32 n, scale_count, translation_count, j, k, sz, i, tot;
    u64l v;

    out->unk_10 = 0x7FFF000000000000;
    p = out->data;
    for (n = 1; joints[n] >= 0; n++) {
        *p++ = mp_packed_joint_poses[joints[n]].a;
    }
    for (i = 0; i < extra_rotations; i++, n++) {
        *p++ = 0x7FFF000000000000;
    }
    scale_count = 0;
    k = 1;
    sz = n * 8;
    for (; joints[k] >= 0; k++) {
        u64l w = mp_packed_joint_scales[joints[k]].a;
        if (w != 0x100010001000) {
            *p = w;
            scale_count++;
            ((u16 *)p)[3] = k | 0x8000;
            p++;
        }
    }
    tot = n + scale_count;
    translation_count = 0;
    for (j = 1; joints[j] >= 0; j++) {
        v = mp_packed_joint_translations[joints[j]].a;
        if (v != (pack_vector_s16(class_data->joint_offsets + j * 16, 1.0f) & 0xFFFFFFFFFFFF)) {
            *p = v;
            translation_count++;
            ((u16 *)p)[3] = j;
            p++;
        }
    }
    if ((s32)p & 0xF) {
        *p++ = 0;
    }
    out->unk_00 = 0;
    out->unk_02 = 0;
    out->unk_04 = 0;
    q = p - 2;
    out->unk_06 = ((s32)q - (s32)out) >> 4;
    out->rotation_bytes = sz;
    out->scale_count = scale_count;
    out->unk_0C = tot * 8;
    out->translation_count = translation_count;
}
/* localdecomp:end func_L39_006445F8 */
