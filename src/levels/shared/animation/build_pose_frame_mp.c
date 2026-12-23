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
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    u64l x10;
    u64l data[1];
} PackedPoseFrameMp;
extern PackedJointPoseMp mp_packed_joint_poses[];
extern PackedJointPoseMp mp_packed_joint_scales[];
extern PackedJointPoseMp mp_packed_joint_translations[];
extern u64l pack_vector_s16(u8 *, f32);

/* Builds a one-frame animation pose in out from the joints in a negative-terminated list (read
   from entry 1): rotations first, followed by extra_rotations identity rotations, then the
   scales that are not 1 and the translations that differ from the class's joint offsets. */
void build_pose_frame_mp(s32 a0, s32 *joints, PackedPoseFrameMp *out, u8 *class_data, s32 extra_rotations) {
    u64l *p;
    u64l *q;
    s32 n, scale_count, translation_count, j, k, sz, i, tot;
    u64l v;

    out->x10 = 0x7FFF000000000000;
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
        if (v != (pack_vector_s16(*(u8 **)(class_data + 24) + j * 16, 1.0f) & 0xFFFFFFFFFFFF)) {
            *p = v;
            translation_count++;
            ((u16 *)p)[3] = j;
            p++;
        }
    }
    if ((s32)p & 0xF) {
        *p++ = 0;
    }
    out->h0 = 0;
    out->h2 = 0;
    out->h4 = 0;
    q = p - 2;
    out->h6 = ((s32)q - (s32)out) >> 4;
    out->h8 = sz;
    out->hA = scale_count;
    out->hC = tot * 8;
    out->hE = translation_count;
}
/* localdecomp:end func_L39_006445F8 */
