#ifndef STRUCTS_SHARED_ANIMATION_RECORDS_H
#define STRUCTS_SHARED_ANIMATION_RECORDS_H

/* Records that the shared animation code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by attachment_matrix, attachment_position and moby_attachments_place. */
struct AttachmentOtherMatrix {
    /* 0x00 */ vu0_v4 other_matrix;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by attachment_position. */
struct AttachmentPositionLink {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ void *unk_40;
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ u8 unk_4C;
};

/* Used by attachments_show. */
struct AttachmentsShowObject {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 point[6];
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[5];
    /* 0x1C */ u8 draw_distance_1C;
    /* 0x1D */ u8 unk_1D[1];
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F[5];
    /* 0x24 */ void *class_data;
    /* 0x28 */ u8 unk_28[0xa];
    /* 0x32 */ u16 draw_distance_32;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by initialize_moby_transform_history, lunger_enemy_set_state and 2 more. */
struct InitializeMobyTransformSound {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ s16 unk_140;
    /* 0x142 */ s16 unk_142;
    /* 0x144 */ void *moby;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 unk_14C;
};

/* Used by joint_layer_reset. */
struct JointLayerResetRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x3e];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ s32 unk_78;
};

/* Used by joint_layer_scale_by_flag. */
struct JointLayerScaleRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x1e];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* Used by moby_build_attachment_transforms. */
struct MobyBuildAttachmentRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x8a];
    /* 0xC0 */ vu0_v4 rotation;
};

/* Used by moby_build_attachment_transforms. */
struct MobyBuildAttachmentParent {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[9];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
};

/* Used by attachments_show. */
struct AttachmentsShowClassData {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by moby_attachments_place. */
struct MobyAttachmentsPlaceRecord {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ f32 scale;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x80];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x20];
    /* 0xF0 */ vu0_v4 unk_F0;
};

#endif
